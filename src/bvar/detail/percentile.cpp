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

// Date: 2015/09/15 15:14:32

#include "bvar/detail/percentile.h"
#include "butil/logging.h"

namespace bvar {
namespace detail {
#if !WITH_BABYLON_COUNTER
inline uint32_t ones32(uint32_t x) { __builtin_trap() /* STUB: not implemented */; }

inline uint32_t log2(uint32_t x) { __builtin_trap() /* STUB: not implemented */; }

inline size_t get_interval_index(int64_t &x) { __builtin_trap() /* STUB: not implemented */; }

class AddLatency {
public:
    AddLatency(int64_t latency) : _latency(latency) { __builtin_trap() /* STUB: not implemented */; }
    
    void operator()(GlobalValue<Percentile::combiner_type>& global_value,
                    ThreadLocalPercentileSamples& local_value) const { __builtin_trap() /* STUB: not implemented */; }
private:
    int64_t _latency;
};

Percentile::Percentile()
    : _combiner(std::make_shared<combiner_type>()), _sampler(nullptr) { __builtin_trap() /* STUB: not implemented */; }

Percentile::~Percentile() { __builtin_trap() /* STUB: not implemented */; }

Percentile::value_type Percentile::reset() { __builtin_trap() /* STUB: not implemented */; }

Percentile::value_type Percentile::get_value() const { __builtin_trap() /* STUB: not implemented */; }

Percentile &Percentile::operator<<(int64_t latency) { __builtin_trap() /* STUB: not implemented */; }
#else
Percentile::value_type Percentile::reset() { __builtin_trap() /* STUB: not implemented */; }

Percentile& Percentile::operator<<(int64_t value) { __builtin_trap() /* STUB: not implemented */; }
#endif // WITH_BABYLON_COUNTER
}  // namespace detail
}  // namespace bvar
