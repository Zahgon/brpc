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

#ifndef BRPC_ADAPTIVE_PROTOCOL_TYPE_H
#define BRPC_ADAPTIVE_PROTOCOL_TYPE_H

// To brpc developers: This is a header included by user, don't depend
// on internal structures, use opaque pointers instead.

#include "butil/strings/string_piece.h"
#include "brpc/options.pb.h"

namespace brpc {

// NOTE: impl. are in brpc/protocol.cpp

// Convert a case-insensitive string to corresponding ProtocolType which is
// defined in src/brpc/options.proto
// Returns: PROTOCOL_UNKNOWN on error.
ProtocolType StringToProtocolType(const butil::StringPiece& type,
                                  bool print_log_on_unknown);
inline ProtocolType StringToProtocolType(const butil::StringPiece& type)
{ __builtin_trap() /* STUB: not implemented */; }

// Convert a ProtocolType to a c-style string.
const char* ProtocolTypeToString(ProtocolType);

// Assignable by both ProtocolType and names.
class AdaptiveProtocolType {
public:
    explicit AdaptiveProtocolType() : _type(PROTOCOL_UNKNOWN) { __builtin_trap() /* STUB: not implemented */; }
    explicit AdaptiveProtocolType(ProtocolType type) : _type(type) { __builtin_trap() /* STUB: not implemented */; }
    explicit AdaptiveProtocolType(butil::StringPiece name) { __builtin_trap() /* STUB: not implemented */; }
    ~AdaptiveProtocolType() { __builtin_trap() /* STUB: not implemented */; }

    void operator=(ProtocolType type) { __builtin_trap() /* STUB: not implemented */; }

    void operator=(butil::StringPiece name) { __builtin_trap() /* STUB: not implemented */; };

    operator ProtocolType() const { __builtin_trap() /* STUB: not implemented */; }

    const char* name() const { __builtin_trap() /* STUB: not implemented */; }

    bool has_param() const { __builtin_trap() /* STUB: not implemented */; }
    const std::string& param() const { __builtin_trap() /* STUB: not implemented */; }

private:
    ProtocolType _type;
    std::string _name;
    std::string _param;
};

} // namespace brpc

#endif  // BRPC_ADAPTIVE_PROTOCOL_TYPE_H
