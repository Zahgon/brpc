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

#include "brpc/memcache.h"

#include <google/protobuf/io/coded_stream.h>
#include "brpc/policy/memcache_binary_header.h"
#include "brpc/proto_base.pb.h"
#include "butil/logging.h"
#include "butil/macros.h"
#include "butil/string_printf.h"
#include "butil/sys_byteorder.h"

namespace brpc {

MemcacheRequest::MemcacheRequest()
    : NonreflectableMessage<MemcacheRequest>() { __builtin_trap() /* STUB: not implemented */; }

MemcacheRequest::MemcacheRequest(const MemcacheRequest& from)
    : NonreflectableMessage<MemcacheRequest>(from) { __builtin_trap() /* STUB: not implemented */; }

void MemcacheRequest::SharedCtor() { __builtin_trap() /* STUB: not implemented */; }

MemcacheRequest::~MemcacheRequest() { __builtin_trap() /* STUB: not implemented */; }

void MemcacheRequest::SharedDtor() { __builtin_trap() /* STUB: not implemented */; }

void MemcacheRequest::SetCachedSize(int size) const { __builtin_trap() /* STUB: not implemented */; }

void MemcacheRequest::Clear() { __builtin_trap() /* STUB: not implemented */; }

bool MemcacheRequest::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) { __builtin_trap() /* STUB: not implemented */; }

void MemcacheRequest::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const { __builtin_trap() /* STUB: not implemented */; }

size_t MemcacheRequest::ByteSizeLong() const { __builtin_trap() /* STUB: not implemented */; }

void MemcacheRequest::MergeFrom(const MemcacheRequest& from) { __builtin_trap() /* STUB: not implemented */; }

bool MemcacheRequest::IsInitialized() const { __builtin_trap() /* STUB: not implemented */; }

void MemcacheRequest::Swap(MemcacheRequest* other) { __builtin_trap() /* STUB: not implemented */; }

::google::protobuf::Metadata MemcacheRequest::GetMetadata() const { __builtin_trap() /* STUB: not implemented */; }

MemcacheResponse::MemcacheResponse()
    : NonreflectableMessage<MemcacheResponse>() { __builtin_trap() /* STUB: not implemented */; }

MemcacheResponse::MemcacheResponse(const MemcacheResponse& from)
    : NonreflectableMessage<MemcacheResponse>(from) { __builtin_trap() /* STUB: not implemented */; }

void MemcacheResponse::SharedCtor() { __builtin_trap() /* STUB: not implemented */; }

MemcacheResponse::~MemcacheResponse() { __builtin_trap() /* STUB: not implemented */; }

void MemcacheResponse::SharedDtor() { __builtin_trap() /* STUB: not implemented */; }

void MemcacheResponse::SetCachedSize(int size) const { __builtin_trap() /* STUB: not implemented */; }

void MemcacheResponse::Clear() { __builtin_trap() /* STUB: not implemented */; }

bool MemcacheResponse::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) { __builtin_trap() /* STUB: not implemented */; }

void MemcacheResponse::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const { __builtin_trap() /* STUB: not implemented */; }

size_t MemcacheResponse::ByteSizeLong() const { __builtin_trap() /* STUB: not implemented */; }

void MemcacheResponse::MergeFrom(const MemcacheResponse& from) { __builtin_trap() /* STUB: not implemented */; }

bool MemcacheResponse::IsInitialized() const { __builtin_trap() /* STUB: not implemented */; }

void MemcacheResponse::Swap(MemcacheResponse* other) { __builtin_trap() /* STUB: not implemented */; }

::google::protobuf::Metadata MemcacheResponse::GetMetadata() const { __builtin_trap() /* STUB: not implemented */; }

// ===================================================================

const char* MemcacheResponse::status_str(Status st) { __builtin_trap() /* STUB: not implemented */; }

// MUST NOT have extras.
// MUST have key.
// MUST NOT have value.
bool MemcacheRequest::GetOrDelete(uint8_t command, const butil::StringPiece& key) { __builtin_trap() /* STUB: not implemented */; }

bool MemcacheRequest::Get(const butil::StringPiece& key) { __builtin_trap() /* STUB: not implemented */; }

bool MemcacheRequest::Delete(const butil::StringPiece& key) { __builtin_trap() /* STUB: not implemented */; }

struct FlushHeaderWithExtras {
    policy::MemcacheRequestHeader header;
    uint32_t exptime;
} __attribute__((packed));
BAIDU_CASSERT(sizeof(FlushHeaderWithExtras) == 28, must_match);

// MAY have extras.
// MUST NOT have key.
// MUST NOT have value.
// Extra data for flush:
//    Byte/     0       |       1       |       2       |       3       |
//       /              |               |               |               |
//      |0 1 2 3 4 5 6 7|0 1 2 3 4 5 6 7|0 1 2 3 4 5 6 7|0 1 2 3 4 5 6 7|
//      +---------------+---------------+---------------+---------------+
//     0| Expiration                                                    |
//      +---------------+---------------+---------------+---------------+
//    Total 4 bytes
bool MemcacheRequest::Flush(uint32_t timeout) { __builtin_trap() /* STUB: not implemented */; }

// (if found):
// MUST have extras.
// MAY have key.
// MAY have value.
// Extra data for the get commands:
// Byte/     0       |       1       |       2       |       3       |
//    /              |               |               |               |
//   |0 1 2 3 4 5 6 7|0 1 2 3 4 5 6 7|0 1 2 3 4 5 6 7|0 1 2 3 4 5 6 7|
//   +---------------+---------------+---------------+---------------+
//  0| Flags                                                         |
//   +---------------+---------------+---------------+---------------+
//   Total 4 bytes
bool MemcacheResponse::PopGet(
    butil::IOBuf* value, uint32_t* flags, uint64_t* cas_value) { __builtin_trap() /* STUB: not implemented */; }

bool MemcacheResponse::PopGet(
    std::string* value, uint32_t* flags, uint64_t* cas_value) { __builtin_trap() /* STUB: not implemented */; }

// MUST NOT have extras
// MUST NOT have key
// MUST NOT have value
bool MemcacheResponse::PopDelete() { __builtin_trap() /* STUB: not implemented */; }
bool MemcacheResponse::PopFlush() { __builtin_trap() /* STUB: not implemented */; }

struct StoreHeaderWithExtras {
    policy::MemcacheRequestHeader header;
    uint32_t flags;
    uint32_t exptime;
} __attribute__((packed));
BAIDU_CASSERT(sizeof(StoreHeaderWithExtras) == 32, must_match);
const size_t STORE_EXTRAS = sizeof(StoreHeaderWithExtras) -
                                                    sizeof(policy::MemcacheRequestHeader);
// MUST have extras.
// MUST have key.
// MAY have value.
// Extra data for set/add/replace:
// Byte/     0       |       1       |       2       |       3       |
//    /              |               |               |               |
//   |0 1 2 3 4 5 6 7|0 1 2 3 4 5 6 7|0 1 2 3 4 5 6 7|0 1 2 3 4 5 6 7|
//   +---------------+---------------+---------------+---------------+
//  0| Flags                                                         |
//   +---------------+---------------+---------------+---------------+
//  4| Expiration                                                    |
//   +---------------+---------------+---------------+---------------+
//   Total 8 bytes
bool MemcacheRequest::Store(
    uint8_t command, const butil::StringPiece& key, const butil::StringPiece& value,
    uint32_t flags, uint32_t exptime, uint64_t cas_value) { __builtin_trap() /* STUB: not implemented */; }

// MUST have CAS
// MUST NOT have extras
// MUST NOT have key
// MUST NOT have value
bool MemcacheResponse::PopStore(uint8_t command, uint64_t* cas_value) { __builtin_trap() /* STUB: not implemented */; }

bool MemcacheRequest::Set(
    const butil::StringPiece& key, const butil::StringPiece& value,
    uint32_t flags, uint32_t exptime, uint64_t cas_value) { __builtin_trap() /* STUB: not implemented */; }

bool MemcacheRequest::Add(
    const butil::StringPiece& key, const butil::StringPiece& value,
    uint32_t flags, uint32_t exptime, uint64_t cas_value) { __builtin_trap() /* STUB: not implemented */; }

bool MemcacheRequest::Replace(
    const butil::StringPiece& key, const butil::StringPiece& value,
    uint32_t flags, uint32_t exptime, uint64_t cas_value) { __builtin_trap() /* STUB: not implemented */; }
    
bool MemcacheRequest::Append(
    const butil::StringPiece& key, const butil::StringPiece& value,
    uint32_t flags, uint32_t exptime, uint64_t cas_value) { __builtin_trap() /* STUB: not implemented */; }

bool MemcacheRequest::Prepend(
    const butil::StringPiece& key, const butil::StringPiece& value,
    uint32_t flags, uint32_t exptime, uint64_t cas_value) { __builtin_trap() /* STUB: not implemented */; }

bool MemcacheResponse::PopSet(uint64_t* cas_value) { __builtin_trap() /* STUB: not implemented */; }
bool MemcacheResponse::PopAdd(uint64_t* cas_value) { __builtin_trap() /* STUB: not implemented */; }
bool MemcacheResponse::PopReplace(uint64_t* cas_value) { __builtin_trap() /* STUB: not implemented */; }
bool MemcacheResponse::PopAppend(uint64_t* cas_value) { __builtin_trap() /* STUB: not implemented */; }
bool MemcacheResponse::PopPrepend(uint64_t* cas_value) { __builtin_trap() /* STUB: not implemented */; }

struct IncrHeaderWithExtras {
    policy::MemcacheRequestHeader header;
    uint64_t delta;
    uint64_t initial_value;
    uint32_t exptime;
} __attribute__((packed));
BAIDU_CASSERT(sizeof(IncrHeaderWithExtras) == 44, must_match);

const size_t INCR_EXTRAS = sizeof(IncrHeaderWithExtras) -
    sizeof(policy::MemcacheRequestHeader);

// MUST have extras.
// MUST have key.
// MUST NOT have value.
// Extra data for incr/decr:
// Byte/     0       |       1       |       2       |       3       |
//    /              |               |               |               |
//   |0 1 2 3 4 5 6 7|0 1 2 3 4 5 6 7|0 1 2 3 4 5 6 7|0 1 2 3 4 5 6 7|
//   +---------------+---------------+---------------+---------------+
//  0| Delta to add / subtract                                      |
//   |                                                               |
//   +---------------+---------------+---------------+---------------+
//  8| Initial value                                                 |
//   |                                                               |
//   +---------------+---------------+---------------+---------------+
// 16| Expiration                                                    |
//   +---------------+---------------+---------------+---------------+
//   Total 20 bytes
bool MemcacheRequest::Counter(
    uint8_t command, const butil::StringPiece& key, uint64_t delta,
    uint64_t initial_value, uint32_t exptime) { __builtin_trap() /* STUB: not implemented */; }

bool MemcacheRequest::Increment(const butil::StringPiece& key, uint64_t delta,
                                uint64_t initial_value, uint32_t exptime) { __builtin_trap() /* STUB: not implemented */; }

bool MemcacheRequest::Decrement(const butil::StringPiece& key, uint64_t delta,
                                uint64_t initial_value, uint32_t exptime) { __builtin_trap() /* STUB: not implemented */; }

// MUST NOT have extras.
// MUST NOT have key.
// MUST have value.
// Byte/     0       |       1       |       2       |       3       |
//    /              |               |               |               |
//   |0 1 2 3 4 5 6 7|0 1 2 3 4 5 6 7|0 1 2 3 4 5 6 7|0 1 2 3 4 5 6 7|
//   +---------------+---------------+---------------+---------------+
//  0| 64-bit unsigned response.                                     |
//   |                                                               |
//   +---------------+---------------+---------------+---------------+
//   Total 8 bytes
bool MemcacheResponse::PopCounter(
    uint8_t command, uint64_t* new_value, uint64_t* cas_value) { __builtin_trap() /* STUB: not implemented */; }

bool MemcacheResponse::PopIncrement(uint64_t* new_value, uint64_t* cas_value) { __builtin_trap() /* STUB: not implemented */; }
bool MemcacheResponse::PopDecrement(uint64_t* new_value, uint64_t* cas_value) { __builtin_trap() /* STUB: not implemented */; }

// MUST have extras.
// MUST have key.
// MUST NOT have value.
struct TouchHeaderWithExtras {
    policy::MemcacheRequestHeader header;
    uint32_t exptime;
} __attribute__((packed));
BAIDU_CASSERT(sizeof(TouchHeaderWithExtras) == 28, must_match);
const size_t TOUCH_EXTRAS = sizeof(TouchHeaderWithExtras) - sizeof(policy::MemcacheRequestHeader);

// MAY have extras.
// MUST NOT have key.
// MUST NOT have value.
// Extra data for touch:
//    Byte/     0       |       1       |       2       |       3       |
//       /              |               |               |               |
//      |0 1 2 3 4 5 6 7|0 1 2 3 4 5 6 7|0 1 2 3 4 5 6 7|0 1 2 3 4 5 6 7|
//      +---------------+---------------+---------------+---------------+
//     0| Expiration                                                    |
//      +---------------+---------------+---------------+---------------+
//    Total 4 bytes
bool MemcacheRequest::Touch(const butil::StringPiece& key, uint32_t exptime) { __builtin_trap() /* STUB: not implemented */; }

// MUST NOT have extras.
// MUST NOT have key.
// MUST NOT have value.
bool MemcacheRequest::Version() { __builtin_trap() /* STUB: not implemented */; }

// MUST NOT have extras.
// MUST NOT have key.
// MUST have value.
bool MemcacheResponse::PopVersion(std::string* version) { __builtin_trap() /* STUB: not implemented */; }
 
} // namespace brpc
