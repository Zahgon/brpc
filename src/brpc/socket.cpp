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


#include "butil/compat.h"                        // OS_MACOSX
#include "butil/ssl_compat.h"                    // BIO_fd_non_fatal_error
#include <openssl/ssl.h>
#include <openssl/err.h>
#ifdef USE_MESALINK
#include <mesalink/openssl/ssl.h>
#include <mesalink/openssl/err.h>
#include <mesalink/openssl/x509.h>
#endif
#include <netinet/tcp.h>                         // getsockopt
#include <gflags/gflags.h>
#include "bthread/unstable.h"                    // bthread_timer_del
#include "butil/fd_utility.h"                     // make_non_blocking
#include "butil/fd_guard.h"                       // fd_guard
#include "butil/time.h"                           // cpuwide_time_us
#include "butil/object_pool.h"                    // get_object
#include "butil/logging.h"                        // CHECK
#include "butil/macros.h"
#include "butil/class_name.h"                     // butil::class_name
#include "butil/memory/scope_guard.h"
#include "brpc/log.h"
#include "brpc/reloadable_flags.h"          // BRPC_VALIDATE_GFLAG
#include "brpc/errno.pb.h"
#include "brpc/event_dispatcher.h"          // RemoveConsumer
#include "brpc/socket.h"
#include "brpc/describable.h"               // Describable
#include "brpc/circuit_breaker.h"           // CircuitBreaker
#include "brpc/input_messenger.h"
#include "brpc/details/sparse_minute_counter.h"
#include "brpc/stream_impl.h"
#include "brpc/shared_object.h"
#include "brpc/policy/rtmp_protocol.h"  // FIXME
#include "brpc/periodic_task.h"
#include "brpc/details/health_check.h"
#include "brpc/transport_factory.h"
#if defined(OS_MACOSX)
#include <sys/event.h>
#endif

namespace bthread {
size_t BAIDU_WEAK get_sizes(const bthread_id_list_t* list, size_t* cnt, size_t n);
}


namespace brpc {

// NOTE: This flag was true by default before r31206. Connected to somewhere
// is not an important event now, we can check the connection in /connections
// if we're in doubt.
DEFINE_bool(log_connected, false, "Print log when a connection is established");
BRPC_VALIDATE_GFLAG(log_connected, PassValidate);

DEFINE_bool(log_idle_connection_close, false,
            "Print log when an idle connection is closed");
BRPC_VALIDATE_GFLAG(log_idle_connection_close, PassValidate);

DEFINE_int32(socket_recv_buffer_size, -1, 
            "Set the recv buffer size of socket if this value is positive");

// Default value of SNDBUF is 2500000 on most machines.
DEFINE_int32(socket_send_buffer_size, -1, 
            "Set send buffer size of sockets if this value is positive");

DEFINE_int32(ssl_bio_buffer_size, 16*1024, "Set buffer size for SSL read/write");

DEFINE_int32(ssl_handshake_timeout_ms, 5000,
             "Max duration of one SSL handshake on a socket. Zero or negative "
             "disables the limit and falls back to waiting forever, which can "
             "leak ESTABLISHED sockets if the peer never finishes the TLS "
             "handshake (e.g. server not actually listening with SSL).");
BRPC_VALIDATE_GFLAG(ssl_handshake_timeout_ms, PassValidate);

DEFINE_int64(socket_max_unwritten_bytes, 64 * 1024 * 1024,
             "Max unwritten bytes in each socket, if the limit is reached,"
             " Socket.Write fails with EOVERCROWDED");

DEFINE_int64(socket_max_streams_unconsumed_bytes, 0,
             "Max stream receivers' unconsumed bytes in one socket,"
             " it used in stream for receiver buffer control.");

DEFINE_int32(max_connection_pool_size, 100,
             "Max number of pooled connections to a single endpoint");
BRPC_VALIDATE_GFLAG(max_connection_pool_size, PassValidate);

DEFINE_int32(connect_timeout_as_unreachable, 3,
             "If the socket failed to connect due to ETIMEDOUT for so many "
             "times *continuously*, the error is changed to ENETUNREACH which "
             "fails the main socket as well when this socket is pooled.");

DECLARE_bool(usercode_in_coroutine);

static bool validate_connect_timeout_as_unreachable(const char*, int32_t v) { __builtin_trap() /* STUB: not implemented */; }
BRPC_VALIDATE_GFLAG(connect_timeout_as_unreachable,
                         validate_connect_timeout_as_unreachable);

const int WAIT_EPOLLOUT_TIMEOUT_MS = 50;

class BAIDU_CACHELINE_ALIGNMENT SocketPool { __builtin_trap() /* STUB: not implemented */; };

// NOTE: sizeof of this class is 1200 bytes. If we have 10K sockets, total
// memory is 12MB, not lightweight, but acceptable.
struct ExtendedSocketStat : public SocketStat {
    // For computing stat.
    size_t last_in_size;
    size_t last_in_num_messages;
    size_t last_out_size;
    size_t last_out_num_messages;

    struct Sampled {
        uint32_t in_size_s;
        uint32_t in_num_messages_s;
        uint32_t out_size_s;
        uint32_t out_num_messages_s;
    };
    SparseMinuteCounter<Sampled> _minute_counter;

    ExtendedSocketStat()
        : last_in_size(0)
        , last_in_num_messages(0)
        , last_out_size(0)
        , last_out_num_messages(0) { __builtin_trap() /* STUB: not implemented */; }
};

// Shared by main socket and derivative sockets.
class Socket::SharedPart : public SharedObject {
public:
    // A pool of sockets on which only a request can be sent, corresponding
    // to CONNECTION_TYPE_POOLED. When RPC begins, it picks one socket from
    // this pool and send the request, when the RPC ends, it returns the
    // socket back to this pool.
    // Before rev <= r32136, the pool is managed globally in socket_map.cpp
    // which has the disadvantage that accesses to different pools contend
    // with each other.
    butil::atomic<SocketPool*> socket_pool;
    
    // The socket newing this object.
    SocketId creator_socket_id;

    // Counting number of continuous ETIMEDOUT
    butil::atomic<int> num_continuous_connect_timeouts;

    // _in_size, _in_num_messages, _out_size, _out_num_messages of pooled
    // sockets are counted into the corresponding fields in their _main_socket.
    butil::atomic<size_t> in_size;
    butil::atomic<size_t> in_num_messages;
    butil::atomic<size_t> out_size;
    butil::atomic<size_t> out_num_messages;

    // For computing stats.
    ExtendedSocketStat* extended_stat;

    CircuitBreaker circuit_breaker;

    butil::atomic<uint64_t> recent_error_count;

    explicit SharedPart(SocketId creator_socket_id);
    ~SharedPart();

    // Call this method every second (roughly)
    void UpdateStatsEverySecond(int64_t now_ms);
};

Socket::SharedPart::SharedPart(SocketId creator_socket_id2)
    : socket_pool(NULL)
    , creator_socket_id(creator_socket_id2)
    , num_continuous_connect_timeouts(0)
    , in_size(0)
    , in_num_messages(0)
    , out_size(0)
    , out_num_messages(0)
    , extended_stat(NULL)
    , recent_error_count(0) { __builtin_trap() /* STUB: not implemented */; }

Socket::SharedPart::~SharedPart() { __builtin_trap() /* STUB: not implemented */; }

void Socket::SharedPart::UpdateStatsEverySecond(int64_t now_ms) { __builtin_trap() /* STUB: not implemented */; }

SocketVarsCollector* g_vars = NULL;

static pthread_once_t s_create_vars_once = PTHREAD_ONCE_INIT;
static void CreateVars() { __builtin_trap() /* STUB: not implemented */; }

void Socket::CreateVarsOnce() { __builtin_trap() /* STUB: not implemented */; }

// Used by ConnectionService
int64_t GetChannelConnectionCount() { __builtin_trap() /* STUB: not implemented */; }

bool Socket::CreatedByConnect() const { __builtin_trap() /* STUB: not implemented */; }

SocketMessage* const DUMMY_USER_MESSAGE = (SocketMessage*)0x1;
const uint32_t MAX_PIPELINED_COUNT = 16384;

struct BAIDU_CACHELINE_ALIGNMENT Socket::WriteRequest { __builtin_trap() /* STUB: not implemented */; };

void Socket::WriteRequest::Setup(Socket* s) { __builtin_trap() /* STUB: not implemented */; }

Socket::WriteRequest* const Socket::WriteRequest::UNCONNECTED =
    (Socket::WriteRequest*)(intptr_t)-1;

class Socket::EpollOutRequest : public SocketUser {
public:
    EpollOutRequest() : fd(-1), timer_id(0)
                      , on_epollout_event(NULL), data(NULL) { __builtin_trap() /* STUB: not implemented */; }

    ~EpollOutRequest() override { __builtin_trap() /* STUB: not implemented */; }
    
    void BeforeRecycle(Socket*) override { __builtin_trap() /* STUB: not implemented */; }

    int fd;
    bthread_timer_t timer_id;
    int (*on_epollout_event)(int fd, int err, void* data);
    void* data;
};

static const uint64_t AUTH_FLAG = (1ul << 32);

Socket::Socket(Forbidden f)
    // must be even because Address() relies on evenness of version
    : VersionedRefWithId<Socket>(f)
    , _shared_part(NULL)
    , _nevent(0)
    , _keytable_pool(NULL)
    , _fd(-1)
    , _tos(0)
    , _reset_fd_real_us(-1)
    , _fd_version(0)
    , _on_edge_triggered_events(NULL)
    , _need_on_edge_trigger(false)
    , _user(NULL)
    , _conn(NULL)
    , _preferred_index(-1)
    , _hc_count(0)
    , _last_msg_size(0)
    , _avg_msg_size(0)
    , _last_readtime_us(0)
    , _parsing_context(NULL)
    , _correlation_id(0)
    , _health_check_interval_s(-1)
    , _is_hc_related_ref_held(false)
    , _ninprocess(1)
    , _auth_flag_error(0)
    , _auth_id(INVALID_BTHREAD_ID)
    , _auth_context(NULL)
    , _ssl_state(SSL_UNKNOWN)
    , _ssl_session(NULL)
    , _socket_mode(SOCKET_MODE_TCP)
    , _connection_type_for_progressive_read(CONNECTION_TYPE_UNKNOWN)
    , _controller_released_socket(false)
    , _overcrowded(false)
    , _fail_me_at_server_stop(false)
    , _logoff_flag(false)
    , _error_code(0)
    , _pipeline_q(NULL)
    , _last_writetime_us(0)
    , _unwritten_bytes(0)
    , _epollout_butex(NULL)
    , _write_head(NULL)
    , _is_write_shutdown(false)
    , _stream_set(NULL)
    , _total_streams_unconsumed_size(0)
    , _ninflight_app_health_check(0)
    , _tcp_user_timeout_ms(-1)
    , _http_request_method(HTTP_METHOD_GET) { __builtin_trap() /* STUB: not implemented */; }

Socket::~Socket() { __builtin_trap() /* STUB: not implemented */; }

void Socket::ReturnSuccessfulWriteRequest(Socket::WriteRequest* p) { __builtin_trap() /* STUB: not implemented */; }

void Socket::ReturnFailedWriteRequest(Socket::WriteRequest* p, int error_code,
                                      const std::string& error_text) { __builtin_trap() /* STUB: not implemented */; }

Socket::WriteRequest* Socket::ReleaseWriteRequestsExceptLast(
    Socket::WriteRequest* req, int error_code, const std::string& error_text) { __builtin_trap() /* STUB: not implemented */; }

void Socket::ReleaseAllFailedWriteRequests(Socket::WriteRequest* req) { __builtin_trap() /* STUB: not implemented */; }

int Socket::ResetFileDescriptor(int fd) { __builtin_trap() /* STUB: not implemented */; }

void Socket::SetSocketOptions(int fd) { __builtin_trap() /* STUB: not implemented */; }

void SetSocketBufferOptions(int fd) { __builtin_trap() /* STUB: not implemented */; }

// SocketId = 32-bit version + 32-bit slot.
//   version: from version part of _versioned_nref, must be an EVEN number.
//   slot: designated by ResourcePool.
int Socket::Create(const SocketOptions& options, SocketId* id) { __builtin_trap() /* STUB: not implemented */; }

int Socket::OnCreated(const SocketOptions& options) { __builtin_trap() /* STUB: not implemented */; }

void Socket::BeforeRecycled() { __builtin_trap() /* STUB: not implemented */; }

void Socket::OnFailed(int error_code, const std::string& error_text) { __builtin_trap() /* STUB: not implemented */; }

void Socket::AfterRevived() { __builtin_trap() /* STUB: not implemented */; }

std::string Socket::OnDescription() const { __builtin_trap() /* STUB: not implemented */; }

void Socket::HoldHCRelatedRef() { __builtin_trap() /* STUB: not implemented */; }

void Socket::ReleaseHCRelatedReference() { __builtin_trap() /* STUB: not implemented */; }

int Socket::WaitAndReset(int32_t expected_nref) { __builtin_trap() /* STUB: not implemented */; }

void Socket::AddRecentError() { __builtin_trap() /* STUB: not implemented */; }

int64_t Socket::recent_error_count() const { __builtin_trap() /* STUB: not implemented */; }

int Socket::isolated_times() const { __builtin_trap() /* STUB: not implemented */; }

void Socket::FeedbackCircuitBreaker(int error_code, int64_t latency_us) { __builtin_trap() /* STUB: not implemented */; }

int Socket::ReleaseReferenceIfIdle(int idle_seconds) { __builtin_trap() /* STUB: not implemented */; }


int Socket::SetFailed() { __builtin_trap() /* STUB: not implemented */; }

int Socket::SetFailed(int error_code, const char* error_fmt, ...) { __builtin_trap() /* STUB: not implemented */; }

int Socket::SetFailed(SocketId id) { __builtin_trap() /* STUB: not implemented */; }

void Socket::NotifyOnFailed(bthread_id_t id) { __builtin_trap() /* STUB: not implemented */; }

// For unit-test.
int Socket::Status(SocketId id, int32_t* nref) { __builtin_trap() /* STUB: not implemented */; }

// Check if there're new requests appended.
// If yes, point old_head to reversed new requests and return false;
// If no:
//    old_head is fully written, set _write_head to NULL and return true;
//    old_head is not written yet, keep _write_head unchanged and return false;
// `old_head' is last new_head got from this function or (in another word)
// tail of current writing list.
// `singular_node' is true iff `old_head' is the only node in its list.
bool Socket::IsWriteComplete(Socket::WriteRequest* old_head,
                             bool singular_node,
                             Socket::WriteRequest** new_tail) { __builtin_trap() /* STUB: not implemented */; }

int Socket::WaitEpollOut(int fd, bool pollin, const timespec* abstime) { __builtin_trap() /* STUB: not implemented */; }

int Socket::Connect(const timespec* abstime,
                    int (*on_connect)(int, int, void*), void* data) { __builtin_trap() /* STUB: not implemented */; }

int Socket::CheckConnected(int sockfd) { __builtin_trap() /* STUB: not implemented */; }

int Socket::DoConnect(const timespec* abstime,
                      int (*on_connect)(int, int, void*), void* data) { __builtin_trap() /* STUB: not implemented */; }

int Socket::ConnectIfNot(const timespec* abstime, WriteRequest* req) { __builtin_trap() /* STUB: not implemented */; }

void Socket::WakeAsEpollOut() { __builtin_trap() /* STUB: not implemented */; }

int Socket::OnOutputEvent(void* user_data, uint32_t,
                          const bthread_attr_t&) { __builtin_trap() /* STUB: not implemented */; }

void Socket::HandleEpollOutTimeout(void* arg) { __builtin_trap() /* STUB: not implemented */; }

int Socket::HandleEpollOutRequest(int error_code, EpollOutRequest* req) { __builtin_trap() /* STUB: not implemented */; }

void Socket::AfterAppConnected(int err, void* data) { __builtin_trap() /* STUB: not implemented */; }

static void* RunClosure(void* arg) { __builtin_trap() /* STUB: not implemented */; }

int Socket::KeepWriteIfConnected(int fd, int err, void* data) { __builtin_trap() /* STUB: not implemented */; }

void Socket::CheckConnectedAndKeepWrite(int fd, int err, void* data) { __builtin_trap() /* STUB: not implemented */; }
     
inline int SetError(bthread_id_t id_wait, int ec) { __builtin_trap() /* STUB: not implemented */; }

int Socket::ConductError(bthread_id_t id_wait) { __builtin_trap() /* STUB: not implemented */; }

X509* Socket::GetPeerCertificate() const { __builtin_trap() /* STUB: not implemented */; }

int Socket::Write(butil::IOBuf* data, const WriteOptions* options_in) { __builtin_trap() /* STUB: not implemented */; }

int Socket::Write(SocketMessagePtr<>& msg, const WriteOptions* options_in) { __builtin_trap() /* STUB: not implemented */; }

int Socket::StartWrite(WriteRequest* req, const WriteOptions& opt) { __builtin_trap() /* STUB: not implemented */; }

static const size_t DATA_LIST_MAX = 256;

void* Socket::KeepWrite(void* void_arg) { __builtin_trap() /* STUB: not implemented */; }

ssize_t Socket::DoWrite(WriteRequest* req) { __builtin_trap() /* STUB: not implemented */; }

int Socket::SSLHandshake(int fd, bool server_mode) {
    if (_ssl_ctx == NULL) {
        if (server_mode) {
            LOG(ERROR) << "Lack SSL configuration to handle SSL request";
            return -1;
        }
        return 0;
    }

    // TODO: Reuse ssl session id for client
    if (_ssl_session) {
        // Free the last session, which may be deprecated when socket failed
        SSL_free(_ssl_session);
    }
    _ssl_session = CreateSSLSession(_ssl_ctx->raw_ctx, id(), fd, server_mode);
    if (_ssl_session == NULL) {
        LOG(ERROR) << "Fail to CreateSSLSession";
        return -1;
    }
#if defined(SSL_CTRL_SET_TLSEXT_HOSTNAME) || defined(USE_MESALINK)
    if (!_ssl_ctx->sni_name.empty()) {
        SSL_set_tlsext_host_name(_ssl_session, _ssl_ctx->sni_name.c_str());
    }
#endif

    _ssl_state = SSL_CONNECTING;

    // Bound the handshake by a deadline; without it, a peer that completes
    // the TCP handshake but never returns a TLS Hello (e.g. server not
    // configured for SSL) would park this bthread on bthread_fd_wait
    // forever. That bthread holds a Socket reference via WriteRequest, so
    // the underlying fd would never be recycled and the connection would
    // remain ESTABLISHED indefinitely.
    const int handshake_timeout_ms = FLAGS_ssl_handshake_timeout_ms;
    timespec abstime_storage;
    const timespec* abstime = NULL;
    if (handshake_timeout_ms > 0) {
        abstime_storage = butil::milliseconds_from_now(handshake_timeout_ms);
        abstime = &abstime_storage;
    }

    // Loop until SSL handshake has completed. For SSL_ERROR_WANT_READ/WRITE,
    // we use bthread_fd_timedwait as polling mechanism instead of
    // EventDispatcher as it may confuse the origin event processing code.
    while (true) {
        ERR_clear_error();
        int rc = SSL_do_handshake(_ssl_session);
        if (rc == 1) {
            // In client, check if server returned ALPN selection is acceptable.
            if (!server_mode && !_ssl_ctx->alpn_protocols.empty()) {
                const unsigned char *alpn_proto;
                unsigned int alpn_proto_length;
                SSL_get0_alpn_selected(_ssl_session, &alpn_proto, &alpn_proto_length);
                if (!alpn_proto) {
                    LOG(ERROR) << "Server returned no ALPN protocol";
                    return -1;
                }

                std::string alpn_protocol(
                    reinterpret_cast<char const *>(alpn_proto),
                    alpn_proto_length
                );
                if (
                    std::find(
                        _ssl_ctx->alpn_protocols.begin(),
                        _ssl_ctx->alpn_protocols.end(),
                        alpn_protocol
                    ) == _ssl_ctx->alpn_protocols.end()
                ) {
                    LOG(ERROR) << "Server returned unacceptable ALPN protocol: "
                               << alpn_protocol;
                    return -1;
                }
            }

            _ssl_state = SSL_CONNECTED;
            // Adding a BIO layer requires calling BIO_flush manually after SSL_write,
            // which could trigger EAGAIN for large packets. However, it's very tedious
            // to handle EAGAIN from both SSL_write and BIO_flush under current implementation.
            // Also, BIO is a bit outdated for modern TCP as it already contains buffering.
            // We decide to disable BIO.
            // AddBIOBuffer(_ssl_session, fd, FLAGS_ssl_bio_buffer_size);
            return 0;
        }

        int ssl_error = SSL_get_error(_ssl_session, rc);
        switch (ssl_error) {
        case SSL_ERROR_WANT_READ:
#if defined(OS_LINUX)
            if (bthread_fd_timedwait(fd, EPOLLIN, abstime) != 0) {
#elif defined(OS_MACOSX)
            if (bthread_fd_timedwait(fd, EVFILT_READ, abstime) != 0) {
#endif
                if (errno == ETIMEDOUT) {
                    LOG(WARNING) << "SSL handshake timed out after "
                                 << handshake_timeout_ms
                                 << "ms while waiting for peer data on fd="
                                 << fd << " remote_side=" << _remote_side;
                }
                return -1;
            }
            break;

        case SSL_ERROR_WANT_WRITE:
#if defined(OS_LINUX)
            if (bthread_fd_timedwait(fd, EPOLLOUT, abstime) != 0) {
#elif defined(OS_MACOSX)
            if (bthread_fd_timedwait(fd, EVFILT_WRITE, abstime) != 0) {
#endif
                if (errno == ETIMEDOUT) {
                    LOG(WARNING) << "SSL handshake timed out after "
                                 << handshake_timeout_ms
                                 << "ms while waiting to send on fd=" << fd
                                 << " remote_side=" << _remote_side;
                }
                return -1;
            }
            break;
 
        default: {
            const unsigned long e = ERR_get_error();
            if (ssl_error == SSL_ERROR_ZERO_RETURN || e == 0) {
                errno = ECONNRESET;
                LOG(ERROR) << "SSL connection was shutdown by peer: " << _remote_side;
            } else if (ssl_error == SSL_ERROR_SYSCALL) {
                PLOG(ERROR) << "Fail to SSL_do_handshake";
            } else {
                errno = ESSL;
                LOG(ERROR) << "Fail to SSL_do_handshake: " << SSLError(e);
            }
            return -1;
        }
        }
    }
}

ssize_t Socket::DoRead(size_t size_hint) { __builtin_trap() /* STUB: not implemented */; }

int Socket::FightAuthentication(int* auth_error) { __builtin_trap() /* STUB: not implemented */; }

void Socket::SetAuthentication(int error_code) { __builtin_trap() /* STUB: not implemented */; }

AuthContext* Socket::mutable_auth_context() { __builtin_trap() /* STUB: not implemented */; }

int Socket::OnInputEvent(void* user_data, uint32_t events,
                         const bthread_attr_t& thread_attr) { __builtin_trap() /* STUB: not implemented */; }

void DereferenceSocket(Socket* s) { __builtin_trap() /* STUB: not implemented */; }

void Socket::UpdateStatsEverySecond(int64_t now_ms) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
struct ObjectPtr {
    ObjectPtr(const T* obj) : _obj(obj) { __builtin_trap() /* STUB: not implemented */; }
    const T* _obj;
};

template <typename T>
ObjectPtr<T> ShowObject(const T* obj) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
std::ostream& operator<<(std::ostream& os, const ObjectPtr<T>& obj) { __builtin_trap() /* STUB: not implemented */; }

void Socket::DebugSocket(std::ostream& os, SocketId id) { __builtin_trap() /* STUB: not implemented */; }

int Socket::CheckHealth() { __builtin_trap() /* STUB: not implemented */; }

int Socket::AddStream(StreamId stream_id) { __builtin_trap() /* STUB: not implemented */; }

int Socket::RemoveStream(StreamId stream_id) { __builtin_trap() /* STUB: not implemented */; }

void Socket::ResetAllStreams(int error_code, const std::string& error_text) { __builtin_trap() /* STUB: not implemented */; }

int SocketUser::CheckHealth(Socket* ptr) { __builtin_trap() /* STUB: not implemented */; }

void SocketUser::AfterRevived(Socket* ptr) { __builtin_trap() /* STUB: not implemented */; }

////////// SocketPool //////////////

inline SocketPool::SocketPool(const SocketOptions& opt)
    : _options(opt)
    , _remote_side(opt.remote_side)
    , _numfree(0)
    , _numinflight(0) { __builtin_trap() /* STUB: not implemented */; }

inline SocketPool::~SocketPool() { __builtin_trap() /* STUB: not implemented */; }

inline int SocketPool::GetSocket(SocketUniquePtr* ptr) { __builtin_trap() /* STUB: not implemented */; }

inline void SocketPool::ReturnSocket(Socket* sock) { __builtin_trap() /* STUB: not implemented */; }

inline void SocketPool::ListSockets(std::vector<SocketId>* out, size_t max_count) { __builtin_trap() /* STUB: not implemented */; }

Socket::SharedPart* Socket::GetOrNewSharedPartSlower() { __builtin_trap() /* STUB: not implemented */; }

void Socket::ShareStats(Socket* main_socket) { __builtin_trap() /* STUB: not implemented */; }

int Socket::GetPooledSocket(SocketUniquePtr* pooled_socket) { __builtin_trap() /* STUB: not implemented */; }

int Socket::ReturnToPool() { __builtin_trap() /* STUB: not implemented */; }

bool Socket::HasSocketPool() const { __builtin_trap() /* STUB: not implemented */; }

void Socket::ListPooledSockets(std::vector<SocketId>* out, size_t max_count) { __builtin_trap() /* STUB: not implemented */; }

bool Socket::GetPooledSocketStats(int* numfree, int* numinflight) { __builtin_trap() /* STUB: not implemented */; }
    
int Socket::GetShortSocket(SocketUniquePtr* short_socket) { __builtin_trap() /* STUB: not implemented */; }

int Socket::GetAgentSocket(SocketUniquePtr* out, bool (*checkfn)(Socket*)) { __builtin_trap() /* STUB: not implemented */; }

int Socket::PeekAgentSocket(SocketUniquePtr* out) const { __builtin_trap() /* STUB: not implemented */; }

void Socket::GetStat(SocketStat* s) const { __builtin_trap() /* STUB: not implemented */; }

void Socket::AddInputBytes(size_t bytes) { __builtin_trap() /* STUB: not implemented */; }
void Socket::AddInputMessages(size_t count) { __builtin_trap() /* STUB: not implemented */; }
void Socket::CancelUnwrittenBytes(size_t bytes) { __builtin_trap() /* STUB: not implemented */; }
void Socket::AddOutputBytes(size_t bytes) { __builtin_trap() /* STUB: not implemented */; }
void Socket::AddOutputMessages(size_t count) { __builtin_trap() /* STUB: not implemented */; }

SocketId Socket::main_socket_id() const { __builtin_trap() /* STUB: not implemented */; }

void Socket::OnProgressiveReadCompleted() { __builtin_trap() /* STUB: not implemented */; }

SocketSSLContext::SocketSSLContext()
    : raw_ctx(NULL)
{ __builtin_trap() /* STUB: not implemented */; }

SocketSSLContext::~SocketSSLContext() { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc


namespace std {
ostream& operator<<(ostream& os, const brpc::Socket& sock) { __builtin_trap() /* STUB: not implemented */; }
}
