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


#include <openssl/hmac.h> // HMAC_CTX_init
#include <google/protobuf/io/zero_copy_stream_impl_lite.h>
#include "butil/scoped_lock.h"
#include "butil/fast_rand.h"
#include "butil/sys_byteorder.h"
#include "brpc/log.h"
#include "brpc/server.h"
#include "brpc/details/controller_private_accessor.h"
#include "brpc/details/server_private_accessor.h"
#include "brpc/span.h"
#include "brpc/policy/dh.h"
#include "brpc/policy/rtmp_protocol.h"

// For printing logs with useful prefixes.
#define RTMP_LOG(level, socket, mh)                                     \
    LOG(level) << (socket)->remote_side() << '[' << (mh).stream_id << "] "
#define RTMP_ERROR(socket, mh) RTMP_LOG(ERROR, (socket), (mh))
#define RTMP_WARNING(socket, mh) RTMP_LOG(WARNING, (socket), (mh))

// Older openssl does not have EVP_sha256. To make the code always compile,
// we mark the symbol as weak. If the runtime does not have the function,
// handshaking will fallback to the simple one.
extern "C" {
const EVP_MD* BAIDU_WEAK EVP_sha256(void);
}


namespace brpc {

DECLARE_int64(socket_max_unwritten_bytes);
DECLARE_bool(use_normal_stack_for_keepwrite);

DEFINE_int32(rtmp_server_chunk_size, 60000,
             "Value of SetChunkSize sent to client before responding connect.");
DEFINE_int32(rtmp_server_window_ack_size, 2500000,
             "Value of WindowAckSize sent to client before responding connect.");

DEFINE_bool(rtmp_client_use_simple_handshake, true,
            "Use simple handshaking(the one in RTMP spec) to create client "
            "connections, false to use adobe proprietary handshake which "
            "consumes more CPU");
DEFINE_string(user_defined_data_message, "", 
            "extra name that user can specify in Data Message of RTMP, handled by OnMetaData");

namespace policy {

// Used in rtmp.cpp, don't be static
int WriteWithoutOvercrowded(Socket* s, SocketMessagePtr<>& msg) { __builtin_trap() /* STUB: not implemented */; }

const char* messagetype2str(RtmpMessageType t) { __builtin_trap() /* STUB: not implemented */; }

const char* messagetype2str(uint8_t t) { __builtin_trap() /* STUB: not implemented */; }

// Unchangable constants required by RTMP
static const uint32_t RTMP_INITIAL_CHUNK_SIZE = 128;
static const uint8_t RTMP_DEFAULT_VERSION = 3;
static const size_t RTMP_HANDSHAKE_SIZE0 = 1;
static const size_t RTMP_HANDSHAKE_SIZE1 = 1536;
static const size_t RTMP_HANDSHAKE_SIZE2 = RTMP_HANDSHAKE_SIZE1;
static const char* const SIMPLIFIED_RTMP_MAGIC_NUMBER = "BDMS";
static const size_t MAGIC_NUMBER_SIZE = 4; /* magic number */

// ========== The handshaking described in RTMP spec ==========

// The random data for handshaking
static butil::IOBuf* s_rtmp_handshake_server_random = NULL;
static pthread_once_t s_sr_once = PTHREAD_ONCE_INIT;
static void InitRtmpHandshakeServerRandom() { __builtin_trap() /* STUB: not implemented */; }
static const butil::IOBuf& GetRtmpHandshakeServerRandom() { __builtin_trap() /* STUB: not implemented */; }

static butil::IOBuf* s_rtmp_handshake_client_random = NULL;
static pthread_once_t s_cr_once = PTHREAD_ONCE_INIT;
static void InitRtmpHandshakeClientRandom() { __builtin_trap() /* STUB: not implemented */; }
static const butil::IOBuf& GetRtmpHandshakeClientRandom() { __builtin_trap() /* STUB: not implemented */; }

// For timestamps in simple handshaking.
static uint32_t GetRtmpTimestamp() { __builtin_trap() /* STUB: not implemented */; }

// ========== Proprietary handshaking used by Adobe =========
namespace adobe_hs {

// Modified from code in SRS2 (src/protocol/srs_rtmp_handshake.cpp:94)
int openssl_HMACsha256(const void* key, int key_size,
                       const void* data, int data_size, void* digest) { __builtin_trap() /* STUB: not implemented */; }

// 68bytes FMS key for signing the sever packets.
static const uint8_t GenuineFMSKey[] = {
    0x47, 0x65, 0x6e, 0x75, 0x69, 0x6e, 0x65, 0x20,
    0x41, 0x64, 0x6f, 0x62, 0x65, 0x20, 0x46, 0x6c,
    0x61, 0x73, 0x68, 0x20, 0x4d, 0x65, 0x64, 0x69,
    0x61, 0x20, 0x53, 0x65, 0x72, 0x76, 0x65, 0x72,
    0x20, 0x30, 0x30, 0x31, // Genuine Adobe Flash Media Server 001
    0xf0, 0xee, 0xc2, 0x4a, 0x80, 0x68, 0xbe, 0xe8,
    0x2e, 0x00, 0xd0, 0xd1, 0x02, 0x9e, 0x7e, 0x57,
    0x6e, 0xec, 0x5d, 0x2d, 0x29, 0x80, 0x6f, 0xab,
    0x93, 0xb8, 0xe6, 0x36, 0xcf, 0xeb, 0x31, 0xae
}; // 68
    
// 62bytes FlashPlayer key for signing the client packets.
static const uint8_t GenuineFPKey[] = {
    0x47, 0x65, 0x6E, 0x75, 0x69, 0x6E, 0x65, 0x20,
    0x41, 0x64, 0x6F, 0x62, 0x65, 0x20, 0x46, 0x6C,
    0x61, 0x73, 0x68, 0x20, 0x50, 0x6C, 0x61, 0x79,
    0x65, 0x72, 0x20, 0x30, 0x30, 0x31, // Genuine Adobe Flash Player 001
    0xF0, 0xEE, 0xC2, 0x4A, 0x80, 0x68, 0xBE, 0xE8,
    0x2E, 0x00, 0xD0, 0xD1, 0x02, 0x9E, 0x7E, 0x57,
    0x6E, 0xEC, 0x5D, 0x2D, 0x29, 0x80, 0x6F, 0xAB,
    0x93, 0xB8, 0xE6, 0x36, 0xCF, 0xEB, 0x31, 0xAE
}; // 62

static const uint32_t FP_VERSION = 0x80000702;
static const uint32_t FMS_VERSION = 0x01000504;

// A structure inside C1 or S1
class KeyBlock {
public:
    static const int SIZE = 764;
    static const int KEY_SIZE = 128;

    void Generate();
    void Load(const void* buf); // `buf' must be at least SIZE bytes
    void Save(void* buf) const; // ^

    const void* random0() const { __builtin_trap() /* STUB: not implemented */; }
    int random0_size() const { __builtin_trap() /* STUB: not implemented */; }
    const void* random1() const { __builtin_trap() /* STUB: not implemented */; }
    int random1_size() const { __builtin_trap() /* STUB: not implemented */; }
    const void* key() const { __builtin_trap() /* STUB: not implemented */; }
    void* key() { __builtin_trap() /* STUB: not implemented */; }

private:
    uint32_t _offset;
    uint32_t _offset_data;
    char _buf[SIZE - 4];
};

// A structure inside C1 or S1
class DigestBlock {
public:
    static const int SIZE = 764;
    static const int DIGEST_SIZE = 32;

    void Generate();
    void Load(const void* buf); // `buf' must be at least SIZE bytes
    void Save(void* buf) const; // ^
    // `buf' must be at least SIZE - DIGEST_SIZE bytes
    void SaveWithoutDigest(void* buf) const;

    const void* random0() const { __builtin_trap() /* STUB: not implemented */; }
    int random0_size() const { __builtin_trap() /* STUB: not implemented */; }
    const void* random1() const { __builtin_trap() /* STUB: not implemented */; }
    int random1_size() const { __builtin_trap() /* STUB: not implemented */; }
    const void* digest() const { __builtin_trap() /* STUB: not implemented */; }
    void* digest() { __builtin_trap() /* STUB: not implemented */; }

private:
    uint32_t _offset;
    uint32_t _offset_data;
    char _buf[SIZE - 4];
};

enum C1S1Schema { INVALID_SCHEMA, SCHEMA0, SCHEMA1 };

// Common part of C1 and S1.
class C1S1Base {
public:
    static const int SIZE = 1536;
    C1S1Base() : _schema(INVALID_SCHEMA) { __builtin_trap() /* STUB: not implemented */; }
    bool Save(void* buf) const;
    C1S1Schema schema() const { __builtin_trap() /* STUB: not implemented */; }
protected:
    bool ComputeDigestBase(const void* key, int key_size, void* digest) const;
    C1S1Schema _schema;
public:
    uint32_t time;
    uint32_t version;
    KeyBlock key_blk;
    DigestBlock digest_blk;
};
    
class C1 : public C1S1Base {
public:
    bool Generate(C1S1Schema schema);
    bool Load(const void* buf);
protected:
    bool ComputeDigest(void* digest) const
    { __builtin_trap() /* STUB: not implemented */; }
};

class S1 : public C1S1Base {
public:
    bool Generate(const C1&);
    bool Load(const void* buf, C1S1Schema schema);
protected:
    bool ComputeDigest(void* digest) const
    { __builtin_trap() /* STUB: not implemented */; }
};

// The common part of C2 and S2.
class C2S2Base {
public:
    static const int SIZE = 1536;
    static const int DIGEST_SIZE = 32;
    bool Generate(const void* key, int key_size, const void* c1s1_digest);
    bool Load(const void* key, int key_size,
              const void* c1s1_digest, const void* buf);
    void Save(void* buf) const;
private:
    bool ComputeDigest(const void* key, int key_size,
                       const void* c1s1_digest, void* digest) const;
public:
    char random[SIZE - DIGEST_SIZE];
    char digest[DIGEST_SIZE];
};

class C2 : public C2S2Base {
public:
    bool Generate(const void* s1_digest)
    { __builtin_trap() /* STUB: not implemented */; }
    bool Load(const void* s1_digest, const void* buf)
    { __builtin_trap() /* STUB: not implemented */; }
};

class S2 : public C2S2Base {
public:
    bool Generate(const void* c1_digest)
    { __builtin_trap() /* STUB: not implemented */; }
    bool Load(const void* c1_digest, const void* buf)
    { __builtin_trap() /* STUB: not implemented */; }
};

// ===== impl. =====
void KeyBlock::Generate() { __builtin_trap() /* STUB: not implemented */; }

void KeyBlock::Load(const void* buf) { __builtin_trap() /* STUB: not implemented */; }

void KeyBlock::Save(void* buf) const { __builtin_trap() /* STUB: not implemented */; }

void DigestBlock::Generate() { __builtin_trap() /* STUB: not implemented */; }

void DigestBlock::Load(const void* buf) { __builtin_trap() /* STUB: not implemented */; }

void DigestBlock::Save(void* buf) const { __builtin_trap() /* STUB: not implemented */; }

void DigestBlock::SaveWithoutDigest(void* buf) const { __builtin_trap() /* STUB: not implemented */; }

bool C1S1Base::Save(void* buf) const { __builtin_trap() /* STUB: not implemented */; }

bool C1S1Base::ComputeDigestBase(const void* key, int key_size,
                                 void* digest) const { __builtin_trap() /* STUB: not implemented */; }

bool C1::Generate(C1S1Schema schema) { __builtin_trap() /* STUB: not implemented */; }

bool C1::Load(const void* buf) { __builtin_trap() /* STUB: not implemented */; }

bool S1::Generate(const C1& c1) { __builtin_trap() /* STUB: not implemented */; }

bool S1::Load(const void* buf, C1S1Schema schema) { __builtin_trap() /* STUB: not implemented */; }

bool C2S2Base::ComputeDigest(const void* key, int key_size,
                             const void* c1s1_digest, void* digest) const { __builtin_trap() /* STUB: not implemented */; }

bool C2S2Base::Generate(const void* key, int key_size,
                        const void* c1s1_digest) { __builtin_trap() /* STUB: not implemented */; }

bool C2S2Base::Load(const void* key, int key_size, const void* c1s1_digest,
                    const void* buf) { __builtin_trap() /* STUB: not implemented */; }

void C2S2Base::Save(void* buf) const { __builtin_trap() /* STUB: not implemented */; }

} // namespace adobe_hs

// Get size of the basic header according to chunk stream id.
inline size_t GetBasicHeaderLength(uint32_t cs_id) { __builtin_trap() /* STUB: not implemented */; }

// Write a basic header into buf and forward the buf.
static void
WriteBasicHeader(char** buf, RtmpChunkType chunk_type, uint32_t cs_id) { __builtin_trap() /* STUB: not implemented */; }

// Write all data in *buf into fd.
// Returns 0 on success, -1 otherwise.
// Writing *all* is possible because we only call this fn during handshaking
// and connecting, the data in total is generally less than socket buffer.
static int WriteAll(int fd, butil::IOBuf* buf) { __builtin_trap() /* STUB: not implemented */; }

// Send C0 C1 to the socket.
// Used in rtmp.cpp
int SendC0C1(int fd, bool* is_simple_handshake) { __builtin_trap() /* STUB: not implemented */; }

const char* RtmpContext::state2str(State s) { __builtin_trap() /* STUB: not implemented */; }

void RtmpContext::SetState(const butil::EndPoint& remote_side, State new_state) { __builtin_trap() /* STUB: not implemented */; }

RtmpUnsentMessage* MakeUnsentControlMessage(
    uint8_t message_type, uint32_t chunk_stream_id,
    const void* data, size_t n) { __builtin_trap() /* STUB: not implemented */; }

RtmpUnsentMessage* MakeUnsentControlMessage(
    uint8_t message_type, const void* data, size_t n) { __builtin_trap() /* STUB: not implemented */; }

RtmpUnsentMessage* MakeUnsentControlMessage(
    uint8_t message_type, uint32_t chunk_stream_id, const butil::IOBuf& body) { __builtin_trap() /* STUB: not implemented */; }

RtmpUnsentMessage* MakeUnsentControlMessage(
    uint8_t message_type, const butil::IOBuf& body) { __builtin_trap() /* STUB: not implemented */; }

RtmpContext::RtmpContext(const RtmpClientOptions* copt, const Server* server)
    : _state(RtmpContext::STATE_UNINITIALIZED)
    , _s1_digest(NULL)
    , _chunk_size_out(RTMP_INITIAL_CHUNK_SIZE)
    , _chunk_size_in(RTMP_INITIAL_CHUNK_SIZE)
    , _window_ack_size(RTMP_DEFAULT_WINDOW_ACK_SIZE)
    , _nonack_bytes(0)
    , _received_bytes(0)
    , _cs_id_allocator(RTMP_CONTROL_CHUNK_STREAM_ID + 1)
    , _ms_id_allocator(RTMP_CONTROL_MESSAGE_STREAM_ID + 1)
    , _client_options(copt)
    , _on_connect(NULL)
    , _on_connect_arg(NULL)
    , _only_check_simple_s0s1(false)
    , _create_stream_with_play_or_publish(false)
    , _server(server)
    , _service(NULL)
    , _trans_id_allocator(2)
    , _simplified_rtmp(false) { __builtin_trap() /* STUB: not implemented */; }
    
RtmpContext::~RtmpContext() { __builtin_trap() /* STUB: not implemented */; }

void RtmpContext::Destroy() { __builtin_trap() /* STUB: not implemented */; }

butil::Status
RtmpUnsentMessage::AppendAndDestroySelf(butil::IOBuf* out, Socket* s) { __builtin_trap() /* STUB: not implemented */; }

RtmpContext::SubChunkArray::SubChunkArray() { __builtin_trap() /* STUB: not implemented */; }

RtmpContext::SubChunkArray::~SubChunkArray() { __builtin_trap() /* STUB: not implemented */; }

RtmpChunkStream* RtmpContext::GetChunkStream(uint32_t cs_id) { __builtin_trap() /* STUB: not implemented */; }

void RtmpContext::ClearChunkStream(uint32_t cs_id) { __builtin_trap() /* STUB: not implemented */; }

void RtmpContext::AllocateChunkStreamId(uint32_t* chunk_stream_id) { __builtin_trap() /* STUB: not implemented */; }

void RtmpContext::DeallocateChunkStreamId(uint32_t chunk_stream_id) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpContext::AllocateMessageStreamId(uint32_t* stream_id) { __builtin_trap() /* STUB: not implemented */; }

void RtmpContext::DeallocateMessageStreamId(uint32_t stream_id) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpContext::FindMessageStream(
    uint32_t stream_id, butil::intrusive_ptr<RtmpStreamBase>* stream) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpContext::AddClientStream(RtmpStreamBase* stream) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpContext::AddServerStream(RtmpStreamBase* stream) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpContext::RemoveMessageStream(RtmpStreamBase* stream) { __builtin_trap() /* STUB: not implemented */; }

// The transactionID is for createStream and RPC-call in RTMP which is
// infrequent in most cases, thus we just use a map protected with a mutex
// to allocate the id. To lower the possibility of ABA issues, we increase
// transaction id on each allocation. To jump over crowded area fastly, we
// double the increment of `_trans_id_allocator' on each try.
bool RtmpContext::AddTransaction(uint32_t* out_transaction_id,
                                 RtmpTransactionHandler* handler) { __builtin_trap() /* STUB: not implemented */; }

RtmpTransactionHandler*
RtmpContext::RemoveTransaction(uint32_t transaction_id) { __builtin_trap() /* STUB: not implemented */; }

int RtmpContext::SendConnectRequest(const butil::EndPoint& remote_side, int fd, bool simplified_rtmp) { __builtin_trap() /* STUB: not implemented */; }

ParseResult RtmpContext::Feed(butil::IOBuf* source, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

ParseResult RtmpContext::WaitForC0C1orSimpleRtmp(butil::IOBuf* source, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }
    
ParseResult RtmpContext::WaitForC2(butil::IOBuf* source, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

ParseResult RtmpContext::WaitForS0S1(butil::IOBuf* source, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }
    
ParseResult RtmpContext::WaitForS2(butil::IOBuf* source, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

ParseResult RtmpContext::OnChunks(butil::IOBuf* source, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

static int SendAck(Socket* socket, uint64_t received_bytes) { __builtin_trap() /* STUB: not implemented */; }

void RtmpContext::AddReceivedBytes(Socket* socket, uint32_t sz) { __builtin_trap() /* STUB: not implemented */; }

// ============ RtmpChunkStream ==============

RtmpChunkStream::RtmpChunkStream(RtmpContext* conn_ctx, uint32_t cs_id)
    : _conn_ctx(conn_ctx)
    , _cs_id(cs_id) { __builtin_trap() /* STUB: not implemented */; }

RtmpChunkStream::ReadParams::ReadParams() 
    : last_has_extended_ts(false)
    , first_chunk_of_message(true)
    , last_timestamp_delta(0)
    , left_message_length(0) { __builtin_trap() /* STUB: not implemented */; }

RtmpChunkStream::WriteParams::WriteParams() 
    : last_has_extended_ts(false)
    , last_timestamp_delta(0) { __builtin_trap() /* STUB: not implemented */; }

MethodStatus* g_client_msg_status = NULL;
static pthread_once_t g_client_msg_status_once = PTHREAD_ONCE_INIT;
static void InitClientMessageStatus() { __builtin_trap() /* STUB: not implemented */; }

MethodStatus* g_server_msg_status = NULL;
static pthread_once_t g_server_msg_status_once = PTHREAD_ONCE_INIT;
static void InitServerMessageStatus() { __builtin_trap() /* STUB: not implemented */; }

struct ChunkStatus {
    bvar::Adder<int64_t> count;
    bvar::PerSecond<bvar::Adder<int64_t> > second;
    ChunkStatus() : second("rtmp_chunk_in_second", &count) { __builtin_trap() /* STUB: not implemented */; }
};
inline void AddChunk() { __builtin_trap() /* STUB: not implemented */; }

ParseResult RtmpChunkStream::Feed(const RtmpBasicHeader& bh,
                                  butil::IOBuf* source, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

int RtmpChunkStream::SerializeMessage(butil::IOBuf* buf,
                                      const RtmpMessageHeader& mh,
                                      butil::IOBuf* body) { __builtin_trap() /* STUB: not implemented */; }

static const RtmpChunkStream::MessageHandler s_msg_handlers[] = {
    &RtmpChunkStream::OnSetChunkSize, // 1
    &RtmpChunkStream::OnAbortMessage, // 2
    &RtmpChunkStream::OnAck,          // 3
    &RtmpChunkStream::OnUserControlMessage, // 4
    &RtmpChunkStream::OnWindowAckSize,// 5
    &RtmpChunkStream::OnSetPeerBandwidth, // 6
    NULL, //7
    &RtmpChunkStream::OnAudioMessage, // 8
    &RtmpChunkStream::OnVideoMessage, // 9
    NULL, // 10
    NULL, // 11
    NULL, // 12
    NULL, // 13
    NULL, // 14
    &RtmpChunkStream::OnDataMessageAMF3, // 15
    &RtmpChunkStream::OnSharedObjectMessageAMF3, // 16
    &RtmpChunkStream::OnCommandMessageAMF3, // 17
    &RtmpChunkStream::OnDataMessageAMF0, // 18
    &RtmpChunkStream::OnSharedObjectMessageAMF0, // 19
    &RtmpChunkStream::OnCommandMessageAMF0, // 20
    NULL, // 21
    &RtmpChunkStream::OnAggregateMessage, // 22
};

typedef butil::FlatMap<std::string, RtmpChunkStream::CommandHandler> CommandHandlerMap;
static CommandHandlerMap* s_cmd_handlers = NULL;
static pthread_once_t s_cmd_handlers_init_once = PTHREAD_ONCE_INIT;
static void InitCommandHandlers() { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnMessage(const RtmpBasicHeader& bh,
                                const RtmpMessageHeader& mh,
                                butil::IOBuf* msg_body,
                                Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnSetChunkSize(
    const RtmpMessageHeader& mh, butil::IOBuf* msg_body, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnAbortMessage(
    const RtmpMessageHeader& mh, butil::IOBuf* msg_body, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnAck(
    const RtmpMessageHeader& mh, butil::IOBuf* msg_body, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnWindowAckSize(
    const RtmpMessageHeader& mh, butil::IOBuf* msg_body, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnSetPeerBandwidth(
    const RtmpMessageHeader& mh, butil::IOBuf* msg_body, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnUserControlMessage(
    const RtmpMessageHeader& mh, butil::IOBuf* msg_body, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnStreamBegin(const RtmpMessageHeader& mh,
                                    const butil::StringPiece& event_data,
                                    Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnStreamEOF(const RtmpMessageHeader& mh,
                                  const butil::StringPiece& event_data,
                                  Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnStreamDry(const RtmpMessageHeader& mh,
                                  const butil::StringPiece& event_data,
                                  Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnStreamIsRecorded(const RtmpMessageHeader& mh,
                                         const butil::StringPiece& event_data,
                                         Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnSetBufferLength(const RtmpMessageHeader& mh,
                                        const butil::StringPiece& event_data,
                                        Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnPingRequest(const RtmpMessageHeader& mh,
                                    const butil::StringPiece& event_data,
                                    Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnPingResponse(const RtmpMessageHeader& mh,
                                     const butil::StringPiece& event_data,
                                     Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnBufferEmpty(const RtmpMessageHeader& mh,
                                    const butil::StringPiece& event_data,
                                    Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnBufferReady(const RtmpMessageHeader& mh,
                                    const butil::StringPiece& event_data,
                                    Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnAudioMessage(
    const RtmpMessageHeader& mh, butil::IOBuf* msg_body, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnVideoMessage(
    const RtmpMessageHeader& mh, butil::IOBuf* msg_body, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnDataMessageAMF0(
    const RtmpMessageHeader& mh, butil::IOBuf* msg_body, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnSharedObjectMessageAMF0(
    const RtmpMessageHeader&, butil::IOBuf*, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnCommandMessageAMF0(
    const RtmpMessageHeader& mh, butil::IOBuf* msg_body, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnDataMessageAMF3(
    const RtmpMessageHeader& mh, butil::IOBuf* msg_body, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnSharedObjectMessageAMF3(
    const RtmpMessageHeader&, butil::IOBuf*, Socket*) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnCommandMessageAMF3(
    const RtmpMessageHeader& mh, butil::IOBuf* msg_body, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnAggregateMessage(
    const RtmpMessageHeader&, butil::IOBuf*, Socket*) { __builtin_trap() /* STUB: not implemented */; }

// // Setup necessary fields in the controller.
// static void SetupRtmpServerController(Controller* cntl,
//                                       const Server* server,
//                                       const Socket* socket) {
//     ControllerPrivateAccessor accessor(cntl);
//     ServerPrivateAccessor server_accessor(server);
//     const bool security_mode = server->options().security_mode() &&
//         socket->user() == server_accessor.acceptor();
//     accessor.set_server(server)
//         .set_security_mode(security_mode)
//         .set_peer_id(socket->id())
//         .set_remote_side(socket->remote_side())
//         .set_local_side(socket->local_side())
//         .set_auth_context(socket->auth_context())
//         .set_request_protocol(PROTOCOL_RTMP);
// }

bool RtmpChunkStream::OnConnect(const RtmpMessageHeader& mh,
                                AMFInputStream* istream,
                                Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnBWDone(const RtmpMessageHeader& mh,
                               AMFInputStream*,
                               Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

void RtmpContext::OnConnected(int error_code) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnResult(const RtmpMessageHeader& mh,
                               AMFInputStream* istream, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnError(const RtmpMessageHeader& mh,
                              AMFInputStream* istream,
                              Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnStatus(const RtmpMessageHeader& mh,
                               AMFInputStream* istream,
                               Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnCreateStream(const RtmpMessageHeader& mh,
                                     AMFInputStream* istream,
                                     Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

class OnPlayContinuation : public google::protobuf::Closure {
public:
    void Run();
public:
    butil::Status status;
    butil::intrusive_ptr<RtmpServerStream> player_stream;
};

void OnPlayContinuation::Run() { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnPlay(const RtmpMessageHeader& mh,
                             AMFInputStream* istream,
                             Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnPlay2(const RtmpMessageHeader& mh,
                              AMFInputStream* istream,
                              Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnDeleteStream(const RtmpMessageHeader& mh,
                                     AMFInputStream* istream,
                                     Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnCloseStream(const RtmpMessageHeader& mh,
                                    AMFInputStream* istream,
                                    Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

class OnPublishContinuation : public google::protobuf::Closure {
public:
    void Run();
public:
    butil::Status status;
    std::string publish_name;
    butil::intrusive_ptr<RtmpServerStream> publish_stream;
};

void OnPublishContinuation::Run() { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnPublish(const RtmpMessageHeader& mh,
                                AMFInputStream* istream,
                                Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

static bool SendFMLEStartResponse(Socket* sock, double transaction_id) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnReleaseStream(
    const RtmpMessageHeader& mh, AMFInputStream* istream, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnFCPublish(
    const RtmpMessageHeader& mh, AMFInputStream* istream, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnFCUnpublish(
    const RtmpMessageHeader& mh, AMFInputStream* istream, Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnGetStreamLength(
    const RtmpMessageHeader&, AMFInputStream*, Socket*) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnCheckBW(
    const RtmpMessageHeader&, AMFInputStream*, Socket*) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnSeek(const RtmpMessageHeader& mh,
                             AMFInputStream* istream,
                             Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

bool RtmpChunkStream::OnPause(const RtmpMessageHeader& mh,
                              AMFInputStream* istream,
                              Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

// ============== protocol handlers =============

inline ParseResult IsPossiblyRtmp(const butil::IOBuf* source) { __builtin_trap() /* STUB: not implemented */; }

ParseResult ParseRtmpMessage(butil::IOBuf* source, Socket *socket, bool read_eof,
                             const void* arg) { __builtin_trap() /* STUB: not implemented */; }

void ProcessRtmpMessage(InputMessageBase*) { __builtin_trap() /* STUB: not implemented */; }

class OnServerStreamCreated : public RtmpTransactionHandler {
public:
    OnServerStreamCreated(RtmpClientStream* stream, CallId call_id);
    void Run(bool error, const RtmpMessageHeader& mh,
             AMFInputStream* istream, Socket* socket);
    void Cancel();
private:
    butil::intrusive_ptr<RtmpClientStream> _stream;
    CallId _call_id;
};

OnServerStreamCreated::OnServerStreamCreated(
    RtmpClientStream* stream, CallId call_id)
    : _stream(stream), _call_id(call_id) { __builtin_trap() /* STUB: not implemented */; }

void OnServerStreamCreated::Run(bool error,
                                const RtmpMessageHeader&,
                                AMFInputStream* istream,
                                Socket* socket) { __builtin_trap() /* STUB: not implemented */; }

void OnServerStreamCreated::Cancel() { __builtin_trap() /* STUB: not implemented */; }

butil::Status
RtmpCreateStreamMessage::AppendAndDestroySelf(butil::IOBuf* out, Socket* s) { __builtin_trap() /* STUB: not implemented */; }

void PackRtmpRequest(butil::IOBuf* /*buf*/,
                     SocketMessage** user_message,
                     uint64_t /*correlation_id*/,
                     const google::protobuf::MethodDescriptor* /*NULL*/,
                     Controller* cntl,
                     const butil::IOBuf& /*request*/,
                     const Authenticator*) { __builtin_trap() /* STUB: not implemented */; }

void SerializeRtmpRequest(butil::IOBuf* /*buf*/,
                          Controller* /*cntl*/,
                          const google::protobuf::Message* /*NULL*/) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace policy
} // namespace brpc


#undef RTMP_LOG
#undef RTMP_ERROR
#undef RTMP_WARNING
