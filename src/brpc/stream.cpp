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


#include "brpc/stream.h"

#include <gflags/gflags.h>
#include "butil/time.h"
#include "butil/object_pool.h"
#include "butil/unique_ptr.h"
#include "bthread/unstable.h"
#include "brpc/log.h"
#include "brpc/socket.h"
#include "brpc/controller.h"
#include "brpc/input_messenger.h"
#include "brpc/policy/streaming_rpc_protocol.h"
#include "brpc/policy/baidu_rpc_protocol.h"
#include "brpc/stream_impl.h"


namespace brpc {

DECLARE_bool(usercode_in_pthread);
DECLARE_int64(socket_max_streams_unconsumed_bytes);
DEFINE_uint64(stream_write_max_segment_size, 512 * 1024 * 1024,
              "Stream message exceeding this size will be automatically split into smaller segments");
BRPC_VALIDATE_GFLAG(stream_write_max_segment_size, PositiveInteger);

const static butil::IOBuf *TIMEOUT_TASK = (butil::IOBuf*)-1L;

Stream::Stream() 
    : _host_socket(NULL)
    , _fake_socket_weak_ref(NULL)
    , _connected(false)
    , _closed(false)
    , _error_code(0)
    , _produced(0)
    , _remote_consumed(0)
    , _cur_buf_size(0)
    , _local_consumed(0)
    , _atomic_local_consumed(0)
    , _parse_rpc_response(false)
    , _pending_buf(NULL)
    , _start_idle_timer_us(0)
    , _idle_timer(0)
{ __builtin_trap() /* STUB: not implemented */; }

Stream::~Stream() { __builtin_trap() /* STUB: not implemented */; }

int Stream::Create(const StreamOptions &options, 
                   const StreamSettings *remote_settings,
                   StreamId *id, bool parse_rpc_response) { __builtin_trap() /* STUB: not implemented */; }

void Stream::BeforeRecycle(Socket *) { __builtin_trap() /* STUB: not implemented */; }

ssize_t Stream::CutMessageIntoFileDescriptor(int /*fd*/, 
                                             butil::IOBuf **data_list, 
                                             size_t size) { __builtin_trap() /* STUB: not implemented */; }

void Stream::WriteToHostSocket(butil::IOBuf* b) { __builtin_trap() /* STUB: not implemented */; }

ssize_t Stream::CutMessageIntoSSLChannel(SSL*, butil::IOBuf**, size_t) { __builtin_trap() /* STUB: not implemented */; }

void* Stream::RunOnConnect(void *arg) { __builtin_trap() /* STUB: not implemented */; }

int Stream::Connect(Socket* ptr, const timespec*,
                    int (*on_connect)(int, int, void *), void *data) { __builtin_trap() /* STUB: not implemented */; }

void Stream::SetConnected() { __builtin_trap() /* STUB: not implemented */; }

void Stream::SetConnected(const StreamSettings* remote_settings) { __builtin_trap() /* STUB: not implemented */; }

void Stream::TriggerOnConnectIfNeed() { __builtin_trap() /* STUB: not implemented */; }

int Stream::AppendIfNotFull(const butil::IOBuf &data,
                            const StreamWriteOptions* options) { __builtin_trap() /* STUB: not implemented */; }

void Stream::SetRemoteConsumed(size_t new_remote_consumed) { __builtin_trap() /* STUB: not implemented */; }

void* Stream::RunOnWritable(void* arg) { __builtin_trap() /* STUB: not implemented */; }

int Stream::TriggerOnWritable(bthread_id_t id, void *data, int error_code) { __builtin_trap() /* STUB: not implemented */; }

void OnTimedOut(void *arg) { __builtin_trap() /* STUB: not implemented */; }

void Stream::Wait(void (*on_writable)(StreamId, void*, int), void* arg, 
                  const timespec* due_time, bool new_thread, bthread_id_t *join_id) { __builtin_trap() /* STUB: not implemented */; }

void Stream::Wait(void (*on_writable)(StreamId, void *, int), void *arg,
                  const timespec* due_time) { __builtin_trap() /* STUB: not implemented */; }

void OnWritable(StreamId, void *arg, int error_code) { __builtin_trap() /* STUB: not implemented */; }

int Stream::Wait(const timespec* due_time) { __builtin_trap() /* STUB: not implemented */; }

int Stream::OnReceived(const StreamFrameMeta& fm, butil::IOBuf *buf, Socket* sock) { __builtin_trap() /* STUB: not implemented */; }

class MessageBatcher {
public:
    MessageBatcher(butil::IOBuf* storage[], size_t cap, Stream* s) 
        : _storage(storage)
        , _cap(cap)
        , _size(0)
        , _total_length(0)
        , _s(s)
    { __builtin_trap() /* STUB: not implemented */; }
    ~MessageBatcher() { __builtin_trap() /* STUB: not implemented */; }
    void flush() { __builtin_trap() /* STUB: not implemented */; }
    void push(butil::IOBuf* buf) { __builtin_trap() /* STUB: not implemented */; }
    size_t total_length() const { __builtin_trap() /* STUB: not implemented */; }
private:
    butil::IOBuf** _storage;
    size_t _cap;
    size_t _size;
    size_t _total_length;
    Stream* _s;
};

int Stream::Consume(void *meta, bthread::TaskIterator<butil::IOBuf*>& iter) { __builtin_trap() /* STUB: not implemented */; }

void Stream::SendFeedback(int64_t _consumed_bytes) { __builtin_trap() /* STUB: not implemented */; }

int Stream::SetHostSocket(Socket *host_socket) { __builtin_trap() /* STUB: not implemented */; }

void Stream::FillSettings(StreamSettings *settings) { __builtin_trap() /* STUB: not implemented */; }

void OnIdleTimeout(void *arg) { __builtin_trap() /* STUB: not implemented */; }

void Stream::StartIdleTimer() { __builtin_trap() /* STUB: not implemented */; }

void Stream::StopIdleTimer() { __builtin_trap() /* STUB: not implemented */; }

void Stream::Close(int error_code, const char* reason_fmt, ...) { __builtin_trap() /* STUB: not implemented */; }

int Stream::SetFailed(StreamId id, int error_code, const char* reason_fmt, ...) { __builtin_trap() /* STUB: not implemented */; }

int Stream::SetFailed(const StreamIds& ids, int error_code, const char* reason_fmt, ...) { __builtin_trap() /* STUB: not implemented */; }

void Stream::HandleRpcResponse(butil::IOBuf* response_buffer) { __builtin_trap() /* STUB: not implemented */; }

int StreamWrite(StreamId stream_id, const butil::IOBuf &message,
                const StreamWriteOptions* options) { __builtin_trap() /* STUB: not implemented */; }

void StreamWait(StreamId stream_id, const timespec *due_time,
                void (*on_writable)(StreamId, void*, int), void *arg) { __builtin_trap() /* STUB: not implemented */; }

int StreamWait(StreamId stream_id, const timespec* due_time) { __builtin_trap() /* STUB: not implemented */; }

int StreamClose(StreamId stream_id) { __builtin_trap() /* STUB: not implemented */; }

int StreamCreate(StreamId *request_stream, Controller &cntl,
                 const StreamOptions* options) { __builtin_trap() /* STUB: not implemented */; }

int StreamCreate(StreamIds& request_streams, int request_stream_size, Controller & cntl,
                 const StreamOptions* options) { __builtin_trap() /* STUB: not implemented */; }

int StreamAccept(StreamId* response_stream, Controller &cntl,
                 const StreamOptions* options) { __builtin_trap() /* STUB: not implemented */; }

int StreamAccept(StreamIds& response_streams, Controller& cntl,
                 const StreamOptions* options) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
