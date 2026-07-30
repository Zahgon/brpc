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


#include <signal.h>
#include <openssl/md5.h>
#include <google/protobuf/descriptor.h>
#include <gflags/gflags.h>
#include "bthread/bthread.h"
#include "butil/build_config.h"    // OS_MACOSX
#include "butil/string_printf.h"
#include "butil/logging.h"
#include "butil/time.h"
#include "bthread/bthread.h"
#include "bthread/unstable.h"
#include "bvar/bvar.h"
#include "brpc/socket.h"
#include "brpc/socket_map.h"
#include "brpc/channel.h"
#include "brpc/load_balancer.h"
#include "brpc/closure_guard.h"
#include "brpc/details/controller_private_accessor.h"
#include "brpc/controller.h"
#include "brpc/span.h"
#include "brpc/server.h"   // Server::_session_local_data_pool
#include "brpc/simple_data_pool.h"
#include "brpc/retry_policy.h"
#include "brpc/stream_impl.h"
#include "brpc/policy/streaming_rpc_protocol.h" // FIXME
#include "brpc/rpc_dump.h"
#include "brpc/details/usercode_backup_pool.h"  // RunUserCode
#include "brpc/mongo_service_adaptor.h"

// Force linking the .o in UT (which analysis deps by inclusions)
#include "brpc/parallel_channel.h"
#include "brpc/selective_channel.h"
#include "bthread/task_group.h"

namespace bthread {
EXTERN_BAIDU_VOLATILE_THREAD_LOCAL(TaskGroup*, tls_task_group);
}

// This is the only place that both client/server must link, so we put
// registrations of errno here.
BAIDU_REGISTER_ERRNO(brpc::ENOSERVICE, "No such service");
BAIDU_REGISTER_ERRNO(brpc::ENOMETHOD, "No such method");
BAIDU_REGISTER_ERRNO(brpc::EREQUEST, "Bad request");
BAIDU_REGISTER_ERRNO(brpc::ERPCAUTH, "Authentication failed");
BAIDU_REGISTER_ERRNO(brpc::ETOOMANYFAILS, "Too many sub channels failed");
BAIDU_REGISTER_ERRNO(brpc::EPCHANFINISH, "ParallelChannel finished");
BAIDU_REGISTER_ERRNO(brpc::EBACKUPREQUEST, "Sending backup request");
BAIDU_REGISTER_ERRNO(brpc::ERPCTIMEDOUT, "RPC call is timed out");
BAIDU_REGISTER_ERRNO(brpc::EFAILEDSOCKET, "Broken socket");
BAIDU_REGISTER_ERRNO(brpc::EHTTP, "Bad http call");
BAIDU_REGISTER_ERRNO(brpc::EOVERCROWDED, "The server is overcrowded");
BAIDU_REGISTER_ERRNO(brpc::ERTMPPUBLISHABLE, "RtmpRetryingClientStream is publishable");
BAIDU_REGISTER_ERRNO(brpc::ERTMPCREATESTREAM, "createStream was rejected by the RTMP server");
BAIDU_REGISTER_ERRNO(brpc::EEOF, "Got EOF");
BAIDU_REGISTER_ERRNO(brpc::EUNUSED, "The socket was not needed");
BAIDU_REGISTER_ERRNO(brpc::ESSL, "SSL related operation failed");
BAIDU_REGISTER_ERRNO(brpc::EH2RUNOUTSTREAMS, "The H2 socket was run out of streams");

BAIDU_REGISTER_ERRNO(brpc::EINTERNAL, "General internal error");
BAIDU_REGISTER_ERRNO(brpc::ERESPONSE, "Bad response");
BAIDU_REGISTER_ERRNO(brpc::ELOGOFF, "Server is stopping");
BAIDU_REGISTER_ERRNO(brpc::ELIMIT, "Reached server's max_concurrency");
BAIDU_REGISTER_ERRNO(brpc::ECLOSE, "Close socket initiatively");
BAIDU_REGISTER_ERRNO(brpc::EITP, "Bad Itp response");
BAIDU_REGISTER_ERRNO(brpc::ESHUTDOWNWRITE, "Shutdown write of socket");

#if BRPC_WITH_RDMA
BAIDU_REGISTER_ERRNO(brpc::ERDMA, "RDMA verbs error");
BAIDU_REGISTER_ERRNO(brpc::ERDMAMEM, "Memory not registered for RDMA");
#endif

DECLARE_bool(log_as_json);

namespace brpc {

DEFINE_bool(graceful_quit_on_sigterm, false,
            "Register SIGTERM handle func to quit graceful");
DEFINE_bool(graceful_quit_on_sighup, false,
            "Register SIGHUP handle func to quit graceful");            

const IdlNames idl_single_req_single_res = { "req", "res" };
const IdlNames idl_single_req_multi_res = { "req", "" };
const IdlNames idl_multi_req_single_res = { "", "res" };
const IdlNames idl_multi_req_multi_res = { "", "" };

extern const int64_t IDL_VOID_RESULT = 12345678987654321LL;

// For definitely false branch in src/brpc/profiler_link.h
int PROFILER_LINKER_DUMMY = 0;

static void PrintRevision(std::ostream& os, void*) { __builtin_trap() /* STUB: not implemented */; }
static bvar::PassiveStatus<std::string> s_rpc_revision(
    "rpc_revision", PrintRevision, NULL);

static const int RETRY_AVOIDANCE = 8;

// Defined in parallel_channel.cpp
void DestroyParallelChannelDone(google::protobuf::Closure* c);
const Controller* GetSubControllerOfParallelChannel(
    const google::protobuf::Closure* done, int index);
const Controller* GetSubControllerOfSelectiveChannel(
    const RPCSender* sender, int index);

DECLARE_bool(usercode_in_pthread);
DECLARE_bool(usercode_in_coroutine);
static const int MAX_RETRY_COUNT = 1000;
static bvar::Adder<int64_t>* g_ncontroller = NULL;

static pthread_once_t s_create_vars_once = PTHREAD_ONCE_INIT;

static void CreateVars() { __builtin_trap() /* STUB: not implemented */; }

Controller::Controller() { __builtin_trap() /* STUB: not implemented */; }

Controller::Controller(const Inheritable& parent_ctx) { __builtin_trap() /* STUB: not implemented */; }

struct SessionKVFlusher {
    Controller* cntl;
};
static std::ostream& operator<<(std::ostream& os, const SessionKVFlusher& f) { __builtin_trap() /* STUB: not implemented */; }

Controller::~Controller() { __builtin_trap() /* STUB: not implemented */; }

class IgnoreAllRead : public ProgressiveReader {
public:
    // @ProgressiveReader
    butil::Status OnReadOnePart(const void* /*data*/, size_t /*length*/) { __builtin_trap() /* STUB: not implemented */; }
    void OnEndOfMessage(const butil::Status&) { __builtin_trap() /* STUB: not implemented */; }
};

static IgnoreAllRead* s_ignore_all_read = NULL;
static pthread_once_t s_ignore_all_read_once = PTHREAD_ONCE_INIT;
static void CreateIgnoreAllRead() { __builtin_trap() /* STUB: not implemented */; }

// If resource needs to be destroyed or memory needs to be deleted (both
// directly and indirectly referenced), do them in this method. Notice that
// you don't have to set the fields to initial state after deletion since
// they'll be set uniformly after this method is called.
void Controller::ResetNonPods() { __builtin_trap() /* STUB: not implemented */; }

void Controller::ResetPods() { __builtin_trap() /* STUB: not implemented */; }

Controller::Call::Call(Controller::Call* rhs)
    : nretry(rhs->nretry)
    , need_feedback(rhs->need_feedback)
    , enable_circuit_breaker(rhs->enable_circuit_breaker)
    , peer_id(rhs->peer_id)
    , begin_time_us(rhs->begin_time_us)
    , sending_sock(rhs->sending_sock.release())
    // A backup/retry call never inherits the source call's bind-sock affinity.
    , bind_sock_action(BIND_SOCK_NONE)
    , stream_user_data(rhs->stream_user_data) { __builtin_trap() /* STUB: not implemented */; }

Controller::Call::~Call() { __builtin_trap() /* STUB: not implemented */; }

void Controller::Call::Reset() { __builtin_trap() /* STUB: not implemented */; }

void Controller::set_timeout_ms(int64_t timeout_ms) { __builtin_trap() /* STUB: not implemented */; }

void Controller::set_backup_request_ms(int64_t timeout_ms) { __builtin_trap() /* STUB: not implemented */; }

int64_t Controller::backup_request_ms() const { __builtin_trap() /* STUB: not implemented */; }

void Controller::set_max_retry(int max_retry) { __builtin_trap() /* STUB: not implemented */; }

void Controller::set_log_id(uint64_t log_id) { __builtin_trap() /* STUB: not implemented */; }


bool Controller::Failed() const { __builtin_trap() /* STUB: not implemented */; }

std::string Controller::ErrorText() const { __builtin_trap() /* STUB: not implemented */; }

void StartCancel(CallId id) { __builtin_trap() /* STUB: not implemented */; }

void Controller::StartCancel() { __builtin_trap() /* STUB: not implemented */; }

static const char HEX_ALPHA[] = "0123456789ABCDEF";
void Controller::AppendServerIdentiy() { __builtin_trap() /* STUB: not implemented */; }

inline void UpdateResponseHeader(Controller* cntl) { __builtin_trap() /* STUB: not implemented */; }

void Controller::SetFailed(const std::string& reason) { __builtin_trap() /* STUB: not implemented */; }

void Controller::SetFailed(int error_code, const char* reason_fmt, ...) { __builtin_trap() /* STUB: not implemented */; }

void Controller::CloseConnection(const char* reason_fmt, ...) { __builtin_trap() /* STUB: not implemented */; }

bool Controller::IsCanceled() const { __builtin_trap() /* STUB: not implemented */; }

class RunOnCancelThread {
public:
    RunOnCancelThread(google::protobuf::Closure* cb, bthread_id_t id)
        : _cb(cb), _id(id) { __builtin_trap() /* STUB: not implemented */; }

    static void* RunThis(void* arg) { __builtin_trap() /* STUB: not implemented */; }

    void Run() { __builtin_trap() /* STUB: not implemented */; }

private:
    google::protobuf::Closure* _cb;
    bthread_id_t _id;
};

int Controller::RunOnCancel(bthread_id_t id, void* data, int error_code) { __builtin_trap() /* STUB: not implemented */; }

void Controller::NotifyOnCancel(google::protobuf::Closure* callback) { __builtin_trap() /* STUB: not implemented */; }

void Join(CallId id) { __builtin_trap() /* STUB: not implemented */; }

void JoinResponse(CallId id) { __builtin_trap() /* STUB: not implemented */; }

static void HandleTimeout(void* arg) { __builtin_trap() /* STUB: not implemented */; }

void Controller::OnVersionedRPCReturned(const CompletionInfo& info,
                                        bool new_bthread, int saved_error) { __builtin_trap() /* STUB: not implemented */; }

void* Controller::RunEndRPC(void* arg) { __builtin_trap() /* STUB: not implemented */; }

inline bool does_error_affect_main_socket(int error_code) { __builtin_trap() /* STUB: not implemented */; }

//Note: A RPC call is probably consisted by several individual Calls such as
//      retries and backup requests. This method simply cares about the error of
//      this very Call (specified by |error_code|) rather than the error of the
//      entire RPC (specified by c->FailedInline()).
void Controller::Call::OnComplete(
        Controller* c, int error_code/*note*/, bool responded, bool end_of_rpc) { __builtin_trap() /* STUB: not implemented */; }

void Controller::EndRPC(const CompletionInfo& info) { __builtin_trap() /* STUB: not implemented */; }

void Controller::OnRPCEnd(int64_t end_time_us) { __builtin_trap() /* STUB: not implemented */; }

void Controller::RunDoneInBackupThread(void* arg) { __builtin_trap() /* STUB: not implemented */; }

void Controller::DoneInBackupThread() { __builtin_trap() /* STUB: not implemented */; }

void Controller::SubmitSpan() { __builtin_trap() /* STUB: not implemented */; }

void Controller::HandleSendFailed() { __builtin_trap() /* STUB: not implemented */; }

void Controller::IssueRPC(int64_t start_realtime_us) { __builtin_trap() /* STUB: not implemented */; }

void Controller::set_auth_context(const AuthContext* ctx) { __builtin_trap() /* STUB: not implemented */; }

int Controller::HandleSocketFailed(bthread_id_t id, void* data, int error_code,
                                   const std::string& error_text) { __builtin_trap() /* STUB: not implemented */; }

CallId Controller::call_id() { __builtin_trap() /* STUB: not implemented */; }

void Controller::SaveClientSettings(ClientSettings* s) const { __builtin_trap() /* STUB: not implemented */; }

void Controller::ApplyClientSettings(const ClientSettings& s) { __builtin_trap() /* STUB: not implemented */; }

int Controller::sub_count() const { __builtin_trap() /* STUB: not implemented */; }

const Controller* Controller::sub(int index) const { __builtin_trap() /* STUB: not implemented */; }

uint64_t Controller::trace_id() const { __builtin_trap() /* STUB: not implemented */; }

uint64_t Controller::span_id() const { __builtin_trap() /* STUB: not implemented */; }

void* Controller::session_local_data() { __builtin_trap() /* STUB: not implemented */; }

void Controller::HandleStreamConnection(Socket *host_socket) { __builtin_trap() /* STUB: not implemented */; }

// TODO: Need more security advices from professionals.
// TODO: Is percent encoding better?
void WebEscape(const std::string& source, std::string* output) { __builtin_trap() /* STUB: not implemented */; }

std::string WebEscape(const std::string& source) { __builtin_trap() /* STUB: not implemented */; }

void Controller::reset_sampled_request(SampledRequest* req) { __builtin_trap() /* STUB: not implemented */; }

SampledRequest* Controller::release_sampled_request() { __builtin_trap() /* STUB: not implemented */; }

void Controller::set_stream_creator(StreamCreator* sc) { __builtin_trap() /* STUB: not implemented */; }

butil::intrusive_ptr<ProgressiveAttachment>
Controller::CreateProgressiveAttachment(StopStyle stop_style) { __builtin_trap() /* STUB: not implemented */; }

void Controller::ReadProgressiveAttachmentBy(ProgressiveReader* r) { __builtin_trap() /* STUB: not implemented */; }

void Controller::set_mongo_session_data(MongoContext* data) { __builtin_trap() /* STUB: not implemented */; }

bool Controller::is_ssl() const { __builtin_trap() /* STUB: not implemented */; }

x509_st* Controller::get_peer_certificate() const { __builtin_trap() /* STUB: not implemented */; }

int Controller::GetSockOption(int level, int optname, void* optval, socklen_t* optlen) { __builtin_trap() /* STUB: not implemented */; }

void Controller::CallAfterRpcResp(const google::protobuf::Message* req, const google::protobuf::Message* res) { __builtin_trap() /* STUB: not implemented */; }

#if defined(OS_MACOSX)
typedef sig_t SignalHandler;
#else
typedef sighandler_t SignalHandler;
#endif

static volatile bool s_signal_quit = false;
static SignalHandler s_prev_sigint_handler = NULL;
static SignalHandler s_prev_sigterm_handler = NULL;
static SignalHandler s_prev_sighup_handler = NULL;

static void quit_handler(int signo) { __builtin_trap() /* STUB: not implemented */; }

static pthread_once_t register_quit_signal_once = PTHREAD_ONCE_INIT;

static void RegisterQuitSignalOrDie() { __builtin_trap() /* STUB: not implemented */; }

bool IsAskedToQuit() { __builtin_trap() /* STUB: not implemented */; }

void AskToQuit() { __builtin_trap() /* STUB: not implemented */; }

class DoNothingClosure : public google::protobuf::Closure {
    void Run() { __builtin_trap() /* STUB: not implemented */; }
};
google::protobuf::Closure* DoNothing() { __builtin_trap() /* STUB: not implemented */; }

KVMap& Controller::SessionKV() { __builtin_trap() /* STUB: not implemented */; }

#define BRPC_SESSION_END_MSG "Session ends."
#define BRPC_REQ_ID "@rid"
#define BRPC_KV_SEP "="

void Controller::FlushSessionKV(std::ostream& os) { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const Controller::LogPrefixDummy& p) { __builtin_trap() /* STUB: not implemented */; }

void Controller::DoPrintLogPrefix(std::ostream& os) const { __builtin_trap() /* STUB: not implemented */; }


ControllerPrivateAccessor& ControllerPrivateAccessor::set_span(
    const std::shared_ptr<Span>& span) { __builtin_trap() /* STUB: not implemented */; }

ControllerPrivateAccessor& ControllerPrivateAccessor::set_span(Span* span) { __builtin_trap() /* STUB: not implemented */; }

std::shared_ptr<Span> ControllerPrivateAccessor::span() const { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
