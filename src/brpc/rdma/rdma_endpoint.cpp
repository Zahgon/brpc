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

#include <gflags/gflags.h>
#include "butil/fd_utility.h"
#include "butil/logging.h"                   // CHECK, LOG
#include "butil/sys_byteorder.h"             // HostToNet,NetToHost
#include "bthread/bthread.h"
#include "brpc/errno.pb.h"
#include "brpc/event_dispatcher.h"
#include "brpc/input_messenger.h"
#include "brpc/socket.h"
#include "brpc/reloadable_flags.h"
#include "brpc/rdma/block_pool.h"
#include "brpc/rdma/rdma_helper.h"
#include "brpc/rdma/rdma_endpoint.h"
#include "brpc/rdma_transport.h"
#include "brpc/rdma/rdma_handshake.h"
#include "brpc/rdma/rdma_handshake_constants.h"

DECLARE_int32(task_group_ntags);

namespace brpc {
namespace rdma {

extern ibv_cq* (*IbvCreateCq)(ibv_context*, int, void*, ibv_comp_channel*, int);
extern int (*IbvDestroyCq)(ibv_cq*);
extern ibv_comp_channel* (*IbvCreateCompChannel)(ibv_context*);
extern int (*IbvDestroyCompChannel)(ibv_comp_channel*);
extern int (*IbvGetCqEvent)(ibv_comp_channel*, ibv_cq**, void**);
extern void (*IbvAckCqEvents)(ibv_cq*, unsigned int);
extern ibv_qp* (*IbvCreateQp)(ibv_pd*, ibv_qp_init_attr*);
extern int (*IbvModifyQp)(ibv_qp*, ibv_qp_attr*, ibv_qp_attr_mask);
extern int (*IbvQueryQp)(ibv_qp*, ibv_qp_attr*, ibv_qp_attr_mask, ibv_qp_init_attr*);
extern int (*IbvDestroyQp)(ibv_qp*);
extern int (*IbvQueryEce)(ibv_qp*, ibv_ece*);
extern int (*IbvSetEce)(ibv_qp*, ibv_ece*);
extern bool g_skip_rdma_init;

DEFINE_int32(rdma_sq_size, 128, "SQ size for RDMA");
DEFINE_int32(rdma_rq_size, 128, "RQ size for RDMA");
DEFINE_bool(rdma_recv_zerocopy, true, "Enable zerocopy for receive side");
DEFINE_int32(rdma_zerocopy_min_size, 512, "The minimal size for receive zerocopy");
DEFINE_int32(rdma_cqe_poll_once, 32, "The maximum of cqe number polled once.");
DEFINE_int32(rdma_prepared_qp_size, 128, "SQ and RQ size for prepared QP.");
DEFINE_int32(rdma_prepared_qp_cnt, 1024, "Initial count of prepared QP.");
DEFINE_bool(rdma_trace_verbose, false, "Print log message verbosely");
BRPC_VALIDATE_GFLAG(rdma_trace_verbose, brpc::PassValidate);
DEFINE_bool(rdma_use_polling, false, "Use polling mode for RDMA.");
DEFINE_int32(rdma_poller_num, 1, "Poller number in RDMA polling mode.");
DEFINE_bool(rdma_poller_yield, false, "Yield thread in RDMA polling mode.");
DEFINE_bool(rdma_disable_bthread, false, "Disable bthread in RDMA");

static const size_t IOBUF_BLOCK_HEADER_LEN = 32; // implementation-dependent

// DO NOT change this value unless you know the safe value!!!
// This is the number of reserved WRs in SQ/RQ for pure ACK.
extern const size_t RESERVED_WR_NUM = 3;

// The local recv block size, set during GlobalInitialize.
uint32_t g_rdma_recv_block_size = 0;

// static const uint32_t MAX_INLINE_DATA = 64;
static const uint8_t MAX_HOP_LIMIT = 16;
static const uint8_t TIMEOUT = 14;
static const uint8_t RETRY_CNT = 7;
extern const uint16_t MIN_QP_SIZE = 16;
static const uint16_t MAX_QP_SIZE = 4096;
extern const uint16_t MIN_BLOCK_SIZE = 1024;

static butil::Mutex* g_rdma_resource_mutex = NULL;
static RdmaResource* g_rdma_resource_list = NULL;

RdmaResource::~RdmaResource() { __builtin_trap() /* STUB: not implemented */; }

RdmaEndpoint::RdmaEndpoint(Socket* s)
    : _socket(s)
    , _state(UNINIT)
    , _handshake_version(0)
    , _resource(NULL)
    , _send_cq_events(0)
    , _recv_cq_events(0)
    , _cq_sid(INVALID_SOCKET_ID)
    , _sq_size(FLAGS_rdma_sq_size)
    , _rq_size(FLAGS_rdma_rq_size)
    , _remote_recv_block_size(0)
    , _accumulated_ack(0)
    , _unsolicited(0)
    , _unsolicited_bytes(0)
    , _sq_current(0)
    , _sq_unsignaled(0)
    , _sq_sent(0)
    , _rq_received(0)
    , _local_window_capacity(0)
    , _remote_window_capacity(0)
    , _sq_imm_window_size(0)
    , _remote_rq_window_size(0)
    , _sq_window_size(0)
    , _new_rq_wrs(0)
{ __builtin_trap() /* STUB: not implemented */; }

RdmaEndpoint::~RdmaEndpoint() { __builtin_trap() /* STUB: not implemented */; }

void RdmaEndpoint::Reset() { __builtin_trap() /* STUB: not implemented */; }

void RdmaConnect::StartConnect(const Socket* socket,
                               void (*done)(int err, void* data),
                               void* data) { __builtin_trap() /* STUB: not implemented */; }

void RdmaConnect::StopConnect(Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

void RdmaConnect::Run() { __builtin_trap() /* STUB: not implemented */; }

void RdmaEndpoint::OnNewDataFromTcp(Socket* m) { __builtin_trap() /* STUB: not implemented */; }

static const int WAIT_TIMEOUT_MS = 50;

// Drive an EAGAIN-aware read loop to completion (exactly `len` bytes).
// `read_once(offset, remaining)` performs ONE underlying read attempt:
//   returns > 0  : number of bytes consumed (added to running total);
//   returns = 0  : end-of-stream (the loop fails with EEOF);
//   returns < 0  : errno set; EAGAIN is handled here via butex_wait,
//                   any other errno bubbles up.
// `offset` is bytes already received in THIS call (initially 0); the
// callable uses it to choose the next write target (e.g. `(char*)buf
// + offset`). Callables that don't need offset (e.g. IOPortal append)
// can ignore it.
//
// Centralizes the EAGAIN/butex/EOF loop so the two ReadFromFd
// overloads below stay one-liners; any future read source (memory-
// mapped, scatter-vector, etc.) can plug in by passing its own
// `read_once`.
template <class ReadOnce>
static int ReadFromFdLoop(butil::atomic<int>* read_butex,
                          size_t len, ReadOnce&& read_once) { __builtin_trap() /* STUB: not implemented */; }

int RdmaEndpoint::ReadFromFd(void* data, size_t len) { __builtin_trap() /* STUB: not implemented */; }

int RdmaEndpoint::ReadFromFd(butil::IOPortal* data, size_t len) { __builtin_trap() /* STUB: not implemented */; }

// Drive an EAGAIN-aware write loop to completion (exactly `len` bytes).
//
// `write_once(offset, remaining)` performs ONE underlying write attempt:
//   - returns >= 0 : number of bytes consumed (added to running total);
//   - returns < 0  : errno set; EAGAIN triggers `wait_writable(duetime)`,
//                   any other errno bubbles up.
// `offset` is bytes already written in THIS call (initially 0); the
// callable uses it to choose the next read source (e.g. `(char*)buf
// + offset`). Callables that drain a self-tracking sink (e.g.
// IOBuf::cut_into_file_descriptor) can ignore both args.
//
// `wait_writable(duetime)` is invoked on EAGAIN to park until the fd
// becomes writable again. It returns 0 on wake-up (or ETIMEDOUT),
// non-zero on hard failure.
template <class WriteOnce, class WaitWritable>
static int WriteToFdLoop(size_t len, WriteOnce&& write_once, WaitWritable&& wait_writable) { __builtin_trap() /* STUB: not implemented */; }

int RdmaEndpoint::WriteToFd(void* data, size_t len) { __builtin_trap() /* STUB: not implemented */; }

int RdmaEndpoint::WriteToFd(butil::IOBuf* data) { __builtin_trap() /* STUB: not implemented */; }

void RdmaEndpoint::ApplyRemoteHello(const ParsedHello& remote) { __builtin_trap() /* STUB: not implemented */; }

// Client-side handshake entry: the state machine.
//
//   C_ALLOC_QPCQ
//     |
//     v
//   C_HELLO_SEND  (hs->SendLocalHello)
//     |
//     v
//   C_HELLO_WAIT  (hs->ReceiveAndParseRemoteHello)
//     |
//     v
//   [negotiation: ApplyRemoteHello + C_BRINGUP_QP]
//     |
//     v
//   C_ACK_SEND
//     |
//     v
//   ESTABLISHED / FALLBACK_TCP
void* RdmaEndpoint::ProcessHandshakeAtClient(void* arg) { __builtin_trap() /* STUB: not implemented */; }

// Server-side handshake entry: the state machine.
//
//   S_HELLO_WAIT  (read magic + dispatch + hs->ReceiveAndParseRemoteHello)
//     |
//     v
//   [negotiation: ApplyRemoteHello + S_ALLOC_QPCQ + S_BRINGUP_QP]
//     |
//     v
//   S_HELLO_SEND  (hs->SendLocalHello)
//     |
//     v
//   S_ACK_WAIT
//     |
//     v
//   ESTABLISHED / FALLBACK_TCP
ParseResult RdmaEndpoint::ExecuteServerHandshake(butil::IOBuf* source, Socket* s) { __builtin_trap() /* STUB: not implemented */; }

bool RdmaEndpoint::IsWritable() const { __builtin_trap() /* STUB: not implemented */; }

// RdmaIOBuf inherits from IOBuf to provide a new function.
// The reason is that we need to use some protected member function of IOBuf.
class RdmaIOBuf : public butil::IOBuf {
friend class RdmaEndpoint;
private:
    // Cut the current IOBuf to ibv_sge list and `to' for at most first max_sge
    // blocks or first max_len bytes.
    // Return: the bytes included in the sglist, or -1 if failed
    ssize_t cut_into_sglist_and_iobuf(ibv_sge* sglist, size_t* sge_index,
                                      butil::IOBuf* to, size_t max_sge,
                                      size_t max_len) { __builtin_trap() /* STUB: not implemented */; }
};

// Note this function is coupled with the implementation of IOBuf
ssize_t RdmaEndpoint::CutFromIOBufList(butil::IOBuf** from, size_t ndata) { __builtin_trap() /* STUB: not implemented */; }

int RdmaEndpoint::SendAck(int num) { __builtin_trap() /* STUB: not implemented */; }

int RdmaEndpoint::SendImm(uint32_t imm) { __builtin_trap() /* STUB: not implemented */; }

ssize_t RdmaEndpoint::HandleCompletion(ibv_wc& wc) { __builtin_trap() /* STUB: not implemented */; }

int RdmaEndpoint::DoPostRecv(void* block, size_t block_size) { __builtin_trap() /* STUB: not implemented */; }

int RdmaEndpoint::PostRecv(uint32_t num, bool zerocopy) { __builtin_trap() /* STUB: not implemented */; }

static ibv_qp* AllocateQp(ibv_cq* send_cq, ibv_cq* recv_cq, uint32_t sq_size, uint32_t rq_size) { __builtin_trap() /* STUB: not implemented */; }

static RdmaResource* AllocateQpCq(uint16_t sq_size, uint16_t rq_size) { __builtin_trap() /* STUB: not implemented */; }

int RdmaEndpoint::AllocateResources() { __builtin_trap() /* STUB: not implemented */; }

int RdmaEndpoint::BringUpQp(const ParsedHello& remote, bool is_server) { __builtin_trap() /* STUB: not implemented */; }

static void DeallocateCq(ibv_cq* cq) { __builtin_trap() /* STUB: not implemented */; }

static int DrainCq(ibv_cq* cq) { __builtin_trap() /* STUB: not implemented */; }

void RdmaEndpoint::DeallocateResources() { __builtin_trap() /* STUB: not implemented */; }

static const int MAX_CQ_EVENTS = 128;

int RdmaEndpoint::GetAndAckEvents(SocketUniquePtr& s) { __builtin_trap() /* STUB: not implemented */; }

int RdmaEndpoint::ReqNotifyCq(bool send_cq) { __builtin_trap() /* STUB: not implemented */; }

void RdmaEndpoint::PollCq(Socket* m) { __builtin_trap() /* STUB: not implemented */; }

std::string RdmaEndpoint::GetStateStr() const { __builtin_trap() /* STUB: not implemented */; }

void RdmaEndpoint::DebugInfo(std::ostream& os, butil::StringPiece connector) const { __builtin_trap() /* STUB: not implemented */; }

int RdmaEndpoint::GlobalInitialize() { __builtin_trap() /* STUB: not implemented */; }

void RdmaEndpoint::GlobalRelease() { __builtin_trap() /* STUB: not implemented */; }

std::vector<RdmaEndpoint::PollerGroup> RdmaEndpoint::_poller_groups;

int RdmaEndpoint::PollingModeInitialize(bthread_tag_t tag,
                                        std::function<void()> callback,
                                        std::function<void()> init_fn,
                                        std::function<void()> release_fn) { __builtin_trap() /* STUB: not implemented */; }

void RdmaEndpoint::PollingModeRelease(bthread_tag_t tag) { __builtin_trap() /* STUB: not implemented */; }

void RdmaEndpoint::PollerAddCqSid() { __builtin_trap() /* STUB: not implemented */; }

void RdmaEndpoint::PollerRemoveCqSid() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace rdma
}  // namespace brpc

#endif  // if BRPC_WITH_RDMA
