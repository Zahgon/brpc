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

#ifndef BRPC_KVMAP_H
#define BRPC_KVMAP_H

#include "butil/containers/flat_map.h"

namespace brpc {
    
// Remember Key/Values in string
class KVMap {
public:
    typedef butil::FlatMap<std::string, std::string> Map;
    typedef Map::const_iterator Iterator;

    KVMap() { __builtin_trap() /* STUB: not implemented */; }

    // Exchange internal fields with another KVMap.
    void Swap(KVMap &rhs) { __builtin_trap() /* STUB: not implemented */; }

    // Reset internal fields as if they're just default-constructed.
    void Clear() { __builtin_trap() /* STUB: not implemented */; }

    // Get value of a key(case-sensitive)
    // Return pointer to the value, NULL on not found.
    const std::string* Get(const char* key) const { __builtin_trap() /* STUB: not implemented */; }
    const std::string* Get(const std::string& key) const { __builtin_trap() /* STUB: not implemented */; }

    // Set value of a key
    void Set(const std::string& key, const std::string& value) { __builtin_trap() /* STUB: not implemented */; }
    void Set(const std::string& key, const char* value) { __builtin_trap() /* STUB: not implemented */; }
    // Convert other types to string as well
    template <typename T>
    void Set(const std::string& key, const T& value) { __builtin_trap() /* STUB: not implemented */; }

    // Remove a key
    void Remove(const char* key) { __builtin_trap() /* STUB: not implemented */; }
    void Remove(const std::string& key) { __builtin_trap() /* STUB: not implemented */; }

    // Get iterators to iterate key/value
    Iterator Begin() const { __builtin_trap() /* STUB: not implemented */; }
    Iterator End() const { __builtin_trap() /* STUB: not implemented */; }
    
    // number of key/values
    size_t Count() const { __builtin_trap() /* STUB: not implemented */; }

private:

    Map _entries;
};

} // namespace brpc

#endif // BRPC_KVMAP_H
