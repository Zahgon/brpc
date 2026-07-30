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

#include "brpc/tcp_transport.h"
#include "brpc/event_dispatcher.h"

namespace brpc {
DECLARE_bool(usercode_in_coroutine);
DECLARE_bool(usercode_in_pthread);

extern SocketVarsCollector* g_vars;

void TcpTransport::Init(Socket* socket, const SocketOptions& options) { __builtin_trap() /* STUB: not implemented */; }

void TcpTransport::Release(){ __builtin_trap() /* STUB: not implemented */; }

int TcpTransport::Reset(int32_t expected_nref) { __builtin_trap() /* STUB: not implemented */; }

int TcpTransport::CutFromIOBuf(butil::IOBuf* buf) { __builtin_trap() /* STUB: not implemented */; }

std::shared_ptr<AppConnect> TcpTransport::Connect() { __builtin_trap() /* STUB: not implemented */; }

ssize_t TcpTransport::CutFromIOBufList(butil::IOBuf** buf, size_t ndata) { __builtin_trap() /* STUB: not implemented */; }

int TcpTransport::WaitEpollOut(butil::atomic<int>* _epollout_butex,
                               bool pollin, timespec duetime) { __builtin_trap() /* STUB: not implemented */; }

void TcpTransport::ProcessEvent(bthread_attr_t attr) { __builtin_trap() /* STUB: not implemented */; }
void TcpTransport::QueueMessage(InputMessageClosure& input_msg,
                                int* num_bthread_created, bool) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
