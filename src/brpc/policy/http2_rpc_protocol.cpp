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


#include "brpc/policy/http2_rpc_protocol.h"
#include "brpc/details/controller_private_accessor.h"
#include "brpc/server.h"
#include "butil/base64.h"
#include "brpc/log.h"

namespace brpc {

DECLARE_bool(http_verbose);
DECLARE_int32(http_verbose_max_body_length);
DECLARE_int32(health_check_interval);
DECLARE_bool(usercode_in_pthread);

namespace policy {

DEFINE_int32(h2_client_header_table_size,
             H2Settings::DEFAULT_HEADER_TABLE_SIZE,
             "maximum size of compression tables for decoding headers");
DEFINE_int32(h2_client_stream_window_size, 256 * 1024,
             "Initial window size for stream-level flow control");
DEFINE_int32(h2_client_connection_window_size, 1024 * 1024,
             "Initial window size for connection-level flow control");
DEFINE_int32(h2_client_max_frame_size,
             H2Settings::DEFAULT_MAX_FRAME_SIZE,
             "Size of the largest frame payload that client is willing to receive");

DEFINE_bool(h2_hpack_encode_name, false,
            "Encode name in HTTP2 headers with huffman encoding");
DEFINE_bool(h2_hpack_encode_value, false,
            "Encode value in HTTP2 headers with huffman encoding");

static bool CheckStreamWindowSize(const char*, int32_t val) { __builtin_trap() /* STUB: not implemented */; }
BRPC_VALIDATE_GFLAG(h2_client_stream_window_size, CheckStreamWindowSize);

static bool CheckConnWindowSize(const char*, int32_t val) { __builtin_trap() /* STUB: not implemented */; }
BRPC_VALIDATE_GFLAG(h2_client_connection_window_size, CheckConnWindowSize);

const char* H2StreamState2Str(H2StreamState s) { __builtin_trap() /* STUB: not implemented */; }

static const char* H2ConnectionState2Str(H2ConnectionState s) { __builtin_trap() /* STUB: not implemented */; }

// A series of utilities to load numbers from http2 streams.
inline uint8_t LoadUint8(butil::IOBufBytesIterator& it) { __builtin_trap() /* STUB: not implemented */; }
inline uint16_t LoadUint16(butil::IOBufBytesIterator& it) { __builtin_trap() /* STUB: not implemented */; }
inline uint32_t LoadUint32(butil::IOBufBytesIterator& it) { __builtin_trap() /* STUB: not implemented */; }
inline void SaveUint16(void* out, uint16_t v) { __builtin_trap() /* STUB: not implemented */; }
inline void SaveUint32(void* out, uint32_t v) { __builtin_trap() /* STUB: not implemented */; }

const uint8_t H2_FLAGS_END_STREAM = 0x1;
const uint8_t H2_FLAGS_ACK = 0x1;
const uint8_t H2_FLAGS_END_HEADERS = 0x4;
const uint8_t H2_FLAGS_PADDED = 0x8;
const uint8_t H2_FLAGS_PRIORITY = 0x20;

#define H2_CONNECTION_PREFACE_PREFIX "PRI * HTTP/2.0\r\n\r\nSM\r\n\r\n"
const size_t H2_CONNECTION_PREFACE_PREFIX_SIZE = 24;

void SerializeFrameHead(void* out_buf,
                        uint32_t payload_size, H2FrameType type,
                        uint8_t flags, uint32_t stream_id) { __builtin_trap() /* STUB: not implemented */; }

inline void SerializeFrameHead(void* out_buf, const H2FrameHead& h) { __builtin_trap() /* STUB: not implemented */; }

static int WriteAck(Socket* s, const void* data, size_t n) { __builtin_trap() /* STUB: not implemented */; }

// [ https://tools.ietf.org/html/rfc7540#section-6.5.1 ]

enum H2SettingsIdentifier {
    H2_SETTINGS_HEADER_TABLE_SIZE      = 0x1,
    H2_SETTINGS_ENABLE_PUSH            = 0x2,
    H2_SETTINGS_MAX_CONCURRENT_STREAMS = 0x3,
    H2_SETTINGS_STREAM_WINDOW_SIZE     = 0x4,
    H2_SETTINGS_MAX_FRAME_SIZE         = 0x5,
    H2_SETTINGS_MAX_HEADER_LIST_SIZE   = 0x6
};

// Parse from n bytes from the iterator.
// Returns true on success.
bool ParseH2Settings(H2Settings* out, butil::IOBufBytesIterator& it, size_t n) { __builtin_trap() /* STUB: not implemented */; }

// Maximum value that may be returned by SerializeH2Settings
static const size_t H2_SETTINGS_MAX_BYTE_SIZE = 36;
    
// Serialize to `out' which is at least ByteSize() bytes long.
// Returns bytes written.
size_t SerializeH2Settings(const H2Settings& in, void* out) { __builtin_trap() /* STUB: not implemented */; }

static size_t SerializeH2SettingsFrameAndWU(const H2Settings& in, void* out) { __builtin_trap() /* STUB: not implemented */; }

inline bool AddWindowSize(butil::atomic<int64_t>* window_size, int64_t diff) { __builtin_trap() /* STUB: not implemented */; }

inline bool MinusWindowSize(butil::atomic<int64_t>* window_size, int64_t size) { __builtin_trap() /* STUB: not implemented */; }

static H2Context::FrameHandler s_frame_handlers[H2_FRAME_TYPE_MAX + 1];
static pthread_once_t s_frame_handlers_init_once = PTHREAD_ONCE_INIT;
void InitFrameHandlers() { __builtin_trap() /* STUB: not implemented */; }
inline H2Context::FrameHandler FindFrameHandler(H2FrameType type) { __builtin_trap() /* STUB: not implemented */; }

H2Context::H2Context(Socket* socket, const Server* server)
    : _socket(socket)
    // Maximize the window size to make sending big request possible before
    // receving the remote settings.
    , _remote_window_left(H2Settings::MAX_WINDOW_SIZE)
    , _conn_state(H2_CONNECTION_UNINITIALIZED)
    , _last_received_stream_id(-1)
    , _last_sent_stream_id(1)
    , _goaway_stream_id(-1)
    , _remote_settings_received(false)
    , _deferred_window_update(0) { __builtin_trap() /* STUB: not implemented */; }

H2Context::~H2Context() { __builtin_trap() /* STUB: not implemented */; }

int H2Context::Init() { __builtin_trap() /* STUB: not implemented */; }

H2StreamContext* H2Context::RemoveStreamAndDeferWU(int stream_id) { __builtin_trap() /* STUB: not implemented */; }

void H2Context::RemoveGoAwayStreams(
    int goaway_stream_id, std::vector<H2StreamContext*>* out_streams) { __builtin_trap() /* STUB: not implemented */; }

H2StreamContext* H2Context::FindStream(int stream_id) { __builtin_trap() /* STUB: not implemented */; }

int H2Context::TryToInsertStream(int stream_id, H2StreamContext* ctx) { __builtin_trap() /* STUB: not implemented */; }

ParseResult H2Context::ConsumeFrameHead(
    butil::IOBufBytesIterator& it, H2FrameHead* frame_head) { __builtin_trap() /* STUB: not implemented */; }

ParseResult H2Context::Consume(
    butil::IOBufBytesIterator& it, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

H2ParseResult H2Context::OnHeaders(
    butil::IOBufBytesIterator& it, const H2FrameHead& frame_head) { __builtin_trap() /* STUB: not implemented */; }

H2ParseResult H2StreamContext::OnHeaders(
    butil::IOBufBytesIterator& it, const H2FrameHead& frame_head,
    uint32_t frag_size, uint8_t pad_length) { __builtin_trap() /* STUB: not implemented */; }

H2ParseResult H2Context::OnContinuation(
    butil::IOBufBytesIterator& it, const H2FrameHead& frame_head) { __builtin_trap() /* STUB: not implemented */; }

H2ParseResult H2StreamContext::OnContinuation(
    butil::IOBufBytesIterator& it, const H2FrameHead& frame_head) { __builtin_trap() /* STUB: not implemented */; }

H2ParseResult H2Context::OnData(
    butil::IOBufBytesIterator& it, const H2FrameHead& frame_head) { __builtin_trap() /* STUB: not implemented */; }

H2ParseResult H2StreamContext::OnData(
    butil::IOBufBytesIterator& it, const H2FrameHead& frame_head,
    uint32_t frag_size, uint8_t pad_length) { __builtin_trap() /* STUB: not implemented */; }

H2ParseResult H2Context::OnResetStream(
    butil::IOBufBytesIterator& it, const H2FrameHead& frame_head) { __builtin_trap() /* STUB: not implemented */; }

H2ParseResult H2StreamContext::OnResetStream(
    H2Error h2_error, const H2FrameHead& frame_head) { __builtin_trap() /* STUB: not implemented */; }

H2ParseResult H2StreamContext::OnEndStream() { __builtin_trap() /* STUB: not implemented */; }

H2ParseResult H2Context::OnSettings(
    butil::IOBufBytesIterator& it, const H2FrameHead& frame_head) { __builtin_trap() /* STUB: not implemented */; }

H2ParseResult H2Context::OnPriority(
    butil::IOBufBytesIterator&, const H2FrameHead&) { __builtin_trap() /* STUB: not implemented */; }

H2ParseResult H2Context::OnPushPromise(
    butil::IOBufBytesIterator&, const H2FrameHead&) { __builtin_trap() /* STUB: not implemented */; }

H2ParseResult H2Context::OnPing(
    butil::IOBufBytesIterator& it, const H2FrameHead& frame_head) { __builtin_trap() /* STUB: not implemented */; }

static void* ProcessHttpResponseWrapper(void* void_arg) { __builtin_trap() /* STUB: not implemented */; }

H2ParseResult H2Context::OnGoAway(
    butil::IOBufBytesIterator& it, const H2FrameHead& h) { __builtin_trap() /* STUB: not implemented */; }
                          
H2ParseResult H2Context::OnWindowUpdate(
    butil::IOBufBytesIterator& it, const H2FrameHead& frame_head) { __builtin_trap() /* STUB: not implemented */; }

void H2Context::Describe(std::ostream& os, const DescribeOptions& opt) const { __builtin_trap() /* STUB: not implemented */; }

inline int64_t H2Context::ReleaseDeferredWindowUpdate() { __builtin_trap() /* STUB: not implemented */; }

void H2Context::DeferWindowUpdate(int64_t size) { __builtin_trap() /* STUB: not implemented */; }

#if defined(BRPC_PROFILE_H2)
bvar::Adder<int64_t> g_parse_time;
bvar::PerSecond<bvar::Adder<int64_t> > g_parse_time_per_second(
    "h2_parse_second", &g_parse_time);
#endif

ParseResult ParseH2Message(butil::IOBuf *source, Socket *socket,
                           bool read_eof, const void *arg) { __builtin_trap() /* STUB: not implemented */; }

void H2Context::AddAbandonedStream(uint32_t stream_id) { __builtin_trap() /* STUB: not implemented */; }

inline void H2Context::ClearAbandonedStreams() { __builtin_trap() /* STUB: not implemented */; }

H2StreamContext::H2StreamContext(bool read_body_progressively)
    : HttpContext(read_body_progressively)
    , _conn_ctx(NULL)
#if defined(BRPC_H2_STREAM_STATE)
    , _state(H2_STREAM_IDLE)
#endif
    , _stream_id(0)
    , _stream_ended(false)
    , _remote_window_left(0)
    , _deferred_window_update(0)
    , _correlation_id(INVALID_BTHREAD_ID.value) {
    header().set_version(2, 0);
#ifndef NDEBUG
    get_h2_bvars()->h2_stream_context_count << 1;
#endif
}

void H2StreamContext::Init(H2Context* conn_ctx, int stream_id) { __builtin_trap() /* STUB: not implemented */; }

H2StreamContext::~H2StreamContext() { __builtin_trap() /* STUB: not implemented */; }

#if defined(BRPC_H2_STREAM_STATE)
void H2StreamContext::SetState(H2StreamState state) { __builtin_trap() /* STUB: not implemented */; }
#endif

bool H2StreamContext::ConsumeWindowSize(int64_t size) { __builtin_trap() /* STUB: not implemented */; }

int H2StreamContext::ConsumeHeaders(butil::IOBufBytesIterator& it) { __builtin_trap() /* STUB: not implemented */; }

const CommonStrings* get_common_strings();

static void PackH2Message(butil::IOBuf* out,
                          butil::IOBuf& headers,
                          butil::IOBuf& trailer_headers,
                          const butil::IOBuf& data,
                          int stream_id,
                          H2Context* conn_ctx) { __builtin_trap() /* STUB: not implemented */; }

H2UnsentRequest* H2UnsentRequest::New(Controller* c) { __builtin_trap() /* STUB: not implemented */; }

void H2UnsentRequest::Destroy() { __builtin_trap() /* STUB: not implemented */; }

struct RemoveRefOnQuit {
    RemoveRefOnQuit(H2UnsentRequest* msg) : _msg(msg) { __builtin_trap() /* STUB: not implemented */; }
    ~RemoveRefOnQuit() { __builtin_trap() /* STUB: not implemented */; }
private:
    DISALLOW_COPY_AND_ASSIGN(RemoveRefOnQuit);
    H2UnsentRequest* _msg;
};

void H2UnsentRequest::DestroyStreamUserData(SocketUniquePtr& sending_sock,
                                            Controller* cntl,
                                            int error_code,
                                            bool /*end_of_rpc*/) { __builtin_trap() /* STUB: not implemented */; }

#if defined(BRPC_PROFILE_H2)
bvar::Adder<int64_t> g_append_request_time;
bvar::PerSecond<bvar::Adder<int64_t> > g_append_request_time_per_second(
    "h2_append_request_second",     &g_append_request_time);
#endif

butil::Status
H2UnsentRequest::AppendAndDestroySelf(butil::IOBuf* out, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

size_t H2UnsentRequest::EstimatedByteSize() { __builtin_trap() /* STUB: not implemented */; }

void H2UnsentRequest::Print(std::ostream& os) const { __builtin_trap() /* STUB: not implemented */; }

H2UnsentResponse::H2UnsentResponse(Controller* c, int stream_id, bool is_grpc)
    : _size(0)
    , _stream_id(stream_id)
    , _http_response(c->release_http_response())
    , _is_grpc(is_grpc) { __builtin_trap() /* STUB: not implemented */; }

H2UnsentResponse* H2UnsentResponse::New(Controller* c, int stream_id, bool is_grpc) { __builtin_trap() /* STUB: not implemented */; }

void H2UnsentResponse::Destroy() { __builtin_trap() /* STUB: not implemented */; }

#if defined(BRPC_PROFILE_H2)
bvar::Adder<int64_t> g_append_response_time;
bvar::PerSecond<bvar::Adder<int64_t> > g_append_response_time_per_second(
    "h2_append_response_second",     &g_append_response_time);
#endif

butil::Status
H2UnsentResponse::AppendAndDestroySelf(butil::IOBuf* out, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

size_t H2UnsentResponse::EstimatedByteSize() { __builtin_trap() /* STUB: not implemented */; }

void H2UnsentResponse::Print(std::ostream& os) const { __builtin_trap() /* STUB: not implemented */; }

void PackH2Request(butil::IOBuf*,
                   SocketMessage** user_message,
                   uint64_t correlation_id,
                   const google::protobuf::MethodDescriptor*,
                   Controller* cntl,
                   const butil::IOBuf&,
                   const Authenticator* auth) { __builtin_trap() /* STUB: not implemented */; }

static bool IsH2SocketValid(Socket* s) { __builtin_trap() /* STUB: not implemented */; }

StreamUserData* H2GlobalStreamCreator::OnCreatingStream(
        SocketUniquePtr* inout, Controller* cntl) { __builtin_trap() /* STUB: not implemented */; }

void H2GlobalStreamCreator::DestroyStreamCreator(Controller* cntl) { __builtin_trap() /* STUB: not implemented */; }

StreamCreator* get_h2_global_stream_creator() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace policy

} // namespace brpc
