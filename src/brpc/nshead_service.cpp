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


#include "butil/class_name.h"
#include "brpc/nshead_service.h"
#include "brpc/details/method_status.h"


namespace brpc {

BAIDU_CASSERT(sizeof(nshead_t) == 36, sizeof_nshead_must_be_36);

NsheadService::NsheadService() : _additional_space(0) { __builtin_trap() /* STUB: not implemented */; }

NsheadService::NsheadService(const NsheadServiceOptions& options)
    : _status(NULL), _additional_space(options.additional_space) { __builtin_trap() /* STUB: not implemented */; }

NsheadService::~NsheadService() { __builtin_trap() /* STUB: not implemented */; }

void NsheadService::Describe(std::ostream &os, const DescribeOptions&) const { __builtin_trap() /* STUB: not implemented */; }

void NsheadService::Expose(const butil::StringPiece& prefix) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
