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


#include "butil/logging.h"
#include "brpc/adaptive_connection_type.h"


namespace brpc {

inline bool CompareStringPieceWithoutCase(
        const butil::StringPiece& s1, const char* s2) { __builtin_trap() /* STUB: not implemented */; }

ConnectionType StringToConnectionType(const butil::StringPiece& type,
                                      bool print_log_on_unknown) { __builtin_trap() /* STUB: not implemented */; }

const char* ConnectionTypeToString(ConnectionType type) { __builtin_trap() /* STUB: not implemented */; }

void AdaptiveConnectionType::operator=(const butil::StringPiece& name) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
