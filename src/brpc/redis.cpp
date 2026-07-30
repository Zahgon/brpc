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

#include "brpc/redis.h"

#include <gflags/gflags.h>
#include <google/protobuf/reflection_ops.h> // ReflectionOps::Merge

#include "brpc/redis_command.h"
#include "brpc/proto_base.pb.h"
#include "butil/status.h"
#include "butil/strings/string_util.h" // StringToLowerASCII

namespace brpc {

DEFINE_bool(redis_verbose_crlf2space, false, "[DEBUG] Show \\r\\n as a space");

RedisRequest::RedisRequest()
    : NonreflectableMessage<RedisRequest>() { __builtin_trap() /* STUB: not implemented */; }

RedisRequest::RedisRequest(const RedisRequest& from)
    : NonreflectableMessage<RedisRequest>(from) { __builtin_trap() /* STUB: not implemented */; }

void RedisRequest::SharedCtor() { __builtin_trap() /* STUB: not implemented */; }

RedisRequest::~RedisRequest() { __builtin_trap() /* STUB: not implemented */; }

void RedisRequest::SharedDtor() { __builtin_trap() /* STUB: not implemented */; }

void RedisRequest::SetCachedSize(int size) const { __builtin_trap() /* STUB: not implemented */; }

void RedisRequest::Clear() { __builtin_trap() /* STUB: not implemented */; }

size_t RedisRequest::ByteSizeLong() const { __builtin_trap() /* STUB: not implemented */; }

void RedisRequest::MergeFrom(const RedisRequest& from) { __builtin_trap() /* STUB: not implemented */; }

bool RedisRequest::IsInitialized() const { __builtin_trap() /* STUB: not implemented */; }

void RedisRequest::Swap(RedisRequest* other) { __builtin_trap() /* STUB: not implemented */; }

bool RedisRequest::AddCommand(const butil::StringPiece& command) { __builtin_trap() /* STUB: not implemented */; }

bool RedisRequest::AddCommandByComponents(const butil::StringPiece* components,
                                         size_t n) { __builtin_trap() /* STUB: not implemented */; }

bool RedisRequest::AddCommandWithArgs(const char* fmt, ...) { __builtin_trap() /* STUB: not implemented */; }

bool RedisRequest::AddCommandV(const char* fmt, va_list ap) { __builtin_trap() /* STUB: not implemented */; }

bool RedisRequest::SerializeTo(butil::IOBuf* buf) const { __builtin_trap() /* STUB: not implemented */; }

::google::protobuf::Metadata RedisRequest::GetMetadata() const { __builtin_trap() /* STUB: not implemented */; }

void RedisRequest::Print(std::ostream& os) const { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const RedisRequest& r) { __builtin_trap() /* STUB: not implemented */; }

RedisResponse::RedisResponse()
    : NonreflectableMessage<RedisResponse>()
    , _first_reply(&_arena) { __builtin_trap() /* STUB: not implemented */; }
RedisResponse::RedisResponse(const RedisResponse& from)
    : NonreflectableMessage<RedisResponse>(from)
    , _first_reply(&_arena) { __builtin_trap() /* STUB: not implemented */; }

void RedisResponse::SharedCtor() { __builtin_trap() /* STUB: not implemented */; }

RedisResponse::~RedisResponse() { __builtin_trap() /* STUB: not implemented */; }

void RedisResponse::SharedDtor() { __builtin_trap() /* STUB: not implemented */; }

void RedisResponse::SetCachedSize(int size) const { __builtin_trap() /* STUB: not implemented */; }

void RedisResponse::Clear() { __builtin_trap() /* STUB: not implemented */; }

size_t RedisResponse::ByteSizeLong() const { __builtin_trap() /* STUB: not implemented */; }

void RedisResponse::MergeFrom(const RedisResponse& from) { __builtin_trap() /* STUB: not implemented */; }

bool RedisResponse::IsInitialized() const { __builtin_trap() /* STUB: not implemented */; }

void RedisResponse::Swap(RedisResponse* other) { __builtin_trap() /* STUB: not implemented */; }

::google::protobuf::Metadata RedisResponse::GetMetadata() const { __builtin_trap() /* STUB: not implemented */; }

// ===================================================================

ParseError RedisResponse::ConsumePartialIOBuf(butil::IOBuf& buf, int reply_count) { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const RedisResponse& response) { __builtin_trap() /* STUB: not implemented */; }

bool RedisService::AddCommandHandler(const std::string& name, RedisCommandHandler* handler) { __builtin_trap() /* STUB: not implemented */; }

RedisCommandHandler* RedisService::FindCommandHandler(const butil::StringPiece& name) const { __builtin_trap() /* STUB: not implemented */; }

RedisCommandHandler* RedisCommandHandler::NewTransactionHandler() { __builtin_trap() /* STUB: not implemented */; }

// ========== impl of RedisConnContext ==========
RedisConnContext::RedisConnContext(const RedisService* rs)
        : redis_service(rs)
        , batched_size(0)
        , session(nullptr) { __builtin_trap() /* STUB: not implemented */; }

RedisConnContext::~RedisConnContext() { __builtin_trap() /* STUB: not implemented */; }

void RedisConnContext::Destroy() { __builtin_trap() /* STUB: not implemented */; }

void RedisConnContext::reset_session(Destroyable* s){ __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
