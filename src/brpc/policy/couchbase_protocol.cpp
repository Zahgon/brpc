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

#include "brpc/policy/couchbase_protocol.h"

#include <gflags/gflags.h>
#include <google/protobuf/descriptor.h>  // MethodDescriptor
#include <google/protobuf/message.h>     // Message

#include "brpc/compress.h"    // ParseFromCompressedData
#include "brpc/controller.h"  // Controller
#include "brpc/couchbase.h"   // CouchbaseRequest, CouchbaseResponse
#include "brpc/details/controller_private_accessor.h"
#include "brpc/details/server_private_accessor.h"
#include "brpc/policy/most_common_message.h"
#include "brpc/server.h"  // Server
#include "brpc/socket.h"  // Socket
#include "brpc/span.h"
#include "butil/containers/flat_map.h"
#include "butil/iobuf.h"    // butil::IOBuf
#include "butil/logging.h"  // LOG()
#include "butil/sys_byteorder.h"
#include "butil/time.h"

namespace brpc {

DECLARE_bool(enable_rpcz);
DECLARE_uint64(max_body_size);

namespace policy {

BAIDU_CASSERT(sizeof(CouchbaseRequestHeader) == 24, must_match);
BAIDU_CASSERT(sizeof(CouchbaseResponseHeader) == 24, must_match);

static uint64_t supported_cmd_map[8];
static pthread_once_t supported_cmd_map_once = PTHREAD_ONCE_INIT;

static void InitSupportedCommandMap() { __builtin_trap() /* STUB: not implemented */; }

inline bool IsSupportedCommand(uint8_t command) { __builtin_trap() /* STUB: not implemented */; }

ParseResult ParseCouchbaseMessage(butil::IOBuf* source, Socket* socket,
                                  bool /*read_eof*/, const void* /*arg*/) { __builtin_trap() /* STUB: not implemented */; }

void ProcessCouchbaseResponse(InputMessageBase* msg_base) { __builtin_trap() /* STUB: not implemented */; }

void SerializeCouchbaseRequest(butil::IOBuf* buf, Controller* cntl,
                               const google::protobuf::Message* request) { __builtin_trap() /* STUB: not implemented */; }

void PackCouchbaseRequest(butil::IOBuf* buf, SocketMessage**,
                          uint64_t /*correlation_id*/,
                          const google::protobuf::MethodDescriptor*,
                          Controller* cntl, const butil::IOBuf& request,
                          const Authenticator* auth) { __builtin_trap() /* STUB: not implemented */; }

const std::string& GetCouchbaseMethodName(
    const google::protobuf::MethodDescriptor*, const Controller*) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace policy
}  // namespace brpc
