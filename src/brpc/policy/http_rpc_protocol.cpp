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


#include <google/protobuf/descriptor.h>             // MethodDescriptor
#include <google/protobuf/text_format.h>
#include <gflags/gflags.h>
#include <string>

#include "brpc/policy/http_rpc_protocol.h"

#include "butil/string_printf.h"
#include "butil/string_splitter.h"                  // StringMultiSplitter
#include "butil/strings/string_util.h"
#include "butil/sys_byteorder.h"
#include "butil/time.h"
#include "butil/unique_ptr.h"                       // std::unique_ptr

#include "json2pb/pb_to_json.h"                     // ProtoMessageToJson
#include "json2pb/json_to_pb.h"                     // JsonToProtoMessage
#include "brpc/compress.h"
#include "brpc/errno.pb.h"                          // ENOSERVICE, ENOMETHOD
#include "brpc/controller.h"                        // Controller
#include "brpc/server.h"                            // Server
#include "brpc/details/server_private_accessor.h"
#include "brpc/span.h"
#include "brpc/socket.h"                            // Socket
#include "brpc/rpc_dump.h"                          // SampledRequest
#include "brpc/http_status_code.h"                  // HTTP_STATUS_*
#include "brpc/details/controller_private_accessor.h"
#include "brpc/builtin/index_service.h"             // IndexService
#include "brpc/policy/gzip_compress.h"
#include "brpc/policy/http2_rpc_protocol.h"
#include "brpc/details/usercode_backup_pool.h"
#include "brpc/grpc.h"

extern "C" {
void bthread_assign_data(void* data);
}

namespace brpc {

int is_failed_after_queries(const http_parser* parser);
int is_failed_after_http_version(const http_parser* parser);
DECLARE_bool(http_verbose);
DECLARE_int32(http_verbose_max_body_length);
// Defined in grpc.cpp
int64_t ConvertGrpcTimeoutToUS(const std::string* grpc_timeout);

namespace policy {

DEFINE_int32(http_max_error_length, 2048, "Max printed length of a http error");

DEFINE_int32(http_body_compress_threshold, 512, "Not compress http body when "
             "it's less than so many bytes.");

DEFINE_string(http_header_of_user_ip, "", "http requests sent by proxies may "
              "set the client ip in http headers. When this flag is non-empty, "
              "brpc will read ip:port from the specified header for "
              "authorization and set Controller::remote_side(). Currently, "
              "support IPv4 address only.");

DEFINE_bool(pb_enum_as_number, false,
            "[Not recommended] Convert enums in "
            "protobuf to json as numbers, affecting both client-side and "
            "server-side");

DEFINE_string(request_id_header, "x-request-id", "The http header to mark a session");

DEFINE_bool(use_http_error_code, false, "Whether set the x-bd-error-code header "
                                        "of http response to brpc error code");

// Read user address from the header specified by -http_header_of_user_ip
static bool GetUserAddressFromHeaderImpl(const HttpHeader& headers,
                                         butil::EndPoint* user_addr) { __builtin_trap() /* STUB: not implemented */; }

inline bool GetUserAddressFromHeader(const HttpHeader& headers,
                                     butil::EndPoint* user_addr) { __builtin_trap() /* STUB: not implemented */; }

CommonStrings::CommonStrings()
    : ACCEPT("accept")
    , DEFAULT_ACCEPT("*/*")
    , USER_AGENT("user-agent")
    , DEFAULT_USER_AGENT("brpc/1.0 curl/7.0")
    , CONTENT_TYPE("content-type")
    , CONTENT_TYPE_TEXT("text/plain")
    , CONTENT_TYPE_JSON("application/json")
    , CONTENT_TYPE_PROTO("application/proto")
    , CONTENT_TYPE_SPRING_PROTO("application/x-protobuf")
    , ERROR_CODE("x-bd-error-code")
    , AUTHORIZATION("authorization")
    , ACCEPT_ENCODING("accept-encoding")
    , CONTENT_ENCODING("content-encoding")
    , CONTENT_LENGTH("content_length")
    , EXPECT("expect")
    , CONTINUE_100("100-continue")
    , GZIP("gzip")
    , CONNECTION("connection")
    , KEEP_ALIVE("keep-alive")
    , CLOSE("close")
    , LOG_ID("log-id")
    , DEFAULT_METHOD("default_method")
    , NO_METHOD("no_method")
    , H2_SCHEME(":scheme")
    , H2_SCHEME_HTTP("http")
    , H2_SCHEME_HTTPS("https")
    , H2_AUTHORITY(":authority")
    , H2_PATH(":path")
    , H2_STATUS(":status")
    , STATUS_200("200")
    , H2_METHOD(":method")
    , METHOD_GET("GET")
    , METHOD_POST("POST")
    , TE("te")
    , TRAILERS("trailers")
    , GRPC_ENCODING("grpc-encoding")
    , GRPC_ACCEPT_ENCODING("grpc-accept-encoding")
    , GRPC_ACCEPT_ENCODING_VALUE("identity,gzip")
    , GRPC_STATUS("grpc-status")
    , GRPC_MESSAGE("grpc-message")
    , GRPC_TIMEOUT("grpc-timeout")
    , DEFAULT_PATH("/")
{ __builtin_trap() /* STUB: not implemented */; }

static CommonStrings* common = NULL;
static pthread_once_t g_common_strings_once = PTHREAD_ONCE_INIT;
static void CreateCommonStrings() { __builtin_trap() /* STUB: not implemented */; }
// Called in global.cpp
int InitCommonStrings() { __builtin_trap() /* STUB: not implemented */; }
static const int ALLOW_UNUSED force_creation_of_common = InitCommonStrings();
const CommonStrings* get_common_strings() { __builtin_trap() /* STUB: not implemented */; }

HttpContentType ParseContentType(butil::StringPiece ct, bool* is_grpc_ct) { __builtin_trap() /* STUB: not implemented */; }

static void PrintMessage(const butil::IOBuf& inbuf,
                         bool request_or_response,
                         bool has_content) { __builtin_trap() /* STUB: not implemented */; }

static void AddGrpcPrefix(butil::IOBuf* body, bool compressed) { __builtin_trap() /* STUB: not implemented */; }

static bool RemoveGrpcPrefix(butil::IOBuf* body, bool* compressed) { __builtin_trap() /* STUB: not implemented */; }

static bool JsonToProtoMessage(const butil::IOBuf& body,
                               google::protobuf::Message* message,
                               Controller* cntl, int error_code) { __builtin_trap() /* STUB: not implemented */; }

static bool ProtoMessageToJson(const google::protobuf::Message& message,
                               butil::IOBufAsZeroCopyOutputStream* wrapper,
                               Controller* cntl, int error_code) { __builtin_trap() /* STUB: not implemented */; }

static bool ProtoJsonToProtoMessage(const butil::IOBuf& body,
                                    google::protobuf::Message* message,
                                    Controller* cntl, int error_code) { __builtin_trap() /* STUB: not implemented */; }

static bool ProtoMessageToProtoJson(const google::protobuf::Message& message,
                                    butil::IOBufAsZeroCopyOutputStream* wrapper,
                                    Controller* cntl, int error_code) { __builtin_trap() /* STUB: not implemented */; }

void ProcessHttpResponse(InputMessageBase* msg) { __builtin_trap() /* STUB: not implemented */; }

void SerializeHttpRequest(butil::IOBuf* /*not used*/,
                          Controller* cntl,
                          const google::protobuf::Message* pbreq) { __builtin_trap() /* STUB: not implemented */; }

void PackHttpRequest(butil::IOBuf* buf,
                     SocketMessage**,
                     uint64_t correlation_id,
                     const google::protobuf::MethodDescriptor*,
                     Controller* cntl,
                     const butil::IOBuf& /*unused*/,
                     const Authenticator* auth) { __builtin_trap() /* STUB: not implemented */; }

inline bool SupportGzip(Controller* cntl) { __builtin_trap() /* STUB: not implemented */; }

class HttpResponseSender {
friend class HttpResponseSenderAsDone;
public:
    HttpResponseSender()
        : HttpResponseSender(NULL) { __builtin_trap() /* STUB: not implemented */; }
    explicit HttpResponseSender(Controller* cntl/*own*/)
        : _cntl(cntl)
        , _messages(NULL)
        , _method_status(NULL)
        , _received_us(0)
        , _h2_stream_id(-1) { __builtin_trap() /* STUB: not implemented */; }

    HttpResponseSender(HttpResponseSender&& s) noexcept
        : _cntl(std::move(s._cntl))
        , _messages(s._messages)
        , _method_status(s._method_status)
        , _received_us(s._received_us)
        , _h2_stream_id(s._h2_stream_id) { __builtin_trap() /* STUB: not implemented */; }
    ~HttpResponseSender();

    void set_messages(RpcPBMessages* messages) { __builtin_trap() /* STUB: not implemented */; }
    void set_method_status(MethodStatus* ms) { __builtin_trap() /* STUB: not implemented */; }
    void set_received_us(int64_t t) { __builtin_trap() /* STUB: not implemented */; }
    void set_h2_stream_id(int id) { __builtin_trap() /* STUB: not implemented */; }

private:
    std::unique_ptr<Controller, LogErrorTextAndDelete> _cntl;
    RpcPBMessages* _messages;
    MethodStatus* _method_status;
    int64_t _received_us;
    int _h2_stream_id;
};

class HttpResponseSenderAsDone : public google::protobuf::Closure {
public:
    explicit HttpResponseSenderAsDone(HttpResponseSender* s) : _sender(std::move(*s)) { __builtin_trap() /* STUB: not implemented */; }
    void Run() override { __builtin_trap() /* STUB: not implemented */; }

private:
    HttpResponseSender _sender;
};

HttpResponseSender::~HttpResponseSender() { __builtin_trap() /* STUB: not implemented */; }

// Normalize the sub string of `uri_path' covered by `splitter' and
// put it into `unresolved_path'
static void FillUnresolvedPath(std::string* unresolved_path,
                               const std::string& uri_path,
                               butil::StringSplitter& splitter) { __builtin_trap() /* STUB: not implemented */; }

inline const Server::MethodProperty*
FindMethodPropertyByURIImpl(const std::string& uri_path, const Server* server,
                            std::string* unresolved_path) { __builtin_trap() /* STUB: not implemented */; }

// Used in UT, don't be static
const Server::MethodProperty*
FindMethodPropertyByURI(const std::string& uri_path, const Server* server,
                        std::string* unresolved_path) { __builtin_trap() /* STUB: not implemented */; }

ParseResult ParseHttpMessage(butil::IOBuf *source, Socket *socket,
                             bool read_eof, const void* arg) { __builtin_trap() /* STUB: not implemented */; }

static void SendUnauthorizedResponse(const std::string& user_error_text, Socket* socket, const InputMessageBase* msg) { __builtin_trap() /* STUB: not implemented */; }

bool VerifyHttpRequest(const InputMessageBase* msg) { __builtin_trap() /* STUB: not implemented */; }


// Defined in baidu_rpc_protocol.cpp
void EndRunningCallMethodInPool(
    ::google::protobuf::Service* service,
    const ::google::protobuf::MethodDescriptor* method,
    ::google::protobuf::RpcController* controller,
    const ::google::protobuf::Message* request,
    ::google::protobuf::Message* response,
    ::google::protobuf::Closure* done);

void ProcessHttpRequest(InputMessageBase *msg) { __builtin_trap() /* STUB: not implemented */; }

bool ParseHttpServerAddress(butil::EndPoint* point, const char* server_addr_and_port) { __builtin_trap() /* STUB: not implemented */; }

const std::string& GetHttpMethodName(
    const google::protobuf::MethodDescriptor*,
    const Controller* cntl) { __builtin_trap() /* STUB: not implemented */; }

void HttpContext::CheckProgressiveRead(const void* arg, Socket *socket) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace policy
} // namespace brpc
