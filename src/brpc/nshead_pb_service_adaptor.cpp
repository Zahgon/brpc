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

#include "brpc/nshead_pb_service_adaptor.h"

#include "brpc/controller.h"               // Controller
#include "brpc/socket.h"                   // Socket
#include "brpc/server.h"                   // Server
#include "brpc/span.h"
#include "brpc/details/server_private_accessor.h"
#include "brpc/details/controller_private_accessor.h"
#include "brpc/policy/most_common_message.h"

#include "butil/iobuf.h"                         // butil::IOBuf
#include "butil/strings/string_util.h"
#include "butil/time.h"


namespace brpc {

struct SendNsheadPbResponse : public google::protobuf::Closure {
    SendNsheadPbResponse(const NsheadPbServiceAdaptor* adaptor,
                         Controller* cntl,
                         NsheadMessage* ns_res,
                         NsheadClosure* done);
    ~SendNsheadPbResponse() { __builtin_trap() /* STUB: not implemented */; }

    void Run();

    NsheadMeta meta;
    const NsheadPbServiceAdaptor* adaptor;
    Controller* cntl;
    std::unique_ptr<google::protobuf::Message> pbreq;
    std::unique_ptr<google::protobuf::Message> pbres;
    NsheadMessage* ns_res;
    NsheadClosure* done;
    MethodStatus* status;
};

extern const size_t SendNsheadPbResponseSize = sizeof(SendNsheadPbResponse);

SendNsheadPbResponse::SendNsheadPbResponse(
    const NsheadPbServiceAdaptor* adaptor2,
    Controller* cntl2,
    NsheadMessage* ns_res2,
    NsheadClosure* done2)
    : adaptor(adaptor2)
    , cntl(cntl2)
    , ns_res(ns_res2)
    , done(done2)
    , status(NULL) { __builtin_trap() /* STUB: not implemented */; }

void SendNsheadPbResponse::Run() { __builtin_trap() /* STUB: not implemented */; }

void NsheadPbServiceAdaptor::ProcessNsheadRequest(
    const Server& server, Controller* controller,
    const NsheadMessage& request, NsheadMessage* response,
    NsheadClosure* done) { __builtin_trap() /* STUB: not implemented */; } 

} // namespace brpc
