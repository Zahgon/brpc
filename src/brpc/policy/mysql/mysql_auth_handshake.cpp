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

#include "brpc/policy/mysql/mysql_auth_handshake.h"

#include <cstring>

#include "brpc/policy/mysql/mysql_auth_packet.h"
#include "brpc/policy/mysql/mysql_auth_scramble.h"
#include "butil/logging.h"

namespace brpc {
namespace policy {
namespace mysql {

namespace {

// MySQL HandshakeV10 fixed-size pieces and constants.
const size_t kAuthPluginDataPart1Len = 8;
const size_t kReservedAfterCapsLen   = 10;
const size_t kFillerAfterPart1Len    = 1;
const size_t kReservedInResponseLen  = 23;

// Reads N little-endian bytes from |buf| at |off| into |out|.
template <typename T>
bool ReadLE(const butil::StringPiece& buf, size_t off, size_t n, T* out) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
void WriteLE(T value, size_t n, std::string* out) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace

bool ParseHandshakeV10(const butil::StringPiece& payload, HandshakeV10* out) { __builtin_trap() /* STUB: not implemented */; }

bool BuildHandshakeResponse41(const HandshakeResponse41& req, std::string* out) { __builtin_trap() /* STUB: not implemented */; }

bool ParseAuthSwitchRequest(const butil::StringPiece& payload,
                            AuthSwitchRequest* out) { __builtin_trap() /* STUB: not implemented */; }

bool ParseAuthMoreData(const butil::StringPiece& payload, AuthMoreData* out) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace mysql
}  // namespace policy
}  // namespace brpc
