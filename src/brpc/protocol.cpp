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


// Since kDefaultTotalBytesLimit is private, we need some hacks to get the limit.
// Works for pb 2.4, 2.6, 3.0
#include "google/protobuf/stubs/common.h"
#if GOOGLE_PROTOBUF_VERSION < 4022000
#define private public
#include <google/protobuf/io/coded_stream.h>
const int PB_TOTAL_BYETS_LIMITS_RAW =
    google::protobuf::io::CodedInputStream::kDefaultTotalBytesLimit;
const uint64_t PB_TOTAL_BYETS_LIMITS =
    PB_TOTAL_BYETS_LIMITS_RAW < 0 ? (uint64_t)-1LL : PB_TOTAL_BYETS_LIMITS_RAW;
#undef private
#else
#include <google/protobuf/io/coded_stream.h>
const int PB_TOTAL_BYETS_LIMITS_RAW = INT_MAX;
const uint64_t PB_TOTAL_BYETS_LIMITS =
    PB_TOTAL_BYETS_LIMITS_RAW < 0 ? (uint64_t)-1LL : PB_TOTAL_BYETS_LIMITS_RAW;
#endif

#include <google/protobuf/io/zero_copy_stream_impl_lite.h>
#include <google/protobuf/text_format.h>
#include <gflags/gflags.h>
#include "butil/logging.h"
#include "butil/memory/singleton_on_pthread_once.h"
#include "brpc/protocol.h"
#include "brpc/controller.h"
#include "brpc/compress.h"
#include "brpc/global.h"
#include "brpc/serialized_request.h"
#include "brpc/input_messenger.h"


namespace brpc {

DEFINE_uint64(max_body_size, 64 * 1024 * 1024,
              "Maximum size of a single message body in all protocols");

DEFINE_bool(log_error_text, false,
            "Print Controller.ErrorText() when server is about to"
            " respond a failed RPC");
BRPC_VALIDATE_GFLAG(log_error_text, PassValidate);

// Not using ProtocolType_MAX as the boundary because others may define new
// protocols outside brpc.
const size_t MAX_PROTOCOL_SIZE = 128;
struct ProtocolEntry {
    butil::atomic<bool> valid;
    Protocol protocol;
    
    ProtocolEntry() : valid(false) { __builtin_trap() /* STUB: not implemented */; }
};
struct ProtocolMap {
    ProtocolEntry entries[MAX_PROTOCOL_SIZE];
};
inline ProtocolEntry* get_protocol_map() { __builtin_trap() /* STUB: not implemented */; }
static pthread_mutex_t s_protocol_map_mutex = PTHREAD_MUTEX_INITIALIZER;

int RegisterProtocol(ProtocolType type, const Protocol& protocol) { __builtin_trap() /* STUB: not implemented */; }

// Called frequently, must be fast.
const Protocol* FindProtocol(ProtocolType type) { __builtin_trap() /* STUB: not implemented */; }

void ListProtocols(std::vector<Protocol>* vec) { __builtin_trap() /* STUB: not implemented */; }

void ListProtocols(std::vector<std::pair<ProtocolType, Protocol> >* vec) { __builtin_trap() /* STUB: not implemented */; }

void SerializeRequestDefault(butil::IOBuf* buf, Controller* cntl,
                             const google::protobuf::Message* request) { __builtin_trap() /* STUB: not implemented */; }

// ======================================================

inline bool CompareStringPieceWithoutCase(
        const butil::StringPiece& s1, const char* s2) { __builtin_trap() /* STUB: not implemented */; }

ProtocolType StringToProtocolType(const butil::StringPiece& name,
                                  bool print_log_on_unknown) { __builtin_trap() /* STUB: not implemented */; }

const char* ProtocolTypeToString(ProtocolType type) { __builtin_trap() /* STUB: not implemented */; }

BUTIL_FORCE_INLINE bool ParsePbFromZeroCopyStreamInlined(
    google::protobuf::Message* msg,
    google::protobuf::io::ZeroCopyInputStream* input) { __builtin_trap() /* STUB: not implemented */; }

BUTIL_FORCE_INLINE bool ParsePbTextFromZeroCopyStreamInlined(
    google::protobuf::Message* msg,
    google::protobuf::io::ZeroCopyInputStream* input) { __builtin_trap() /* STUB: not implemented */; }

bool ParsePbFromZeroCopyStream(
    google::protobuf::Message* msg,
    google::protobuf::io::ZeroCopyInputStream* input) { __builtin_trap() /* STUB: not implemented */; }

bool ParsePbTextFromIOBuf(google::protobuf::Message* msg, const butil::IOBuf& buf) { __builtin_trap() /* STUB: not implemented */; }

bool ParsePbFromIOBuf(google::protobuf::Message* msg, const butil::IOBuf& buf) { __builtin_trap() /* STUB: not implemented */; }

bool ParsePbFromArray(google::protobuf::Message* msg,
                      const void* data, size_t size) { __builtin_trap() /* STUB: not implemented */; }

bool ParsePbFromString(google::protobuf::Message* msg, const std::string& str) { __builtin_trap() /* STUB: not implemented */; }

void LogErrorTextAndDelete::operator()(Controller* c) const { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
