// Licensed to the Apache Software Foundation (ASF) under one
// or more contributor license agreements.  See the NOTICE file
// distributed with this work for additional information
// regarding copyright ownership.  The ASF licenses this file
// to you under the Apache License, Version 2.0 (the
// "License"); you may not use this file except in compliance
// with the License.  You may obtain a copy of the License at
//
//   http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing,
// software distributed under the License is distributed on an
// "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY
// KIND, either express or implied.  See the License for the
// specific language governing permissions and limitations
// under the License.

// RVV-accelerated memcmp and memchr for StringPiece operations.
// memcmp: follows glibc's RVV memcmp pattern (e8m8 LMUL, vfirst.m early-out).
// memchr: uses vmseq + vfirst.m to locate first matching byte.

#include "butil/strings/string_piece.h"

#if defined(__riscv) && defined(__riscv_vector)
#include <riscv_vector.h>

namespace butil {

int rvv_memcmp(const void* p1, const void* p2, size_t n) { __builtin_trap() /* STUB: not implemented */; }

const void* rvv_memchr(const void* s, int c, size_t n) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil

#endif  // __riscv && __riscv_vector
