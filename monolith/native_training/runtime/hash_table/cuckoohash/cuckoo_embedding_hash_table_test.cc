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
// Modifications:
// - 2025 BoostKit: Added more test cases.

#include "gmock/gmock.h"
#include "google/protobuf/text_format.h"
#include "absl/strings/str_format.h"
#include "gtest/gtest.h"
#include "monolith/native_training/runtime/hash_table/embedding_hash_table.pb.h"
#include "monolith/native_training/runtime/hash_table/embedding_hash_table_test.h"

namespace monolith {
namespace hash_table {
namespace {

namespace proto2 = google::protobuf;
using ::testing::ElementsAre;

std::tuple<EmbeddingHashTableConfig, std::vector<float>>
GetTestOneDimSgdHashTable(
    EmbeddingHashTableConfig::EntryType type = EmbeddingHashTableConfig::PACKED,
    bool skip_zero_embedding = false) {
  EmbeddingHashTableConfig config;
  if (skip_zero_embedding) {
    EXPECT_TRUE(proto2::TextFormat::ParseFromString(R"(
    entry_config {
      segments {
        dim_size: 1
        comp_config { fp32 {} }
      }
      entry_type: SERVING
    }
    initial_capacity: 1
    cuckoo {}
    skip_zero_embedding: true
  )",
                                                    &config));
  } else {
    EXPECT_TRUE(proto2::TextFormat::ParseFromString(R"(
    entry_config {
      segments {
        dim_size: 1
        init_config { zeros {} }
        opt_config { sgd {} }
      }
    }
    initial_capacity: 1
    cuckoo {}
  )",
                                                    &config));
  }

  config.set_entry_type(type);
  std::vector<float> learning_rates(1, 0.01f);
  return std::make_tuple(config, learning_rates);
}

// Helper for RAW table with specific dim_size
std::tuple<EmbeddingHashTableConfig, std::vector<float>>
GetTestRawHashTableWithDim(int dim_size) {
  EmbeddingHashTableConfig config;
  EXPECT_TRUE(google::protobuf::TextFormat::ParseFromString(absl::StrFormat(R"(
    entry_config {
      segments {
        dim_size: %d
        init_config { zeros {} }
        opt_config { sgd {} }
        comp_config { fp32 {} }
      }
    }
    initial_capacity: 1
    cuckoo {}
  )", dim_size), &config));

  config.set_entry_type(EmbeddingHashTableConfig::RAW);
  return std::make_tuple(config, std::vector<float>{0.01f});
}

TEST_P(ReadWriteEmbeddingHashTableTest, LockAll) {
  auto param = GetParam();
  auto table = NewEmbeddingHashTableFromConfig(std::get<0>(param));
  auto lock = table->LockAll(); // just ensure it doesn't crash
}

TEST_P(ReadWriteEmbeddingHashTableTest, MiscInterfaces) {
  auto p = GetParam();
  const auto& config = std::get<0>(p);
  auto table = NewEmbeddingHashTableFromConfig(config);
  int expected_dim = config.entry_config().segments(0).dim_size();

  EXPECT_EQ(table->Size(), 0);
  EXPECT_EQ(table->DimSize(), expected_dim);
  EXPECT_EQ(table->SliceSize(), 1);
  EXPECT_FALSE(table->Contains(999));

  std::string debug = table->DebugString();
  EXPECT_FALSE(debug.empty());

  std::vector<int64_t> ids = {1, 2};
  std::vector<int> status(2);
  table->Reinitialize(absl::MakeConstSpan(ids), absl::MakeSpan(status));
  EXPECT_THAT(status, testing::ElementsAre(0, 0));

  // ---- BatchOptimize: only valid if optimizer is configured ----
  if (config.entry_config().segments_size() > 0 &&
      config.entry_config().segments(0).has_opt_config()) {
    std::vector<int64_t> ids_bo = {1};
    std::vector<float> val = {1.0f};
    std::vector<absl::Span<const float>> values = {
        absl::MakeConstSpan(val)};
    table->Assign(absl::MakeConstSpan(ids_bo), values, 0);

    std::vector<float> grad = {0.1f};
    std::vector<absl::Span<const float>> grads = {
        absl::MakeConstSpan(grad)};
    std::vector<float> learning_rates = {0.01f};

    table->BatchOptimize(
        absl::MakeSpan(ids_bo),
        absl::MakeSpan(grads),
        absl::MakeConstSpan(learning_rates),
        100,
        1);

    std::vector<float> out(1);
    table->Lookup(1, absl::MakeSpan(out));
    EXPECT_NEAR(out[0], 0.999f, 1e-5);
  }
}

INSTANTIATE_TEST_CASE_P(
    CuckooHashmapReadWrite, ReadWriteEmbeddingHashTableTest,
    ::testing::Values(
        GetTestOneDimSgdHashTable(EmbeddingHashTableConfig::PACKED),
        GetTestOneDimSgdHashTable(EmbeddingHashTableConfig::RAW),
        GetTestRawHashTableWithDim(4),
        GetTestRawHashTableWithDim(6)
    ));

INSTANTIATE_TEST_CASE_P(CuckooHashmapRestore, SaveRestoreEmbeddingHashTestTest,
                        ::testing::Values(GetTestOneDimSgdHashTable()));

INSTANTIATE_TEST_CASE_P(OneTimeEvict, EmbeddingHashTableEvictTest,
                        ::testing::Values(GetTestOneDimSgdHashTable()));

INSTANTIATE_TEST_CASE_P(EvictWhileRehash, EmbeddingHashTableEvictTest,
                        ::testing::Values(GetTestOneDimSgdHashTable()));

INSTANTIATE_TEST_CASE_P(SkipZeroEmbedding,
                        EmbeddingHashTableSkipZeroEmbeddingTest,
                        ::testing::Values(GetTestOneDimSgdHashTable(
                            EmbeddingHashTableConfig::PACKED, true)));

}  // namespace
}  // namespace hash_table
}  // namespace monolith