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


#ifndef BRPC_SERVER_ID_H
#define BRPC_SERVER_ID_H

// To brpc developers: This is a header included by user, don't depend
// on internal structures, use opaque pointers instead.

#include <vector>
#include "butil/containers/hash_tables.h"   // hash
#include "butil/containers/flat_map.h"
#include "brpc/socket_id.h"

namespace brpc {

// Representing a server inside LoadBalancer.
struct ServerId {
    ServerId() : id(0) { __builtin_trap() /* STUB: not implemented */; }
    explicit ServerId(SocketId id_in) : id(id_in) { __builtin_trap() /* STUB: not implemented */; }
    ServerId(SocketId id_in, const std::string& tag_in)
        : id(id_in), tag(tag_in) { __builtin_trap() /* STUB: not implemented */; }

    SocketId id;
    std::string tag;
};
inline bool operator==(const ServerId& id1, const ServerId& id2)
{ __builtin_trap() /* STUB: not implemented */; }
inline bool operator!=(const ServerId& id1, const ServerId& id2)
{ __builtin_trap() /* STUB: not implemented */; }
inline bool operator<(const ServerId& id1, const ServerId& id2)
{ __builtin_trap() /* STUB: not implemented */; }
inline std::ostream& operator<<(std::ostream& os, const ServerId& tsid) { __builtin_trap() /* STUB: not implemented */; }

// Statefully map ServerId to SocketId.
class ServerId2SocketIdMapper {
public:
    ServerId2SocketIdMapper();
    ~ServerId2SocketIdMapper();
    // Remember duplicated count of server.id
    // Returns true if server.id does not exist before.
    bool AddServer(const ServerId& server);
    // Remove 1 duplication of server.id.
    // Returns true if server.id does not exist after.
    bool RemoveServer(const ServerId& server);
    // Remember duplicated counts of all SocketId in servers.
    // Returns list of SocketId that do not exist before.
    std::vector<SocketId>& AddServers(const std::vector<ServerId>& servers);
    // Remove 1 duplication of all SocketId in servers respectively.
    // Returns list of SocketId that do not exist after.
    std::vector<SocketId>& RemoveServers(const std::vector<ServerId>& servers);
private:
    butil::FlatMap<SocketId, int> _nref_map;
    std::vector<SocketId> _tmp;
};

} // namespace brpc


namespace BUTIL_HASH_NAMESPACE {
#if defined(COMPILER_GCC)
template<>
struct hash<brpc::ServerId> {
    std::size_t operator()(const ::brpc::ServerId& tagged_id) const { __builtin_trap() /* STUB: not implemented */; }
};
#elif defined(COMPILER_MSVC)
inline size_t hash_value(const ::brpc::ServerId& tagged_id) { __builtin_trap() /* STUB: not implemented */; }
#endif  // COMPILER
}

#endif  // BRPC_SERVER_ID_H
