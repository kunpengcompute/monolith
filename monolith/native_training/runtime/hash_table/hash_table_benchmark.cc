// Copyright 2022 ByteDance and/or its affiliates.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

// Copyright 2025 Huawei Technologies Co., Ltd.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

//
// Created by david on 2020-11-27.
//

//
// Modifications:
// - 2025 BoostKit: Embedding lookup with ARM optimization.

#include <unordered_map>

#include "absl/container/flat_hash_map.h"
#include "absl/random/random.h"
#include "absl/strings/str_format.h"
#include "benchmark/benchmark.h"
#include "glog/logging.h"
#include "google/protobuf/text_format.h"
#include "monolith/native_training/runtime/concurrency/thread_pool.h"
#include "monolith/native_training/runtime/hash_table/cuckoohash/cuckoo_embedding_hash_table.h"
#include "monolith/native_training/runtime/hash_table/embedding_hash_table_factory.h"

#include <iostream>
#include <chrono>

namespace monolith {
namespace hash_table {
namespace {

namespace proto2 = ::google::protobuf;

EmbeddingHashTableConfig SetupHashTableConfig(size_t dim)
{
    EmbeddingHashTableConfig config;
    CHECK(proto2::TextFormat::ParseFromString(absl::StrFormat(R"(
    entry_config {
      segments {
        dim_size: %lu
        init_config { zeros {} }
        opt_config { sgd {} }
      }
    }
    cuckoo {}
  )",
                                                              dim),
                                              &config));
    return config;
}

void BM_Insert(benchmark::State& state) 
{  // NOLINT
  auto entry_num = state.range(0);
  auto thread_num = state.range(1);
  auto dim = state.range(2);
  monolith::concurrency::ThreadPool thread_pool(thread_num);
  auto config = SetupHashTableConfig(dim);
  auto table = NewEmbeddingHashTableFromConfig(config);

  std::vector<float> vector(dim);
  absl::BitGen bit_gen;
  for (auto& val : vector) {
    val = absl::Uniform<float>(bit_gen, -1.f, 1.f);
  }

  for (auto _ : state) {
    std::atomic_int join(thread_num);
    auto AssignAdd = [&]() {
      for (size_t i = 0; i < entry_num; ++i) {
        table->AssignAdd(i, absl::MakeSpan(vector), 0);
      }
      --join;
    };

    for (int64_t i = 0; i < thread_num; ++i) {
      thread_pool.Schedule(AssignAdd);
    }

    while (join) {
    }
  }
}

void BM_Find(benchmark::State &state)
{  // NOLINT
    auto entry_num = state.range(0);  // 2000 * 10000 * 10
    auto thread_num = state.range(1);
    auto dim = state.range(2);  // 32
    monolith::concurrency::ThreadPool thread_pool(thread_num);
    auto config = SetupHashTableConfig(dim);
    auto table = NewEmbeddingHashTableFromConfig(config);

    std::vector<float> vector(dim);
    absl::BitGen bit_gen;
    for (auto &val : vector) {
        val = absl::Uniform<float>(bit_gen, -1.f, 1.f);
    }

    for (size_t i = 0; i < entry_num; ++i) {
        table->AssignAdd(i, absl::MakeSpan(vector), 0);
    }
    std::vector<int64_t> ids_to_find(entry_num);
    for (size_t i = 0; i < ids_to_find.size(); ++i) {
        ids_to_find[i] = absl::Uniform<int64_t>(bit_gen, 0, 2 * entry_num);
    }
    std::cout << "Start---------------------------: " << std::endl;

    for (auto _ : state) {
        std::atomic<int64_t> remaining(thread_num);   // 跟踪剩余线程数
        const size_t total_ids = ids_to_find.size();  // 获取总ID数量
        // 为每个线程分配不同的ID区间
        for (int64_t thread_idx = 0; thread_idx < thread_num; ++thread_idx) {
            thread_pool.Schedule([&, thread_idx]() {
                // 计算当前线程负责的ID范围 [start, end)
                const size_t chunk_size = (total_ids + thread_num - 1) / thread_num;  // 向上取整
                const size_t start = thread_idx * chunk_size;
                const size_t end = std::min(start + chunk_size, total_ids);
                // 每个线程使用自己的vector缓冲区
                std::vector<float> vector(dim);
                // 只处理当前线程负责的ID子集
                for (size_t i = start; i < end; ++i) {
                    int64_t id = ids_to_find[i];
                    table->Lookup(id, absl::MakeSpan(vector));
                }
                // 线程完成后递减计数器
                --remaining;
            });
        }

        while (remaining > 0) {}
    }
}

// TOGGLE_ARGS
BENCHMARK(BM_Find)->Args({2000 * 10000 * 10, 1, 32});
BENCHMARK(BM_Find)->Args({2000 * 10000 * 10, 4, 32});
BENCHMARK(BM_Find)->Args({2000 * 10000 * 10, 8, 32});
BENCHMARK(BM_Find)->Args({2000 * 10000 * 10, 12, 32});
BENCHMARK(BM_Find)->Args({2000 * 10000 * 10, 16, 32});
BENCHMARK(BM_Find)->Args({2000 * 10000 * 10, 32, 32});

}  // namespace
}  // namespace hash_table
}  // namespace monolith

BENCHMARK_MAIN();
