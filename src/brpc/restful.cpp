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


#include <google/protobuf/descriptor.h>
#include "brpc/log.h"
#include "brpc/restful.h"
#include "brpc/details/method_status.h"


namespace brpc {

// Define in http_parser.cpp
extern bool is_url_char(char c);

inline butil::StringPiece remove_last_char(butil::StringPiece s) { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const RestfulMethodPath& p) { __builtin_trap() /* STUB: not implemented */; }

std::string RestfulMethodPath::to_string() const { __builtin_trap() /* STUB: not implemented */; }

struct DebugPrinter {
    explicit DebugPrinter(const RestfulMethodPath& p) : path(&p) { __builtin_trap() /* STUB: not implemented */; }
    const RestfulMethodPath* path;
};

std::ostream& operator<<(std::ostream& os, const DebugPrinter& p) { __builtin_trap() /* STUB: not implemented */; }

bool ParseRestfulPath(butil::StringPiece path,
                      RestfulMethodPath* path_out) { __builtin_trap() /* STUB: not implemented */; }

bool ParseRestfulMappings(const butil::StringPiece& mappings,
                          std::vector<RestfulMapping>* list) { __builtin_trap() /* STUB: not implemented */; }

RestfulMap::~RestfulMap() { __builtin_trap() /* STUB: not implemented */; }

// This function inserts a mapping into _dedup_map.
bool RestfulMap::AddMethod(const RestfulMethodPath& path,
                           google::protobuf::Service* service,
                           const Server::MethodProperty::OpaqueParams& params,
                           const std::string& method_name,
                           MethodStatus* status) { __builtin_trap() /* STUB: not implemented */; }

void RestfulMap::ClearMethods() { __builtin_trap() /* STUB: not implemented */; }

struct CompareItemInPathList {
    bool operator()(const RestfulMethodProperty* e1,
                    const RestfulMethodProperty* e2) const { __builtin_trap() /* STUB: not implemented */; }
};

void RestfulMap::PrepareForFinding() { __builtin_trap() /* STUB: not implemented */; }

// Remove last component from the (normalized) path:
// Say /A/B/C/ -> /A/B/
// Notice that /A/ is modified to / and returns true.
static bool RemoveLastComponent(butil::StringPiece* path) { __builtin_trap() /* STUB: not implemented */; }

// Normalized as /A/B/C/
static std::string NormalizeSlashes(const butil::StringPiece& path) { __builtin_trap() /* STUB: not implemented */; }

size_t RestfulMap::RemoveByPathString(const std::string& path) { __builtin_trap() /* STUB: not implemented */; }

struct PrefixLess {
    bool operator()(const butil::StringPiece& path,
                    const RestfulMethodProperty* p) const { __builtin_trap() /* STUB: not implemented */; }
};

const Server::MethodProperty*
RestfulMap::FindMethodProperty(const butil::StringPiece& method_path,
                               std::string* unresolved_path) const { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
