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

#if BRPC_WITH_UBRING

#include <errno.h>

#include <gflags/gflags.h>
#include <array>
#include "butil/fd_utility.h"
#include "butil/logging.h"                   // CHECK, LOG
#include "butil/sys_byteorder.h"             // HostToNet,NetToHost
#include "bthread/bthread.h"
#include "brpc/errno.pb.h"
#include "brpc/event_dispatcher.h"
#include "brpc/input_messenger.h"
#include "brpc/socket.h"
#include "brpc/reloadable_flags.h"
#include "brpc/ubshm/ub_helper.h"
#include "brpc/ubshm/ub_endpoint.h"
#include "brpc/ubshm/shm/shm_def.h"
#include "brpc/ubshm/common/common.h"
#include "brpc/ubshm_transport.h"
#include "brpc/ubshm/ubr_trx.h"

DECLARE_int32(task_group_ntags);

namespace brpc {
DECLARE_bool(log_connection_close);
namespace ubring {

extern bool g_skip_ub_init;
DEFINE_int32(data_queue_size, 4, "data queue size for UB");
DEFINE_bool(ub_trace_verbose, false, "Print log message verbosely");
BRPC_VALIDATE_GFLAG(ub_trace_verbose, brpc::PassValidate);
DEFINE_int32(ub_poller_num, 1, "Poller number in ub polling mode.");
DEFINE_bool(ub_poller_yield, false, "Yield thread in RDMA polling mode.");
DEFINE_bool(ub_edisp_unsched, false, "Disable event dispatcher schedule");
DEFINE_bool(ub_disable_bthread, false, "Disable bthread in RDMA");

static const size_t MIN_ONCE_READ = 4096;
static const size_t MAX_ONCE_READ = 524288;
static const size_t IOBUF_IOV_MAX = 256;

static const char* MAGIC_STR = "UB";
static const size_t MAGIC_STR_LEN = 2;
static const size_t HELLO_MSG_LEN_MIN = 64;
static const size_t ACK_MSG_LEN = 4;
static uint16_t g_ub_hello_msg_len = 64;
static uint16_t g_ub_hello_version = 2;
static uint16_t g_ub_impl_version = 1;

static const uint32_t ACK_MSG_UB_OK = 0x1;

static butil::Mutex* g_ubring_resource_mutex = NULL;

void HelloMessage::Serialize(void* data) const { __builtin_trap() /* STUB: not implemented */; }

void HelloMessage::Deserialize(void* data) { __builtin_trap() /* STUB: not implemented */; }

std::string HelloMessage::toString() const { __builtin_trap() /* STUB: not implemented */; }

UBShmEndpoint::UBShmEndpoint(Socket* s)
    : _socket(s)
    , _socket_id(s ? s->id() : INVALID_SOCKET_ID)
    , _state(UNINIT)
    , _ub_ring(nullptr)
    , _cq_sid(INVALID_SOCKET_ID)
{ __builtin_trap() /* STUB: not implemented */; }

UBShmEndpoint::~UBShmEndpoint() { __builtin_trap() /* STUB: not implemented */; }

void UBShmEndpoint::Reset() { __builtin_trap() /* STUB: not implemented */; }

void UBConnect::StartConnect(const Socket* socket,
                               void (*done)(int err, void* data),
                               void* data) { __builtin_trap() /* STUB: not implemented */; }

void UBConnect::StopConnect(Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

void UBConnect::Run() { __builtin_trap() /* STUB: not implemented */; }

static void TryReadOnTcpDuringRdmaEst(Socket* s) { __builtin_trap() /* STUB: not implemented */; }

void UBShmEndpoint::OnNewDataFromTcp(Socket* m) { __builtin_trap() /* STUB: not implemented */; }
bool HelloNegotiationValid(HelloMessage& msg) { __builtin_trap() /* STUB: not implemented */; }

static const int WAIT_TIMEOUT_MS = 50;

int UBShmEndpoint::ReadFromFd(void* data, size_t len) { __builtin_trap() /* STUB: not implemented */; }

int UBShmEndpoint::WriteToFd(void* data, size_t len) { __builtin_trap() /* STUB: not implemented */; }

inline void UBShmEndpoint::TryReadOnTcp() { __builtin_trap() /* STUB: not implemented */; }

void* UBShmEndpoint::ProcessHandshakeAtClient(void* arg) { __builtin_trap() /* STUB: not implemented */; }

void* UBShmEndpoint::ProcessHandshakeAtServer(void* arg) { __builtin_trap() /* STUB: not implemented */; }

bool UBShmEndpoint::IsWritable() const { __builtin_trap() /* STUB: not implemented */; }

ssize_t UBShmEndpoint::CutFromIOBufList(butil::IOBuf** from, size_t ndata) { __builtin_trap() /* STUB: not implemented */; }

int UBShmEndpoint::AllocateClientResources(ubring::SHM* local_trx_shm, const char* shm_name) { __builtin_trap() /* STUB: not implemented */; }

int UBShmEndpoint::AllocateServerResources(ubring::SHM* remote_trx_shm, ubring::SHM* local_trx_shm) { __builtin_trap() /* STUB: not implemented */; }

void UBShmEndpoint::DeallocateResources() { __builtin_trap() /* STUB: not implemented */; }

void UBShmEndpoint::PollIn(UBShmEndpoint* ep, uint32_t ep_event) { __builtin_trap() /* STUB: not implemented */; }

void UBShmEndpoint::PollOut(UBShmEndpoint* ep, uint32_t ep_event) { __builtin_trap() /* STUB: not implemented */; }

int UBShmEndpoint::GlobalInitialize() { __builtin_trap() /* STUB: not implemented */; }

void UBShmEndpoint::GlobalRelease() { __builtin_trap() /* STUB: not implemented */; }

std::vector<UBShmEndpoint::PollerGroup> UBShmEndpoint::_poller_groups;

int UBShmEndpoint::PollingModeInitialize(bthread_tag_t tag,
                                        std::function<void()> callback,
                                        std::function<void()> init_fn,
                                        std::function<void()> release_fn) { __builtin_trap() /* STUB: not implemented */; }

void UBShmEndpoint::PollingModeRelease(bthread_tag_t tag) { __builtin_trap() /* STUB: not implemented */; }

void UBShmEndpoint::PollerRegisterEvent(CqSidOp::OpType op, uint32_t events) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace ubring
}  // namespace brpc

#endif  // if BRPC_WITH_UBRING
