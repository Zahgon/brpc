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


#include <gflags/gflags.h>
#include "butil/fd_guard.h"                      // fd_guard
#include "butil/logging.h"                       // CHECK
#include "butil/time.h"                          // cpuwide_time_us
#include "butil/fd_utility.h"                    // make_non_blocking
#include "bthread/bthread.h"                     // bthread_start_background
#include "bthread/unstable.h"                   // bthread_flush
#include "bvar/bvar.h"                          // bvar::Adder
#include "brpc/options.pb.h"               // ProtocolType
#include "brpc/reloadable_flags.h"         // BRPC_VALIDATE_GFLAG
#include "brpc/protocol.h"                 // ListProtocols
#include "brpc/rdma/rdma_endpoint.h"
#include "brpc/input_messenger.h"
#include "brpc/transport_factory.h"

namespace brpc {

InputMessenger* g_messenger = NULL;
static pthread_once_t g_messenger_init = PTHREAD_ONCE_INIT;
static void InitClientSideMessenger() { __builtin_trap() /* STUB: not implemented */; }
InputMessenger* get_or_new_client_side_messenger() { __builtin_trap() /* STUB: not implemented */; }

static ProtocolType FindProtocolOfHandler(const InputMessageHandler& h);

// NOTE: This flag was true by default before r31206. But since we have
// /connections to view all the active connections, logging closing does not
// help much to locate problems, and crashings are unlikely to be associated
// with an EOF.
DEFINE_bool(log_connection_close, false,
            "Print log when remote side closes the connection");
BRPC_VALIDATE_GFLAG(log_connection_close, PassValidate);

DEFINE_bool(socket_keepalive, false,
            "Enable keepalive of sockets if this value is true");

DEFINE_int32(socket_keepalive_idle_s, -1,
             "Set idle time for socket keepalive in seconds if this value is positive");

DEFINE_int32(socket_keepalive_interval_s, -1,
             "Set interval between keepalives in seconds if this value is positive");

DEFINE_int32(socket_keepalive_count, -1,
             "Set number of keepalives before death if this value is positive");

DEFINE_int32(socket_tcp_user_timeout_ms, -1,
             "If this value is positive, set number of milliseconds that transmitted "
             "data may remain unacknowledged, or bufferred data may remain untransmitted "
             "(due to zero window size) before TCP will forcibly close the corresponding "
             "connection and return ETIMEDOUT to the application. Only linux supports "
             "TCP_USER_TIMEOUT.");

DECLARE_bool(usercode_in_pthread);
DECLARE_bool(usercode_in_coroutine);
DECLARE_uint64(max_body_size);

const size_t MSG_SIZE_WINDOW = 10;  // Take last so many message into stat.
const size_t MIN_ONCE_READ = 4096;
const size_t MAX_ONCE_READ = 524288;

ParseResult InputMessenger::CutInputMessage(
        Socket* m, size_t* index, bool read_eof) { __builtin_trap() /* STUB: not implemented */; }

void* ProcessInputMessage(void* void_arg) { __builtin_trap() /* STUB: not implemented */; }

struct RunLastMessage {
    inline void operator()(InputMessageBase* last_msg) { __builtin_trap() /* STUB: not implemented */; }
};

InputMessageClosure::~InputMessageClosure() noexcept(false) { __builtin_trap() /* STUB: not implemented */; }

void InputMessageClosure::reset(InputMessageBase* m) { __builtin_trap() /* STUB: not implemented */; }

int InputMessenger::ProcessNewMessage(
        Socket* m, ssize_t bytes, bool read_eof,
        const uint64_t received_us, const uint64_t base_realtime,
        InputMessageClosure& last_msg) { __builtin_trap() /* STUB: not implemented */; }

void InputMessenger::OnNewMessages(Socket* m) { __builtin_trap() /* STUB: not implemented */; }

InputMessenger::InputMessenger(size_t capacity)
    : _handlers(NULL)
    , _max_index(-1)
    , _non_protocol(false)
    , _capacity(capacity) { __builtin_trap() /* STUB: not implemented */; }

InputMessenger::~InputMessenger() { __builtin_trap() /* STUB: not implemented */; }

int InputMessenger::AddHandler(const InputMessageHandler& handler) { __builtin_trap() /* STUB: not implemented */; }

int InputMessenger::AddNonProtocolHandler(const InputMessageHandler& handler) { __builtin_trap() /* STUB: not implemented */; }

int InputMessenger::Create(const butil::EndPoint& remote_side,
                           time_t health_check_interval_s,
                           SocketId* id) { __builtin_trap() /* STUB: not implemented */; }

int InputMessenger::Create(SocketOptions options, SocketId* id) { __builtin_trap() /* STUB: not implemented */; }

int InputMessenger::FindProtocolIndex(const char* name) const { __builtin_trap() /* STUB: not implemented */; }

int InputMessenger::FindProtocolIndex(ProtocolType type) const { __builtin_trap() /* STUB: not implemented */; }

const char* InputMessenger::NameOfProtocol(int n) const { __builtin_trap() /* STUB: not implemented */; }

static ProtocolType FindProtocolOfHandler(const InputMessageHandler& h) { __builtin_trap() /* STUB: not implemented */; }

void InputMessageBase::Destroy() { __builtin_trap() /* STUB: not implemented */; }

Socket* InputMessageBase::ReleaseSocket() { __builtin_trap() /* STUB: not implemented */; }

InputMessageBase::~InputMessageBase() { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
