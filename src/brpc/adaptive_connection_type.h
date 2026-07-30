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


#ifndef BRPC_ADAPTIVE_CONNECTION_TYPE_H
#define BRPC_ADAPTIVE_CONNECTION_TYPE_H

// To brpc developers: This is a header included by user, don't depend
// on internal structures, use opaque pointers instead.

#include "butil/strings/string_piece.h"
#include "brpc/options.pb.h"

namespace brpc {

// Convert a case-insensitive string to corresponding ConnectionType
// Possible options are: short, pooled, single
// Returns: CONNECTION_TYPE_UNKNOWN on error.
ConnectionType StringToConnectionType(const butil::StringPiece& type,
                                      bool print_log_on_unknown);
inline ConnectionType StringToConnectionType(const butil::StringPiece& type)
{ __builtin_trap() /* STUB: not implemented */; }

// Convert a ConnectionType to a c-style string.
const char* ConnectionTypeToString(ConnectionType);

// Assignable by both ConnectionType and names.
class AdaptiveConnectionType {
public:
    AdaptiveConnectionType() : _type(CONNECTION_TYPE_UNKNOWN), _error(false) { __builtin_trap() /* STUB: not implemented */; }
    AdaptiveConnectionType(ConnectionType type) : _type(type), _error(false) { __builtin_trap() /* STUB: not implemented */; }
    ~AdaptiveConnectionType() { __builtin_trap() /* STUB: not implemented */; }

    void operator=(ConnectionType type) { __builtin_trap() /* STUB: not implemented */; }
    void operator=(const butil::StringPiece& name);

    operator ConnectionType() const { __builtin_trap() /* STUB: not implemented */; }
    const char* name() const { __builtin_trap() /* STUB: not implemented */; }
    bool has_error() const { __builtin_trap() /* STUB: not implemented */; }

private:
    ConnectionType _type;
    // Since this structure occupies 8 bytes in 64-bit machines anyway,
    // we add a field to mark if last operator=(name) failed so that
    // channel can print a error log before re-selecting a valid
    // ConnectionType for user.
    bool _error;
};

} // namespace brpc


#endif  // BRPC_ADAPTIVE_CONNECTION_TYPE_H
