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

#include "butil/time.h"
#include "butil/logging.h"
#include "brpc/controller.h"           // Controller
#include "brpc/closure_guard.h"        // ClosureGuard
#include "brpc/builtin/memory_service.h"
#include "brpc/details/tcmalloc_extension.h"
#include "brpc/details/jemalloc_profiler.h"

namespace brpc {

DEFINE_int32(max_tc_stats_buf_len, 32 * 1024, "max length of TCMalloc stats");
BRPC_VALIDATE_GFLAG(max_tc_stats_buf_len, PositiveInteger);

static inline void get_tcmalloc_num_prop(MallocExtension* malloc_ext,
                                         const char* prop_name,
                                         butil::IOBufBuilder& os) { __builtin_trap() /* STUB: not implemented */; }

static void get_tcmalloc_memory_info(butil::IOBuf& out) { __builtin_trap() /* STUB: not implemented */; }

static void get_jemalloc_memory_info(Controller* cntl) { __builtin_trap() /* STUB: not implemented */; }

void MemoryService::default_method(::google::protobuf::RpcController* cntl_base,
                                    const ::brpc::MemoryRequest*,
                                    ::brpc::MemoryResponse*,
                                    ::google::protobuf::Closure* done) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
