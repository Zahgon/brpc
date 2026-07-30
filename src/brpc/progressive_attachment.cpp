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


#include "butil/logging.h"
#include "bthread/bthread.h"   // INVALID_BTHREAD_ID before bthread r32748
#include "brpc/progressive_attachment.h"
#include "brpc/socket.h"
#include "brpc/errno.pb.h"


namespace brpc {

// defined in socket.cpp
DECLARE_int64(socket_max_unwritten_bytes);

const int ProgressiveAttachment::RPC_RUNNING = 0;
const int ProgressiveAttachment::RPC_SUCCEED = 1;
const int ProgressiveAttachment::RPC_FAILED = 2;

ProgressiveAttachment::ProgressiveAttachment(SocketUniquePtr& movable_httpsock,
                                             bool before_http_1_1)
    : _before_http_1_1(before_http_1_1)
    , _pause_from_mark_rpc_as_done(false)
    , _rpc_state(RPC_RUNNING)
    , _notify_id(INVALID_BTHREAD_ID) { __builtin_trap() /* STUB: not implemented */; }

ProgressiveAttachment::~ProgressiveAttachment() { __builtin_trap() /* STUB: not implemented */; }

static char s_hex_map[] = { '0', '1', '2', '3', '4', '5', '6', '7', '8',
                            '9', 'A', 'B', 'C', 'D', 'E', 'F' };
inline char ToHex(uint32_t size/*0-15*/) { __builtin_trap() /* STUB: not implemented */; }

inline void AppendChunkHead(butil::IOBuf* buf, uint32_t size) { __builtin_trap() /* STUB: not implemented */; }

inline void AppendAsChunk(butil::IOBuf* chunk_buf, const butil::IOBuf& data,
                          bool before_http_1_1) { __builtin_trap() /* STUB: not implemented */; }

inline void AppendAsChunk(butil::IOBuf* chunk_buf, const void* data,
                          size_t length, bool before_http_1_1) { __builtin_trap() /* STUB: not implemented */; }

int ProgressiveAttachment::Write(const butil::IOBuf& data) { __builtin_trap() /* STUB: not implemented */; }

int ProgressiveAttachment::Write(const void* data, size_t n) { __builtin_trap() /* STUB: not implemented */; }

void ProgressiveAttachment::MarkRPCAsDone(bool rpc_failed) { __builtin_trap() /* STUB: not implemented */; }

butil::EndPoint ProgressiveAttachment::remote_side() const { __builtin_trap() /* STUB: not implemented */; }

butil::EndPoint ProgressiveAttachment::local_side() const { __builtin_trap() /* STUB: not implemented */; }

static int RunOnFailed(bthread_id_t id, void* data, int) { __builtin_trap() /* STUB: not implemented */; }

void ProgressiveAttachment::NotifyOnStopped(google::protobuf::Closure* done) { __builtin_trap() /* STUB: not implemented */; }
    
} // namespace brpc
