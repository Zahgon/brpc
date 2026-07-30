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



#include <cstdint>                  // int64_t
#include <sstream>                  // std::stringstream
#include <iomanip>                  // std::setw
#include "brpc/grpc.h"
#include "brpc/errno.pb.h"
#include "brpc/http_status_code.h"
#include "butil/logging.h"

namespace brpc {

const char* GrpcStatusToString(GrpcStatus s) { __builtin_trap() /* STUB: not implemented */; }

GrpcStatus ErrorCodeToGrpcStatus(int error_code) { __builtin_trap() /* STUB: not implemented */; }

int GrpcStatusToErrorCode(GrpcStatus grpc_status) { __builtin_trap() /* STUB: not implemented */; }

void PercentEncode(const std::string& str, std::string* str_out) { __builtin_trap() /* STUB: not implemented */; }

static int hex_to_int(char c) { __builtin_trap() /* STUB: not implemented */; }

void PercentDecode(const std::string& str, std::string* str_out) { __builtin_trap() /* STUB: not implemented */; }

int64_t ConvertGrpcTimeoutToUS(const std::string* grpc_timeout) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
