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

#include "butil/time.h"
#include "butil/iobuf.h"                        // butil::IOBuf

#include "brpc/controller.h"               // Controller
#include "brpc/socket.h"                   // Socket
#include "brpc/server.h"                   // Server
#include "brpc/details/server_private_accessor.h"
#include "brpc/span.h"
#include "brpc/errno.pb.h"                 // EREQUEST, ERESPONSE
#include "brpc/details/controller_private_accessor.h"
#include "brpc/policy/most_common_message.h"
#include "brpc/policy/nova_pbrpc_protocol.h"
#include "brpc/compress.h"


namespace brpc {
namespace policy {

// Protocol of NOVA PBRPC:
//  - It doesn't support authentication, attachment and compression
//  - The head is nshead, followed by the request body, without meta field,
//    fields in nshead are NOT in network order.
//  - Can not send feedback on failure.
//  - There should be only one user service in server because there's no service
//    information in the request, |reserved| field in nshead is the method index
//  - |id|, |version| and |provider| in head are undefined, |magic_num| should be
//    NSHEAD_MAGIC in both request and response
static const unsigned short NOVA_SNAPPY_COMPRESS_FLAG = 0x1u;

void NovaServiceAdaptor::ParseNsheadMeta(
    const Server& svr, const NsheadMessage& request, Controller* cntl,
    NsheadMeta* out_meta) const { __builtin_trap() /* STUB: not implemented */; }

void NovaServiceAdaptor::ParseRequestFromIOBuf(
    const NsheadMeta& meta, const NsheadMessage& raw_req,
    Controller* cntl, google::protobuf::Message* pb_req) const { __builtin_trap() /* STUB: not implemented */; }

void NovaServiceAdaptor::SerializeResponseToIOBuf(
    const NsheadMeta&, Controller* cntl,
    const google::protobuf::Message* pb_res, NsheadMessage* raw_res) const { __builtin_trap() /* STUB: not implemented */; }

void ProcessNovaResponse(InputMessageBase* msg_base) { __builtin_trap() /* STUB: not implemented */; } 

void SerializeNovaRequest(butil::IOBuf* buf, Controller* cntl,
                          const google::protobuf::Message* request) { __builtin_trap() /* STUB: not implemented */; }

void PackNovaRequest(butil::IOBuf* buf,
                     SocketMessage**,
                     uint64_t correlation_id,
                     const google::protobuf::MethodDescriptor* method,
                     Controller* controller,
                     const butil::IOBuf& request,
                     const Authenticator* /*not supported*/) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace policy
} // namespace brpc
