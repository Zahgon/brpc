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

#include "brpc/rdma_transport.h"
#include "brpc/event_dispatcher.h"
#include "brpc/tcp_transport.h"
#include "brpc/input_messenger.h"
#include "brpc/rdma/rdma_endpoint.h"
#include "brpc/rdma/rdma_helper.h"

namespace brpc {
DECLARE_bool(usercode_in_coroutine);
DECLARE_bool(usercode_in_pthread);

extern SocketVarsCollector *g_vars;

void RdmaTransport::Init(Socket *socket, const SocketOptions &options) { __builtin_trap() /* STUB: not implemented */; }

void RdmaTransport::Release() { __builtin_trap() /* STUB: not implemented */; }

int RdmaTransport::Reset(int32_t expected_nref) { __builtin_trap() /* STUB: not implemented */; }

std::shared_ptr<AppConnect> RdmaTransport::Connect() { __builtin_trap() /* STUB: not implemented */; }

int RdmaTransport::CutFromIOBuf(butil::IOBuf *buf) { __builtin_trap() /* STUB: not implemented */; }

ssize_t RdmaTransport::CutFromIOBufList(butil::IOBuf **buf, size_t ndata) { __builtin_trap() /* STUB: not implemented */; }

int RdmaTransport::WaitEpollOut(butil::atomic<int> *_epollout_butex,
                                    bool pollin, const timespec duetime) { __builtin_trap() /* STUB: not implemented */; }

void RdmaTransport::ProcessEvent(bthread_attr_t attr) { __builtin_trap() /* STUB: not implemented */; }

void RdmaTransport::QueueMessage(InputMessageClosure& input_msg,
                                 int* num_bthread_created, bool last_msg) { __builtin_trap() /* STUB: not implemented */; }

void RdmaTransport::Debug(std::ostream &os) { __builtin_trap() /* STUB: not implemented */; }

int RdmaTransport::ContextInitOrDie(bool serverOrNot, const void* _options) { __builtin_trap() /* STUB: not implemented */; }

bool RdmaTransport::OptionsAvailableForRdma(const ChannelOptions* opt) { __builtin_trap() /* STUB: not implemented */; }

bool RdmaTransport::OptionsAvailableOverRdma(const ServerOptions* opt) { __builtin_trap() /* STUB: not implemented */; }
} // namespace brpc
#endif
