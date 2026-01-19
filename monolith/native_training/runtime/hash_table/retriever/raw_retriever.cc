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
// - 2025 BoostKit: Optimized raw retriever with SVE intrinsics.

#include "monolith/native_training/runtime/hash_table/retriever/raw_retriever.h"
#ifdef ENABLE_KP
#include <arm_sve.h>
#endif
#include <memory>
#include "absl/algorithm/container.h"
#include "absl/strings/str_format.h"
#include "monolith/native_training/runtime/hash_table/retriever/retriever_base.h"

namespace monolith {
namespace hash_table {
namespace {

class RawRetriever final : public RetrieverBase {
 public:
  explicit RawRetriever(int dim_size) : RetrieverBase(dim_size) {}

  void Retrieve(const void* ctx, absl::Span<float> num) const override {
    // Use memcpy instead of absl::c_copy to prevent the compiler from emitting
    // auto-vectorized or SVE-based memcpy (e.g., memcpy_sve), which may not be
    // optimal in this context. By using plain memcpy, we allow the runtime to
    // dispatch to highly tuned implementations (e.g., kpglibc's optimized memcpy),
    // which are often better for general sizes.
    //
    // Additionally, we provide a hand-optimized SVE intrinsic path for the
    // common case of 128-byte copies (32 floats). This bypasses library calls.
    int n = GetNum(ctx).size() * sizeof(float);

#ifdef ENABLE_KP
    if (n == 128) {
      const float* src = GetNum(ctx).data();
      float* dst = num.data();
      svbool_t pg = svptrue_b32();
      svfloat32_t vec0 = svld1_f32(pg, src);
      svst1_f32(pg, dst, vec0);
      svfloat32_t vec1 = svld1_f32(pg, src + 8);
      svst1_f32(pg, dst + 8, vec1);
      svfloat32_t vec2 = svld1_f32(pg, src + 16);
      svst1_f32(pg, dst + 16, vec2);
      svfloat32_t vec3 = svld1_f32(pg, src + 24);
      svst1_f32(pg, dst + 24, vec3);
      return;
    }
#endif

    memcpy(num.begin(), GetNum(ctx).data(), GetNum(ctx).size() * sizeof(float));
  }

  void Backward(absl::Span<const float> num, absl::Span<float> grad,
                int64_t global_step) const override {}

  std::string DebugString() const override {
    return absl::StrFormat("Raw(D=%d)", RetrieverBase::DimSize());
  }
};

}  // namespace

std::unique_ptr<RetrieverInterface> NewRawRetriever(int dim_size) {
  return std::make_unique<RawRetriever>(dim_size);
}

}  // namespace hash_table
}  // namespace monolith
