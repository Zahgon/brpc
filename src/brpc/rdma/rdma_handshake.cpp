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

#if BRPC_WITH_RDMA

#include "brpc/rdma/rdma_handshake.h"
#include "brpc/rdma/rdma_handshake_constants.h"

#include <string.h>
#include <algorithm>            // std::min
#include <string>
#include <limits>
#include <gflags/gflags.h>
#include "butil/iobuf.h"        // IOBuf, IOPortal, IOBufAsZeroCopy*Stream
#include "butil/sys_byteorder.h"
#include "butil/raw_pack.h"      // RawPacker, RawUnpacker
#include "brpc/socket.h"
#include "brpc/rdma/rdma_endpoint.h"
#include "brpc/rdma/rdma_helper.h"
#include "brpc/rdma_transport.h"
#include "brpc/rdma/rdma_handshake.pb.h"
#include "butil/object_pool.h"

namespace brpc {
namespace rdma {

DEFINE_int32(rdma_client_handshake_version, 2,
             "RDMA handshake protocol version used by client. "
             "2 = legacy 'RDMA' magic (default, compatible with all servers); "
             "3 = new 'RDM3' protobuf-based handshake "
             "(MUST only be enabled after target servers support v3).");
DECLARE_bool(rdma_trace_verbose);

extern const uint16_t MIN_QP_SIZE;
extern const uint16_t MIN_BLOCK_SIZE;
extern uint32_t g_rdma_recv_block_size;
extern bool g_skip_rdma_init;

extern int (*IbvQueryEce)(ibv_qp*, ibv_ece*);

DEFINE_bool(rdma_ece, false, "Enable end-to-end ECE (Enhanced Connection Establishment) "
                             "negotiation in the RDMA v3 handshake. Automatically degrades "
                             "to no-ECE when the peer, the local libibverbs, or set_ece "
                             "does not support it. Acts as a kill switch (default off).");

DECLARE_bool(rdma_trace_verbose);

namespace v2_wire {

void HelloMessage::Serialize(void* data) const { __builtin_trap() /* STUB: not implemented */; }

void HelloMessage::Deserialize(void* data) { __builtin_trap() /* STUB: not implemented */; }

static bool ValidHelloMessage(const HelloMessage& msg) { __builtin_trap() /* STUB: not implemented */; }

static void TranslateV2Hello(const HelloMessage& msg, ParsedHello* out) { __builtin_trap() /* STUB: not implemented */; }

RemoteHelloResult ReadBodyAndNegotiate(RdmaEndpoint* ep, ParsedHello* remote) { __builtin_trap() /* STUB: not implemented */; }

int DrainBytes(RdmaEndpoint* ep, size_t n) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace v2_wire

int RdmaHandshakeClientV2::SendLocalHello() { __builtin_trap() /* STUB: not implemented */; }

RemoteHelloResult RdmaHandshakeClientV2::ReceiveAndParseRemoteHello(ParsedHello* remote) { __builtin_trap() /* STUB: not implemented */; }

// Parse one complete v2 client hello out of `_source` (non-blocking).
// v2 hello: [ "RDMA" 4B ][ msg_len 2B ][ 34B ... ], base total = 40B.
RemoteHelloResult RdmaHandshakeServerV2::ReceiveAndParseRemoteHello(ParsedHello* remote) { __builtin_trap() /* STUB: not implemented */; }

int RdmaHandshakeServerV2::SendLocalHello() { __builtin_trap() /* STUB: not implemented */; }

namespace v3_wire {

bool ValidRdmaHello(const RdmaHello& msg) { __builtin_trap() /* STUB: not implemented */; }

void FillLocalRdmaHello(const RdmaEndpoint* ep, RdmaHello* msg) { __builtin_trap() /* STUB: not implemented */; }

int ReadAndParseV3Hello(RdmaEndpoint* ep, RdmaHello* out) { __builtin_trap() /* STUB: not implemented */; }

int WriteV3Hello(RdmaEndpoint* ep, const RdmaHello& msg) { __builtin_trap() /* STUB: not implemented */; }

void TranslateHello(const RdmaHello& msg, ParsedHello* out) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace v3_wire

int RdmaHandshakeClientV3::SendLocalHello() { __builtin_trap() /* STUB: not implemented */; }

RemoteHelloResult RdmaHandshakeClientV3::ReceiveAndParseRemoteHello(ParsedHello* remote) { __builtin_trap() /* STUB: not implemented */; }

// Parse one complete v3 client hello out of `_source` (non-blocking).
// v3 hello: [ "RDM3" 4B ][ pb_size 4B (big-endian) ][ RdmaHello ]
RemoteHelloResult RdmaHandshakeServerV3::ReceiveAndParseRemoteHello(ParsedHello* remote) { __builtin_trap() /* STUB: not implemented */; }

int RdmaHandshakeServerV3::SendLocalHello() { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<RdmaHandshake> CreateClientHandshake(RdmaEndpoint* ep) { __builtin_trap() /* STUB: not implemented */; }

std::unique_ptr<RdmaHandshake> CreateServerHandshakeByMagic(
    RdmaEndpoint* ep, butil::IOBuf* source, const uint8_t magic[HELLO_MAGIC_LEN]) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace rdma
}  // namespace brpc

#endif  // BRPC_WITH_RDMA
