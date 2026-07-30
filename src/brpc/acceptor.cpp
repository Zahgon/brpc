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


#include <inttypes.h>
#include <gflags/gflags.h>
#include "butil/fd_guard.h"                 // fd_guard 
#include "butil/fd_utility.h"               // make_close_on_exec
#include "butil/time.h"                     // gettimeofday_us
#include "brpc/acceptor.h"
#include "brpc/transport_factory.h"


namespace brpc {

static const int INITIAL_CONNECTION_CAP = 65536;

Acceptor::Acceptor(bthread_keytable_pool_t* pool)
    : InputMessenger()
    , _keytable_pool(pool)
    , _status(UNINITIALIZED)
    , _idle_timeout_sec(-1)
    , _close_idle_tid(INVALID_BTHREAD)
    , _listened_fd(-1)
    , _acception_id(0)
    , _empty_cond(&_map_mutex)
    , _force_ssl(false)
    , _ssl_ctx(NULL) 
    , _socket_mode(SOCKET_MODE_TCP)
    , _bthread_tag(BTHREAD_TAG_DEFAULT) { __builtin_trap() /* STUB: not implemented */; }

Acceptor::~Acceptor() { __builtin_trap() /* STUB: not implemented */; }

int Acceptor::StartAccept(int listened_fd, int idle_timeout_sec,
                          const std::shared_ptr<SocketSSLContext>& ssl_ctx,
                          bool force_ssl) { __builtin_trap() /* STUB: not implemented */; }

void* Acceptor::CloseIdleConnections(void* arg) { __builtin_trap() /* STUB: not implemented */; }

void Acceptor::StopAccept(int /*closewait_ms*/) { __builtin_trap() /* STUB: not implemented */; }

int Acceptor::Initialize() { __builtin_trap() /* STUB: not implemented */; }

// NOTE: Join() can happen before StopAccept()
void Acceptor::Join() { __builtin_trap() /* STUB: not implemented */; }

size_t Acceptor::ConnectionCount() const { __builtin_trap() /* STUB: not implemented */; }

void Acceptor::ListConnections(std::vector<SocketId>* conn_list,
                               size_t max_copied) { __builtin_trap() /* STUB: not implemented */; }

void Acceptor::ListConnections(std::vector<SocketId>* conn_list) { __builtin_trap() /* STUB: not implemented */; }

void Acceptor::OnNewConnectionsUntilEAGAIN(Socket* acception) { __builtin_trap() /* STUB: not implemented */; }

void Acceptor::OnNewConnections(Socket* acception) { __builtin_trap() /* STUB: not implemented */; }

void Acceptor::BeforeRecycle(Socket* sock) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
