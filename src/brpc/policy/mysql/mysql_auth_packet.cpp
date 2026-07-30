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

#include "brpc/policy/mysql/mysql_auth_packet.h"

#include <cstring>

#include "butil/logging.h"

namespace brpc {
namespace policy {
namespace mysql {

size_t DecodeLengthEncodedInt(const butil::StringPiece& buf, uint64_t* out,
                              bool* is_null) { __builtin_trap() /* STUB: not implemented */; }

void EncodeLengthEncodedInt(uint64_t value, std::string* out) { __builtin_trap() /* STUB: not implemented */; }

size_t DecodeLengthEncodedString(const butil::StringPiece& buf,
                                 std::string* out_value,
                                 bool* is_null) { __builtin_trap() /* STUB: not implemented */; }

void EncodeLengthEncodedString(const butil::StringPiece& value,
                               std::string* out) { __builtin_trap() /* STUB: not implemented */; }

bool DecodePacketHeader(const butil::StringPiece& buf, PacketHeader* out) { __builtin_trap() /* STUB: not implemented */; }

void EncodePacketHeader(const PacketHeader& header, std::string* out) { __builtin_trap() /* STUB: not implemented */; }

size_t DecodeNullTerminatedString(const butil::StringPiece& buf,
                                  std::string* out_value) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace mysql
}  // namespace policy
}  // namespace brpc
