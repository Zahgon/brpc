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
#include "butil/iobuf.h"                         // butil::IOBuf
#include "brpc/log.h"
#include "brpc/controller.h"               // Controller
#include "brpc/socket.h"                   // Socket
#include "brpc/server.h"                   // Server
#include "brpc/span.h"
#include "brpc/rpc_dump.h"
#include "brpc/details/server_private_accessor.h"
#include "brpc/details/controller_private_accessor.h"
#include "brpc/nshead_service.h"
#include "brpc/policy/most_common_message.h"
#include "brpc/policy/nshead_protocol.h"
#include "brpc/details/usercode_backup_pool.h"

extern "C" {
void bthread_assign_data(void* data);
}


namespace brpc {

NsheadClosure::NsheadClosure(void* additional_space)
    : _server(NULL)
    , _received_us(0)
    , _do_respond(true)
    , _additional_space(additional_space) { __builtin_trap() /* STUB: not implemented */; }

NsheadClosure::~NsheadClosure() { __builtin_trap() /* STUB: not implemented */; }

void NsheadClosure::DoNotRespond() { __builtin_trap() /* STUB: not implemented */; }

class DeleteNsheadClosure {
public:
    void operator()(NsheadClosure* done) const { __builtin_trap() /* STUB: not implemented */; }
};

void NsheadClosure::Run() { __builtin_trap() /* STUB: not implemented */; }

void NsheadClosure::SetMethodName(const std::string& full_method_name) { __builtin_trap() /* STUB: not implemented */; }

namespace policy {

ParseResult ParseNsheadMessage(butil::IOBuf* source,
                               Socket*, bool /*read_eof*/, const void* /*arg*/) { __builtin_trap() /* STUB: not implemented */; }

namespace {
struct CallMethodInBackupThreadArgs {
    NsheadService* service;
    const Server* server;
    Controller* controller;
    const NsheadMessage* request;
    NsheadMessage* response;
    NsheadClosure* done;
};
}

static void CallMethodInBackupThread(void* void_args) { __builtin_trap() /* STUB: not implemented */; }

static void EndRunningCallMethodInPool(NsheadService* service,
                                       const Server& server,
                                       Controller* controller,
                                       const NsheadMessage& request,
                                       NsheadMessage* response,
                                       NsheadClosure* done) { __builtin_trap() /* STUB: not implemented */; };

void ProcessNsheadRequest(InputMessageBase* msg_base) { __builtin_trap() /* STUB: not implemented */; }

void ProcessNsheadResponse(InputMessageBase* msg_base) { __builtin_trap() /* STUB: not implemented */; }

bool VerifyNsheadRequest(const InputMessageBase* msg_base) { __builtin_trap() /* STUB: not implemented */; }

void SerializeNsheadRequest(butil::IOBuf* request_buf, Controller* cntl,
                            const google::protobuf::Message* req_base) { __builtin_trap() /* STUB: not implemented */; }

void PackNsheadRequest(
    butil::IOBuf* packet_buf,
    SocketMessage**,
    uint64_t correlation_id,
    const google::protobuf::MethodDescriptor*,
    Controller* cntl,
    const butil::IOBuf& request,
    const Authenticator*) { __builtin_trap() /* STUB: not implemented */; }

} // namespace policy
} // namespace brpc
