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

#ifndef BUTIL_DETAILS_EXTENDED_ENDPOINT_H
#define BUTIL_DETAILS_EXTENDED_ENDPOINT_H

#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/un.h>
#include <mutex>
#include <unordered_set>
#include "butil/endpoint.h"
#include "butil/logging.h"
#include "butil/strings/string_piece.h"
#include "butil/resource_pool.h"
#include "butil/memory/singleton_on_pthread_once.h"

namespace butil {
namespace details {

#if __cplusplus >= 201103L
static_assert(sizeof(EndPoint) == sizeof(EndPoint::ip) + sizeof(EndPoint::port),
        "EndPoint size mismatch with the one in POD-style, may cause ABI problem");
#endif

// For ipv6/unix socket address.
//
// We have to keep butil::EndPoint ABI compatible because it is used so widely, and the size of butil::EndPoint is
// too small to store more information such as ipv6 address.
// We store enough information about endpoint in such tiny struct by putting real things in another big object
// holding by ResourcePool. The EndPoint::ip saves ResourceId, while EndPoint::port denotes if the EndPoint object
// is an old style ipv4 endpoint.
// Note that since ResourcePool has been implemented in bthread, we copy it into this repo and change its namespace to
// butil::details. Those two headers will not be published.

// If EndPoint.port equals to this value, we should get the extended endpoint in resource pool.
const static int EXTENDED_ENDPOINT_PORT = 123456789;

class ExtendedEndPoint;

// A global unordered set to dedup ExtendedEndPoint
// ExtendedEndPoints which have same ipv6/unix socket address must have same id,
// so that user can simply use the value of EndPoint for comparision.
class GlobalEndPointSet {
public:
    ExtendedEndPoint* insert(ExtendedEndPoint* p);

    void erase(ExtendedEndPoint* p);

    static GlobalEndPointSet* instance() { __builtin_trap() /* STUB: not implemented */; }

private:
    struct Hash {
        size_t operator()(ExtendedEndPoint* const& p) const;
    };

    struct Equals {
        bool operator()(ExtendedEndPoint* const& p1, ExtendedEndPoint* const& p2) const;
    };

    typedef std::unordered_set<ExtendedEndPoint*, Hash, Equals> SetType;
    SetType _set;
    std::mutex _mutex;
};

class ExtendedEndPoint {
public:
    // Construct ExtendedEndPoint.
    // User should use create() functions to get ExtendedEndPoint instance.
    ExtendedEndPoint(void) { __builtin_trap() /* STUB: not implemented */; }

public:
    // Create ExtendedEndPoint.
    // If creation is successful, create()s will embed the ExtendedEndPoint instance in the given EndPoint*,
    // and return it as well. Or else, the given EndPoint* won't be touched.
    //
    // The format of the parameter is inspired by nginx.
    // Valid forms are:
    // - ipv6
    // without port: [2400:da00::3b0b]
    // with    port: [2400:da00::3b0b]:8080
    // - unix domain socket
    // abslute path : unix:/path/to/file.sock
    // relative path: unix:path/to/file.sock

    static ExtendedEndPoint* create(StringPiece sp, EndPoint* ep) { __builtin_trap() /* STUB: not implemented */; }

    static ExtendedEndPoint* create(StringPiece sp, int port, EndPoint* ep) { __builtin_trap() /* STUB: not implemented */; }

    static ExtendedEndPoint* create(sockaddr_storage* ss, socklen_t size, EndPoint* ep) { __builtin_trap() /* STUB: not implemented */; }

    // Get ExtendedEndPoint instance from EndPoint
    static ExtendedEndPoint* address(const EndPoint& ep) { __builtin_trap() /* STUB: not implemented */; }

    // Check if an EndPoint has embedded ExtendedEndPoint
    static bool is_extended(const butil::EndPoint& ep) { __builtin_trap() /* STUB: not implemented */; }

private:
    friend class GlobalEndPointSet;

    static GlobalEndPointSet* global_set() { __builtin_trap() /* STUB: not implemented */; }

    static ExtendedEndPoint* new_extended_endpoint(sa_family_t family) { __builtin_trap() /* STUB: not implemented */; }

    void embed_to(EndPoint* ep) const { __builtin_trap() /* STUB: not implemented */; }

    static ExtendedEndPoint* dedup(ExtendedEndPoint* eep) { __builtin_trap() /* STUB: not implemented */; }

public:

    void dec_ref(void) { __builtin_trap() /* STUB: not implemented */; }

    void inc_ref(void) { __builtin_trap() /* STUB: not implemented */; }

    sa_family_t family(void) const { __builtin_trap() /* STUB: not implemented */; }

    int to(sockaddr_storage* ss) const { __builtin_trap() /* STUB: not implemented */; }

    void to(EndPointStr* ep_str) const { __builtin_trap() /* STUB: not implemented */; }

    int to_hostname(char* host, size_t host_len) const { __builtin_trap() /* STUB: not implemented */; }

private:
    static const size_t UDS_PATH_SIZE = sizeof(sockaddr_un::sun_path);

    butil::atomic<int64_t> _ref_count;
    butil::ResourceId<ExtendedEndPoint> _id;
    size_t _hash;  // pre-compute hash code of sockaddr for saving unordered_set query time
    socklen_t _socklen; // valid data length of sockaddr
    union {
        sockaddr sa;
        sockaddr_in6 in6;
        sockaddr_un un;
        sockaddr_storage ss;
    } _u;
};

inline ExtendedEndPoint* GlobalEndPointSet::insert(ExtendedEndPoint* p) { __builtin_trap() /* STUB: not implemented */; }

inline void GlobalEndPointSet::erase(ExtendedEndPoint* p) { __builtin_trap() /* STUB: not implemented */; }

inline size_t GlobalEndPointSet::Hash::operator()(ExtendedEndPoint* const& p) const { __builtin_trap() /* STUB: not implemented */; }

inline bool GlobalEndPointSet::Equals::operator()(ExtendedEndPoint* const& p1, ExtendedEndPoint* const& p2) const { __builtin_trap() /* STUB: not implemented */; }

} // namespace details
} // namespace butil

#endif // BUTIL_DETAILS_EXTENDED_ENDPOINT_H
