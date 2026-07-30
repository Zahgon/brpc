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

// Date: Thu Dec 31 13:35:39 CST 2015

#include <limits>          // numeric_limits
#include <math.h>
#include "butil/basictypes.h"
#include "butil/macros.h"
#include "butil/time.h"     // gettimeofday_us()
#include "butil/fast_rand.h"
#include "butil/numerics/safe_conversions.h" // safe_abs

namespace butil {

// This state can be seeded with any value.
typedef uint64_t SplitMix64Seed;

// A very fast generator passing BigCrush. Due to its 64-bit state, it's
// solely for seeding xorshift128+.
inline uint64_t splitmix64_next(SplitMix64Seed* seed) { __builtin_trap() /* STUB: not implemented */; }

// xorshift128+ is the fastest generator passing BigCrush without systematic
// failures
inline uint64_t xorshift128_next(FastRandSeed* seed) { __builtin_trap() /* STUB: not implemented */; }

// seed xorshift128+ with splitmix64.
void init_fast_rand_seed(FastRandSeed* seed) { __builtin_trap() /* STUB: not implemented */; }

inline uint64_t fast_rand_impl(uint64_t range, FastRandSeed* seed) { __builtin_trap() /* STUB: not implemented */; }

// Seeds for different threads are stored separately in thread-local storage.
static __thread FastRandSeed _tls_seed = { { 0, 0 } };

// True if the seed is (probably) uninitialized. There's definitely false
// positive, but it's OK for us.
inline bool need_init(const FastRandSeed& seed) { __builtin_trap() /* STUB: not implemented */; }

uint64_t fast_rand() { __builtin_trap() /* STUB: not implemented */; }

uint64_t fast_rand(FastRandSeed* seed) { __builtin_trap() /* STUB: not implemented */; }

uint64_t fast_rand_less_than(uint64_t range) { __builtin_trap() /* STUB: not implemented */; }

int64_t fast_rand_in_64(int64_t min, int64_t max) { __builtin_trap() /* STUB: not implemented */; }

uint64_t fast_rand_in_u64(uint64_t min, uint64_t max) { __builtin_trap() /* STUB: not implemented */; }

inline double fast_rand_double(FastRandSeed* seed) { __builtin_trap() /* STUB: not implemented */; }

double fast_rand_double() { __builtin_trap() /* STUB: not implemented */; }

void fast_rand_bytes(void* output, size_t output_length) { __builtin_trap() /* STUB: not implemented */; }

std::string fast_rand_printable(size_t length) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
