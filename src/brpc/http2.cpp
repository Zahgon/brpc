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
#include "butil/logging.h"
#include "brpc/details/hpack.h"
#include "brpc/errno.pb.h"
#include "brpc/http2.h"

namespace brpc {

H2Settings::H2Settings()
    : header_table_size(DEFAULT_HEADER_TABLE_SIZE)
    , enable_push(false)
    , max_concurrent_streams(std::numeric_limits<uint32_t>::max())
    , stream_window_size(256 * 1024)
    , connection_window_size(1024 * 1024)
    , max_frame_size(DEFAULT_MAX_FRAME_SIZE)
    , max_header_list_size(std::numeric_limits<uint32_t>::max()) { __builtin_trap() /* STUB: not implemented */; }

bool H2Settings::IsValid(bool log_error) const { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const H2Settings& s) { __builtin_trap() /* STUB: not implemented */; }

const char* H2ErrorToString(H2Error e) { __builtin_trap() /* STUB: not implemented */; }

int H2ErrorToStatusCode(H2Error e) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
