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


#include <limits>
#include "butil/macros.h"
#include "brpc/controller.h"
#include "brpc/details/server_private_accessor.h"
#include "brpc/details/method_status.h"

namespace brpc {

static int cast_int(void* arg) { __builtin_trap() /* STUB: not implemented */; }

static int cast_cl(void* arg) { __builtin_trap() /* STUB: not implemented */; }

MethodStatus::MethodStatus()
    : _nconcurrency(0)
    , _nconcurrency_bvar(cast_int, &_nconcurrency)
    , _eps_bvar(&_nerror_bvar)
    , _max_concurrency_bvar(cast_cl, &_cl)
{ __builtin_trap() /* STUB: not implemented */; }

MethodStatus::~MethodStatus() { __builtin_trap() /* STUB: not implemented */; }

int MethodStatus::Expose(const butil::StringPiece& prefix) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
void OutputTextValue(std::ostream& os,
                     const char* prefix,
                     const T& value) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
void OutputValue(std::ostream& os,
                 const char* prefix,
                 const std::string& bvar_name,
                 const T& value,
                 const DescribeOptions& options,
                 bool expand) { __builtin_trap() /* STUB: not implemented */; }

void MethodStatus::Describe(
    std::ostream &os, const DescribeOptions& options) const { __builtin_trap() /* STUB: not implemented */; }

void MethodStatus::SetConcurrencyLimiter(ConcurrencyLimiter* cl) { __builtin_trap() /* STUB: not implemented */; }

int HandleResponseWritten(bthread_id_t id, void* data, int /*error_code*/) { __builtin_trap() /* STUB: not implemented */; }

ConcurrencyRemover::~ConcurrencyRemover() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace brpc
