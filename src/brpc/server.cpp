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


#include <iomanip>
#include <arpa/inet.h>                              // inet_aton
#include <fcntl.h>                                  // O_CREAT
#include <sys/stat.h>                               // mkdir
#include <gflags/gflags.h>
#include <google/protobuf/descriptor.h>             // ServiceDescriptor
#include "idl_options.pb.h"                         // option(idl_support)
#include "bthread/unstable.h"                       // bthread_keytable_pool_init
#include "butil/macros.h"                           // ARRAY_SIZE
#include "butil/fd_guard.h"                         // fd_guard
#include "butil/logging.h"                          // CHECK
#include "butil/time.h"
#include "butil/class_name.h"
#include "butil/string_printf.h"
#include "butil/strings/string_util.h"
#include "butil/debug/leak_annotations.h"
#include "brpc/log.h"
#include "brpc/compress.h"
#include "brpc/checksum.h"
#include "brpc/policy/nova_pbrpc_protocol.h"
#include "brpc/global.h"
#include "brpc/socket_map.h"                   // SocketMapList
#include "brpc/acceptor.h"                     // Acceptor
#include "brpc/details/ssl_helper.h"           // CreateServerSSLContext
#include "brpc/protocol.h"                     // ListProtocols
#include "brpc/nshead_service.h"               // NsheadService
#ifdef ENABLE_THRIFT_FRAMED_PROTOCOL
#include "brpc/thrift_service.h"               // ThriftService
#endif
#include "brpc/builtin/bad_method_service.h"   // BadMethodService
#include "brpc/builtin/get_favicon_service.h"
#include "brpc/builtin/get_js_service.h"
#include "brpc/builtin/grpc_health_check_service.h"  // GrpcHealthCheckService
#include "brpc/builtin/version_service.h"
#include "brpc/builtin/health_service.h"
#include "brpc/builtin/list_service.h"
#include "brpc/builtin/status_service.h"
#include "brpc/builtin/protobufs_service.h"
#include "brpc/builtin/threads_service.h"
#include "brpc/builtin/vlog_service.h"
#include "brpc/builtin/index_service.h"        // IndexService
#include "brpc/builtin/connections_service.h"  // ConnectionsService
#include "brpc/builtin/flags_service.h"        // FlagsService
#include "brpc/builtin/vars_service.h"         // VarsService
#include "brpc/builtin/rpcz_service.h"         // RpczService
#include "brpc/builtin/dir_service.h"          // DirService
#include "brpc/builtin/pprof_service.h"        // PProfService
#include "brpc/builtin/bthreads_service.h"     // BthreadsService
#include "brpc/builtin/ids_service.h"          // IdsService
#include "brpc/builtin/sockets_service.h"      // SocketsService
#include "brpc/builtin/hotspots_service.h"     // HotspotsService
#include "brpc/builtin/prometheus_metrics_service.h"
#include "brpc/builtin/memory_service.h"
#include "brpc/details/method_status.h"
#include "brpc/load_balancer.h"
#include "brpc/naming_service.h"
#include "brpc/simple_data_pool.h"
#include "brpc/server.h"
#include "brpc/trackme.h"
#include "brpc/restful.h"
#include "brpc/rtmp.h"
#include "brpc/builtin/common.h"               // GetProgramName
#include "brpc/details/tcmalloc_extension.h"
#include "brpc/rdma/rdma_helper.h"
#include "brpc/baidu_master_service.h"
#include "brpc/transport_factory.h"

inline std::ostream& operator<<(std::ostream& os, const timeval& tm) { __builtin_trap() /* STUB: not implemented */; }

extern "C" {
void* bthread_get_assigned_data();
}

DECLARE_int32(task_group_ntags);

namespace brpc {

BAIDU_CASSERT(sizeof(int32_t) == sizeof(butil::subtle::Atomic32),
              Atomic32_must_be_int32);

extern const char* const g_server_info_prefix = "rpc_server";

const char* status_str(Server::Status s) { __builtin_trap() /* STUB: not implemented */; }

butil::static_atomic<int> g_running_server_count = BUTIL_STATIC_ATOMIC_INIT(0);

// Following services may have security issues and are disabled by default.
DEFINE_bool(enable_dir_service, false, "Enable /dir");
DEFINE_bool(enable_threads_service, false, "Enable /threads");

DECLARE_int32(usercode_backup_threads);
DECLARE_bool(usercode_in_pthread);

// NOTE: never make s_ncore extern const whose ctor seq against other
// compilation units is undefined.
const int s_ncore = sysconf(_SC_NPROCESSORS_ONLN);

ServerOptions::ServerOptions()
    : idle_timeout_sec(-1)
    , nshead_service(NULL)
    , thrift_service(NULL)
    , mongo_service_adaptor(NULL)
    , auth(NULL)
    , server_owns_auth(false)
    , interceptor(NULL)
    , server_owns_interceptor(false)
    , num_threads(8)
    , max_concurrency(0)
    , session_local_data_factory(NULL)
    , reserved_session_local_data(0)
    , thread_local_data_factory(NULL)
    , reserved_thread_local_data(0)
    , bthread_init_fn(NULL)
    , bthread_init_args(NULL)
    , bthread_init_count(0)
    , internal_port(-1)
    , has_builtin_services(true)
    , force_ssl(false)
    , socket_mode(SOCKET_MODE_TCP)
    , baidu_master_service(NULL)
    , http_master_service(NULL)
    , health_reporter(NULL)
    , rtmp_service(NULL)
    , redis_service(NULL)
    , bthread_tag(BTHREAD_TAG_DEFAULT)
    , rpc_pb_message_factory(NULL)
    , ignore_eovercrowded(false) { __builtin_trap() /* STUB: not implemented */; }

ServerSSLOptions* ServerOptions::mutable_ssl_options() { __builtin_trap() /* STUB: not implemented */; }

Server::MethodProperty::OpaqueParams::OpaqueParams()
    : is_tabbed(false)
    , allow_default_url(false)
    , allow_http_body_to_pb(true)
    , pb_bytes_to_base64(false)
    , pb_single_repeated_to_array(false) { __builtin_trap() /* STUB: not implemented */; }

Server::MethodProperty::MethodProperty()
    : is_builtin_service(false)
    , own_method_status(false)
    , http_url(NULL)
    , service(NULL)
    , method(NULL)
    , status(NULL)
    , ignore_eovercrowded(false) { __builtin_trap() /* STUB: not implemented */; }

static timeval GetUptime(void* arg/*start_time*/) { __builtin_trap() /* STUB: not implemented */; }

static void PrintStartTime(std::ostream& os, void* arg) { __builtin_trap() /* STUB: not implemented */; }

static void PrintSupportedLB(std::ostream& os, void*) { __builtin_trap() /* STUB: not implemented */; }

static void PrintSupportedNS(std::ostream& os, void*) { __builtin_trap() /* STUB: not implemented */; }

static void PrintSupportedProtocols(std::ostream& os, void*) { __builtin_trap() /* STUB: not implemented */; }

static void PrintSupportedCompressions(std::ostream& os, void*) { __builtin_trap() /* STUB: not implemented */; }

static void PrintSupportedChecksums(std::ostream& os, void*) { __builtin_trap() /* STUB: not implemented */; }

static void PrintEnabledProfilers(std::ostream& os, void*) { __builtin_trap() /* STUB: not implemented */; }

static bvar::PassiveStatus<std::string> s_lb_st(
    "rpc_load_balancer", PrintSupportedLB, NULL);

static bvar::PassiveStatus<std::string> s_ns_st(
    "rpc_naming_service", PrintSupportedNS, NULL);

static bvar::PassiveStatus<std::string> s_proto_st(
    "rpc_protocols", PrintSupportedProtocols, NULL);

static bvar::PassiveStatus<std::string> s_comp_st(
    "rpc_compressions", PrintSupportedCompressions, NULL);

static bvar::PassiveStatus<std::string> s_cksum_st(
    "rpc_checksums", PrintSupportedChecksums, NULL);

static bvar::PassiveStatus<std::string> s_prof_st(
    "rpc_profilers", PrintEnabledProfilers, NULL);

static int32_t GetConnectionCount(void* arg) { __builtin_trap() /* STUB: not implemented */; }

static int32_t GetServiceCount(void* arg) { __builtin_trap() /* STUB: not implemented */; }

static int32_t GetBuiltinServiceCount(void* arg) { __builtin_trap() /* STUB: not implemented */; }

static bvar::Vector<unsigned, 2> GetSessionLocalDataCount(void* arg) { __builtin_trap() /* STUB: not implemented */; }

static int cast_no_barrier_int(void* arg) { __builtin_trap() /* STUB: not implemented */; }

std::string Server::ServerPrefix() const { __builtin_trap() /* STUB: not implemented */; }

void* Server::UpdateDerivedVars(void* arg) { __builtin_trap() /* STUB: not implemented */; }

const std::string Server::ServiceProperty::service_name() const { __builtin_trap() /* STUB: not implemented */; }

Server::Server(ProfilerLinker)
    : _session_local_data_pool(NULL)
    , _status(UNINITIALIZED)
    , _builtin_service_count(0)
    , _virtual_service_count(0)
    , _failed_to_set_max_concurrency_of_method(false)
    , _failed_to_set_ignore_eovercrowded(false)
    , _am(NULL)
    , _internal_am(NULL)
    , _first_service(NULL)
    , _tab_info_list(NULL)
    , _global_restful_map(NULL)
    , _last_start_time(0)
    , _derivative_thread(INVALID_BTHREAD)
    , _keytable_pool(NULL)
    , _eps_bvar(&_nerror_bvar)
    , _concurrency(0)
    , _concurrency_bvar(cast_no_barrier_int, &_concurrency)
    , _has_progressive_read_method(false) { __builtin_trap() /* STUB: not implemented */; }

Server::~Server() { __builtin_trap() /* STUB: not implemented */; }

int Server::AddBuiltinServices() { __builtin_trap() /* STUB: not implemented */; }

BUTIL_FORCE_INLINE bool is_http_protocol(const char* name) { __builtin_trap() /* STUB: not implemented */; }

BUTIL_FORCE_INLINE bool is_rdma_handshake_protocol(const char* name) { __builtin_trap() /* STUB: not implemented */; }

Acceptor* Server::BuildAcceptor() { __builtin_trap() /* STUB: not implemented */; }

int Server::InitializeOnce() { __builtin_trap() /* STUB: not implemented */; }

int Server::InitALPNOptions(const ServerSSLOptions* options) { __builtin_trap() /* STUB: not implemented */; }

static void* CreateServerTLS(const void* args) { __builtin_trap() /* STUB: not implemented */; }
static void DestroyServerTLS(void* data, const void* void_factory) { __builtin_trap() /* STUB: not implemented */; }

struct BthreadInitArgs {
    bool (*bthread_init_fn)(void* args); // default: NULL (do nothing)
    void* bthread_init_args;             // default: NULL
    bool result;
    bool done;
    bool stop;
    bthread_t th;
};

static void* BthreadInitEntry(void* void_args) { __builtin_trap() /* STUB: not implemented */; }

struct RevertServerStatus {
    inline void operator()(Server* s) const { __builtin_trap() /* STUB: not implemented */; }
};

static int get_port_from_fd(int fd) { __builtin_trap() /* STUB: not implemented */; }

bool Server::CreateConcurrencyLimiter(const AdaptiveMaxConcurrency& amc,
                                      ConcurrencyLimiter** out) { __builtin_trap() /* STUB: not implemented */; }


static AdaptiveMaxConcurrency g_default_max_concurrency_of_method(0);
static bool g_default_ignore_eovercrowded(false);

inline void copy_and_fill_server_options(ServerOptions& dst, const ServerOptions& src) { __builtin_trap() /* STUB: not implemented */; }

int Server::StartInternal(const butil::EndPoint& endpoint,
                          const PortRange& port_range,
                          const ServerOptions *opt) { __builtin_trap() /* STUB: not implemented */; }

int Server::Start(const butil::EndPoint& endpoint, const ServerOptions* opt) { __builtin_trap() /* STUB: not implemented */; }

int Server::Start(const char* ip_port_str, const ServerOptions* opt) { __builtin_trap() /* STUB: not implemented */; }

int Server::Start(int port, const ServerOptions* opt) { __builtin_trap() /* STUB: not implemented */; }

int Server::Start(const char* ip_str, PortRange port_range,
                  const ServerOptions *opt) { __builtin_trap() /* STUB: not implemented */; }

int Server::Start(PortRange port_range, const ServerOptions* opt) { __builtin_trap() /* STUB: not implemented */; }

int Server::Stop(int timeout_ms) { __builtin_trap() /* STUB: not implemented */; }

// NOTE: Join() can happen before Stop().
int Server::Join() { __builtin_trap() /* STUB: not implemented */; }

int Server::AddServiceInternal(google::protobuf::Service* service,
                               bool is_builtin_service,
                               const ServiceOptions& svc_opt) { __builtin_trap() /* STUB: not implemented */; }

ServiceOptions::ServiceOptions()
    : ownership(SERVER_DOESNT_OWN_SERVICE)
    , allow_default_url(false)
    , allow_http_body_to_pb(true)
#ifdef BAIDU_INTERNAL
    , pb_bytes_to_base64(false)
#else
    , pb_bytes_to_base64(true)
#endif
    , pb_single_repeated_to_array(false)
    , enable_progressive_read(false)
    { __builtin_trap() /* STUB: not implemented */; }

int Server::AddService(google::protobuf::Service* service,
                       ServiceOwnership ownership) { __builtin_trap() /* STUB: not implemented */; }

int Server::AddService(google::protobuf::Service* service,
                       ServiceOwnership ownership,
                       const butil::StringPiece& restful_mappings,
                       bool allow_default_url) { __builtin_trap() /* STUB: not implemented */; }

int Server::AddService(google::protobuf::Service* service,
                       const ServiceOptions& options) { __builtin_trap() /* STUB: not implemented */; }

int Server::AddBuiltinService(google::protobuf::Service* service) { __builtin_trap() /* STUB: not implemented */; }

void Server::RemoveMethodsOf(google::protobuf::Service* service) { __builtin_trap() /* STUB: not implemented */; }

int Server::RemoveService(google::protobuf::Service* service) { __builtin_trap() /* STUB: not implemented */; }

void Server::ClearServices() { __builtin_trap() /* STUB: not implemented */; }

google::protobuf::Service* Server::FindServiceByFullName(
    const butil::StringPiece& full_name) const { __builtin_trap() /* STUB: not implemented */; }

google::protobuf::Service* Server::FindServiceByName(
    const butil::StringPiece& name) const { __builtin_trap() /* STUB: not implemented */; }

void Server::GetStat(ServerStatistics* stat) const { __builtin_trap() /* STUB: not implemented */; }

void Server::ListServices(std::vector<google::protobuf::Service*> *services) { __builtin_trap() /* STUB: not implemented */; }

void Server::GenerateVersionIfNeeded() { __builtin_trap() /* STUB: not implemented */; }

void Server::PutPidFileIfNeeded() { __builtin_trap() /* STUB: not implemented */; }

void Server::RunUntilAskedToQuit() { __builtin_trap() /* STUB: not implemented */; }

void* thread_local_data() { __builtin_trap() /* STUB: not implemented */; }

inline void tabs_li(std::ostream& os, const char* link,
                    const char* tab_name, const char* current_tab_name) { __builtin_trap() /* STUB: not implemented */; }

void Server::PrintTabsBody(std::ostream& os,
                           const char* current_tab_name) const { __builtin_trap() /* STUB: not implemented */; }

static pthread_mutex_t g_dummy_server_mutex = PTHREAD_MUTEX_INITIALIZER;
static Server* g_dummy_server = NULL;

int StartDummyServerAt(int port, ProfilerLinker) { __builtin_trap() /* STUB: not implemented */; }

bool IsDummyServerRunning() { __builtin_trap() /* STUB: not implemented */; }

const Server::MethodProperty*
Server::FindMethodPropertyByFullName(const butil::StringPiece& fullname) const  { __builtin_trap() /* STUB: not implemented */; }

const Server::MethodProperty*
Server::FindMethodPropertyByFullName(const butil::StringPiece& service_name/*full*/,
                                     const butil::StringPiece& method_name) const { __builtin_trap() /* STUB: not implemented */; }

const Server::MethodProperty*
Server::FindMethodPropertyByNameAndIndex(const butil::StringPiece& service_name,
                                         int method_index) const { __builtin_trap() /* STUB: not implemented */; }

const Server::ServiceProperty*
Server::FindServicePropertyByFullName(const butil::StringPiece& fullname) const { __builtin_trap() /* STUB: not implemented */; }

const Server::ServiceProperty*
Server::FindServicePropertyByName(const butil::StringPiece& name) const { __builtin_trap() /* STUB: not implemented */; }

int Server::AddCertificate(const CertInfo& cert) { __builtin_trap() /* STUB: not implemented */; }

bool Server::AddCertMapping(CertMaps& bg, const SSLContext& ssl_ctx) { __builtin_trap() /* STUB: not implemented */; }

int Server::RemoveCertificate(const CertInfo& cert) { __builtin_trap() /* STUB: not implemented */; }

bool Server::RemoveCertMapping(CertMaps& bg, const SSLContext& ssl_ctx) { __builtin_trap() /* STUB: not implemented */; }

int Server::ResetCertificates(const std::vector<CertInfo>& certs) { __builtin_trap() /* STUB: not implemented */; }

bool Server::ResetCertMappings(CertMaps& bg, const SSLContextMap& ctx_map) { __builtin_trap() /* STUB: not implemented */; }

void Server::FreeSSLContexts() { __builtin_trap() /* STUB: not implemented */; }

bool Server::ClearCertMapping(CertMaps& bg) { __builtin_trap() /* STUB: not implemented */; }

int Server::ResetMaxConcurrency(int max_concurrency) { __builtin_trap() /* STUB: not implemented */; }

AdaptiveMaxConcurrency& Server::MaxConcurrencyOf(MethodProperty* mp) { __builtin_trap() /* STUB: not implemented */; }

int Server::MaxConcurrencyOf(const MethodProperty* mp) const { __builtin_trap() /* STUB: not implemented */; }

AdaptiveMaxConcurrency& Server::MaxConcurrencyOf(const butil::StringPiece& full_method_name) { __builtin_trap() /* STUB: not implemented */; }

int Server::MaxConcurrencyOf(const butil::StringPiece& full_method_name) const { __builtin_trap() /* STUB: not implemented */; }

AdaptiveMaxConcurrency& Server::MaxConcurrencyOf(const butil::StringPiece& full_service_name,
                              const butil::StringPiece& method_name) { __builtin_trap() /* STUB: not implemented */; }

int Server::MaxConcurrencyOf(const butil::StringPiece& full_service_name,
                             const butil::StringPiece& method_name) const { __builtin_trap() /* STUB: not implemented */; }

AdaptiveMaxConcurrency& Server::MaxConcurrencyOf(google::protobuf::Service* service,
                              const butil::StringPiece& method_name) { __builtin_trap() /* STUB: not implemented */; }

int Server::MaxConcurrencyOf(google::protobuf::Service* service,
                             const butil::StringPiece& method_name) const { __builtin_trap() /* STUB: not implemented */; }

bool& Server::IgnoreEovercrowdedOf(const butil::StringPiece& full_method_name) { __builtin_trap() /* STUB: not implemented */; }

bool Server::IgnoreEovercrowdedOf(const butil::StringPiece& full_method_name) const { __builtin_trap() /* STUB: not implemented */; }

bool Server::AcceptRequest(Controller* cntl) const { __builtin_trap() /* STUB: not implemented */; }

#ifdef SSL_CTRL_SET_TLSEXT_HOSTNAME
int Server::SSLSwitchCTXByHostname(struct ssl_st* ssl,
                                   int* al, void* se) { __builtin_trap() /* STUB: not implemented */; }
#endif // SSL_CTRL_SET_TLSEXT_HOSTNAME

}  // namespace brpc
