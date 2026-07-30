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

#include "brpc/rdma/rdma_handshake_server.h"

#include <limits>
#include <string>
#include <string.h>
#include "butil/iobuf.h"
#include "butil/logging.h"
#include "butil/object_pool.h"
#include "butil/raw_pack.h"
#include "butil/sys_byteorder.h"
#include "brpc/socket.h"
#include "brpc/rdma/rdma_handshake.pb.h"
#include "brpc/rdma/rdma_handshake_constants.h"
#if BRPC_WITH_RDMA
#include "brpc/rdma/rdma_endpoint.h"
#endif

namespace brpc {
namespace rdma {

ServerHandshakeContext* ServerHandshakeContext::Create() { __builtin_trap() /* STUB: not implemented */; }

void ServerHandshakeContext::Destroy() { __builtin_trap() /* STUB: not implemented */; }

// Fallback-only server handshake. Used for any connection that is NOT in RDMA
// mode: builds without RDMA (no RdmaEndpoint exists at all), and RDMA-enabled
// builds where this particular connection is plain TCP. Every RDMA client that
// reaches here is answered with an un-negotiable hello and asked to downgrade
// to TCP on the same connection, then its ACK is drained.

// An intentionally-invalid v2 hello_ver: the client's ValidHelloMessage()
// requires hello_ver==2, so it rejects this and falls back.
static constexpr uint16_t V2_HELLO_VERSION_INVALID = std::numeric_limits<uint16_t>::max();
// Length of the gid field (== sizeof(ibv_gid)), spelled as a literal so this
// compile-switch-independent file stays free of <infiniband/verbs.h>.
static constexpr size_t V3_GID_LEN = 16;

// Consume one complete v2 client hello ("RDMA" + 2B msg_len + body) from
// `source` without interpreting its content (fallback does not negotiate).
// Returns 1 (consumed), 0 (not enough data yet, nothing consumed) or -1 (error).
static int DrainClientHelloV2(butil::IOBuf* source) { __builtin_trap() /* STUB: not implemented */; }

// Consume one complete v3 client hello ("RDM3" + 4B pb_size + protobuf body)
// from `source` without interpreting its content.
// Returns 1 (consumed), 0 (not enough data yet, nothing consumed) or -1 (error).
static int DrainClientHelloV3(butil::IOBuf* source) { __builtin_trap() /* STUB: not implemented */; }

// Reply an un-negotiable hello so the client downgrades to TCP. All body fields
// are zero/invalid so the client's validity check rejects it.
// Returns 0 on success, -1 otherwise.
static int SendUnnegotiableHello(Socket* socket, int version) { __builtin_trap() /* STUB: not implemented */; }

// Fallback handshake for connections that are NOT in RDMA mode.
static ParseResult FallbackServerHandshake(butil::IOBuf* source, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

ParseResult ExecuteServerHandshake(butil::IOBuf* source, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace rdma
}  // namespace brpc
