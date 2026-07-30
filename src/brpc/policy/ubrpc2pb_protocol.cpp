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


#include <google/protobuf/descriptor.h>         // MethodDescriptor
#include <google/protobuf/message.h>            // Message
#include <gflags/gflags.h>

#include "butil/iobuf.h"                         // butil::IOBuf
#include "butil/strings/string_util.h"
#include "butil/time.h"

#include "brpc/controller.h"               // Controller
#include "brpc/socket.h"                   // Socket
#include "brpc/server.h"                   // Server
#include "brpc/details/server_private_accessor.h"
#include "brpc/span.h"
#include "brpc/errno.pb.h"                 // EREQUEST, ERESPONSE
#include "brpc/details/controller_private_accessor.h"
#include "brpc/policy/most_common_message.h"
#include "brpc/policy/ubrpc2pb_protocol.h"
#include "brpc/compress.h"


namespace brpc {

extern const int64_t IDL_VOID_RESULT;

namespace policy {

static const unsigned int UBRPC_NSHEAD_VERSION = 1000;

void UbrpcAdaptor::ParseNsheadMeta(
    const Server&, const NsheadMessage& request, Controller* cntl,
    NsheadMeta* out_meta) const { __builtin_trap() /* STUB: not implemented */; }

void UbrpcAdaptor::ParseRequestFromIOBuf(
    const NsheadMeta&, const NsheadMessage& raw_req,
    Controller* cntl, google::protobuf::Message* pb_req) const { __builtin_trap() /* STUB: not implemented */; }

static void AppendError(const NsheadMeta& meta,
                        Controller* cntl, butil::IOBuf& buf) { __builtin_trap() /* STUB: not implemented */; }

void UbrpcAdaptor::SerializeResponseToIOBuf(
    const NsheadMeta& meta, Controller* cntl,
    const google::protobuf::Message* pb_res, NsheadMessage* raw_res) const { __builtin_trap() /* STUB: not implemented */; }

static void ParseResponse(Controller* cntl, butil::IOBuf& buf,
                          google::protobuf::Message* res) { __builtin_trap() /* STUB: not implemented */; }

void ProcessUbrpcResponse(InputMessageBase* msg_base) { __builtin_trap() /* STUB: not implemented */; } 

static void SerializeUbrpcRequest(butil::IOBuf* buf, Controller* cntl,
                                  const google::protobuf::Message* request,
                                  mcpack2pb::SerializationFormat format) { __builtin_trap() /* STUB: not implemented */; }

void SerializeUbrpcCompackRequest(butil::IOBuf* buf, Controller* cntl,
                                  const google::protobuf::Message* request) { __builtin_trap() /* STUB: not implemented */; }

void SerializeUbrpcMcpack2Request(butil::IOBuf* buf, Controller* cntl,
                                  const google::protobuf::Message* request) { __builtin_trap() /* STUB: not implemented */; }

void PackUbrpcRequest(butil::IOBuf* buf,
                      SocketMessage**,
                      uint64_t correlation_id,
                      const google::protobuf::MethodDescriptor*,
                      Controller* controller,
                      const butil::IOBuf& request,
                      const Authenticator* /*not supported*/) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace policy
} // namespace brpc
