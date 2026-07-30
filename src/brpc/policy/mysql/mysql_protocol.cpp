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

// Authors: Yang,Liming (yangliming01@baidu.com)

#include <google/protobuf/descriptor.h>  // MethodDescriptor
#include <google/protobuf/message.h>     // Message
#include <gflags/gflags.h>
#include <sstream>
#include "butil/logging.h"  // LOG()
#include "butil/time.h"
#include "butil/iobuf.h"  // butil::IOBuf
#include "butil/sys_byteorder.h"
#include "brpc/controller.h"  // Controller
#include "brpc/details/controller_private_accessor.h"
#include "brpc/socket.h"  // Socket
#include "brpc/server.h"  // Server
#include "brpc/details/server_private_accessor.h"
#include "brpc/span.h"
#include "brpc/policy/mysql/mysql.h"
#include "brpc/policy/mysql/mysql_authenticator.h"
#include "brpc/policy/mysql/mysql_protocol.h"
#include "brpc/policy/mysql/mysql_auth_scramble.h"

namespace brpc {

DECLARE_bool(enable_rpcz);

namespace policy {

DEFINE_bool(mysql_verbose, false, "Print all mysql requests and responses");

void MysqlParseAuthenticator(const butil::StringPiece& raw,
                             std::string* user,
                             std::string* password,
                             std::string* schema,
                             std::string* collation);
void MysqlParseParams(const butil::StringPiece& raw, std::string* params);
// pack mysql authentication_data
int MysqlPackAuthenticator(const MysqlReply::Auth& auth,
                           const butil::StringPiece& user,
                           const butil::StringPiece& password,
                           const butil::StringPiece& schema,
                           const butil::StringPiece& collation,
                           std::string* auth_cmd);
int MysqlPackParams(const butil::StringPiece& params, std::string* param_cmd);

namespace {
// The connection-phase handshake spans several packets, so it needs per-connection
// (not per-RPC) scratch state. Rather than add a field to the shared Controller, we
// reuse the per-connection AuthContext: group() tracks the auth step, and (for
// caching_sha2_password below) roles() stashes the salt across the RSA round trip.
const char* auth_step[] = {"AUTH_OK", "PARAMS_OK"};

// Extra AuthContext group/state markers for the caching_sha2_password
// multi-round-trip exchange.  After the client sends the 32-byte fast
// scramble in its HandshakeResponse41 (group still default/empty), the
// server may answer with an AuthMoreData status byte.  These markers track
// where we are in that follow-up handshake so re-entries pick the right
// branch:
//   CACHE_SHA2_SENT   : sent the fast scramble; awaiting the server's
//                       AuthMoreData (0x03 fast-auth / 0x04 full-auth) or OK.
//   CACHE_SHA2_PUBKEY : on plain TCP full-auth, we requested the RSA public
//                       key (sent 0x02); awaiting the AuthMoreData carrying
//                       the PEM, after which we send the RSA-encrypted pw.
const char* kCacheSha2Sent = "CACHE_SHA2_SENT";
const char* kCacheSha2Pubkey = "CACHE_SHA2_PUBKEY";

// Frames |payload| as a single MySQL packet: 3-byte little-endian payload
// length + 1-byte sequence id, then the payload, and writes it to |fd|.
// |seq| is the sequence id the packet must carry (the previous server
// packet's seq + 1, per the MySQL packet-sequence rule).
static void WriteMysqlAuthPacket(int fd, const std::string& payload, uint8_t seq) { __builtin_trap() /* STUB: not implemented */; }

struct InputResponse : public InputMessageBase {
    bthread_id_t id_wait;
    MysqlResponse response;

    // @InputMessageBase
    void DestroyImpl() { __builtin_trap() /* STUB: not implemented */; }
};

bool PackRequest(butil::IOBuf* buf,
                 ControllerPrivateAccessor& accessor,
                 const butil::IOBuf& request) { __builtin_trap() /* STUB: not implemented */; }

ParseError HandleAuthentication(const InputResponse* msg, const Socket* socket, PipelinedInfo* pi) { __builtin_trap() /* STUB: not implemented */; }

ParseError HandlePrepareStatement(const InputResponse* msg,
                                  const Socket* socket,
                                  PipelinedInfo* pi) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace

// "Message" = "Response" as we only implement the client for mysql.
ParseResult ParseMysqlMessage(butil::IOBuf* source,
                              Socket* socket,
                              bool /*read_eof*/,
                              const void* /*arg*/) { __builtin_trap() /* STUB: not implemented */; }

void ProcessMysqlResponse(InputMessageBase* msg_base) { __builtin_trap() /* STUB: not implemented */; }

void SerializeMysqlRequest(butil::IOBuf* buf,
                           Controller* cntl,
                           const google::protobuf::Message* request) { __builtin_trap() /* STUB: not implemented */; }

void PackMysqlRequest(butil::IOBuf* buf,
                      SocketMessage**,
                      uint64_t /*correlation_id*/,
                      const google::protobuf::MethodDescriptor*,
                      Controller* cntl,
                      const butil::IOBuf& request,
                      const Authenticator* auth) { __builtin_trap() /* STUB: not implemented */; }

const std::string& GetMysqlMethodName(const google::protobuf::MethodDescriptor*,
                                      const Controller*) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace policy
}  // namespace brpc
