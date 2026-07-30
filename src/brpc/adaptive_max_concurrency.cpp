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

#include <cstring>
#include <strings.h>
#include "butil/string_printf.h"
#include "butil/logging.h"
#include "butil/strings/string_number_conversions.h"
#include "brpc/adaptive_max_concurrency.h"
#include "brpc/concurrency_limiter.h"

namespace brpc {

AdaptiveMaxConcurrency::AdaptiveMaxConcurrency()
    : _value(UNLIMITED())
    , _max_concurrency(0) { __builtin_trap() /* STUB: not implemented */; }

AdaptiveMaxConcurrency::AdaptiveMaxConcurrency(int max_concurrency)
    : _max_concurrency(0) { __builtin_trap() /* STUB: not implemented */; }

AdaptiveMaxConcurrency::AdaptiveMaxConcurrency(
    const TimeoutConcurrencyConf& value)
    : _value("timeout"), _max_concurrency(-1), _timeout_conf(value) { __builtin_trap() /* STUB: not implemented */; }

inline bool CompareStringPieceWithoutCase(
    const butil::StringPiece& s1, const char* s2) { __builtin_trap() /* STUB: not implemented */; }

AdaptiveMaxConcurrency::AdaptiveMaxConcurrency(const butil::StringPiece& value)
    : _max_concurrency(0) { __builtin_trap() /* STUB: not implemented */; }

void AdaptiveMaxConcurrency::operator=(const butil::StringPiece& value) { __builtin_trap() /* STUB: not implemented */; }

void AdaptiveMaxConcurrency::operator=(int max_concurrency) { __builtin_trap() /* STUB: not implemented */; }

void AdaptiveMaxConcurrency::operator=(const TimeoutConcurrencyConf& value) { __builtin_trap() /* STUB: not implemented */; }

const std::string& AdaptiveMaxConcurrency::type() const { __builtin_trap() /* STUB: not implemented */; }

bool operator==(const AdaptiveMaxConcurrency& adaptive_concurrency,
                const butil::StringPiece& concurrency) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace brpc
