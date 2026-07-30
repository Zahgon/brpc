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

// Authors: Yang,Liming (yangliming01@baidu.com)

#define INTERNAL_SUPPRESS_PROTOBUF_FIELD_DEPRECATION
#include <algorithm>
#include <gflags/gflags.h>
#include "butil/string_printf.h"
#include "butil/macros.h"
#include "butil/logging.h"
#include "brpc/controller.h"
#include "brpc/policy/mysql/mysql.h"
#include "brpc/policy/mysql/mysql_common.h"

namespace brpc {

DEFINE_int32(mysql_multi_replies_size, 10, "multi replies size in one MysqlResponse");

butil::Status MysqlStatementStub::PackExecuteCommand(butil::IOBuf* outbuf, uint32_t stmt_id) { __builtin_trap() /* STUB: not implemented */; }

MysqlRequest::MysqlRequest()
    : NonreflectableMessage<MysqlRequest>() { __builtin_trap() /* STUB: not implemented */; }

MysqlRequest::MysqlRequest(const MysqlTransaction* tx)
    : NonreflectableMessage<MysqlRequest>() { __builtin_trap() /* STUB: not implemented */; }

MysqlRequest::MysqlRequest(MysqlStatement* stmt)
    : NonreflectableMessage<MysqlRequest>() { __builtin_trap() /* STUB: not implemented */; }

MysqlRequest::MysqlRequest(const MysqlTransaction* tx, MysqlStatement* stmt)
    : NonreflectableMessage<MysqlRequest>() { __builtin_trap() /* STUB: not implemented */; }

MysqlRequest::MysqlRequest(const MysqlRequest& from)
    : NonreflectableMessage<MysqlRequest>(from) { __builtin_trap() /* STUB: not implemented */; }

void MysqlRequest::SharedCtor() { __builtin_trap() /* STUB: not implemented */; }

MysqlRequest::~MysqlRequest() { __builtin_trap() /* STUB: not implemented */; }

void MysqlRequest::SharedDtor() { __builtin_trap() /* STUB: not implemented */; }

void MysqlRequest::SetCachedSize(int size) const { __builtin_trap() /* STUB: not implemented */; }

void MysqlRequest::Clear() { __builtin_trap() /* STUB: not implemented */; }

size_t MysqlRequest::ByteSizeLong() const { __builtin_trap() /* STUB: not implemented */; }

void MysqlRequest::MergeFrom(const MysqlRequest& from) { __builtin_trap() /* STUB: not implemented */; }

void MysqlRequest::Swap(MysqlRequest* other) { __builtin_trap() /* STUB: not implemented */; }

bool MysqlRequest::SerializeTo(butil::IOBuf* buf) const { __builtin_trap() /* STUB: not implemented */; }

bool MysqlRequest::Query(const butil::StringPiece& command) { __builtin_trap() /* STUB: not implemented */; }

bool MysqlRequest::AddParam(int8_t p) { __builtin_trap() /* STUB: not implemented */; }
bool MysqlRequest::AddParam(uint8_t p) { __builtin_trap() /* STUB: not implemented */; }
bool MysqlRequest::AddParam(int16_t p) { __builtin_trap() /* STUB: not implemented */; }
bool MysqlRequest::AddParam(uint16_t p) { __builtin_trap() /* STUB: not implemented */; }
bool MysqlRequest::AddParam(int32_t p) { __builtin_trap() /* STUB: not implemented */; }
bool MysqlRequest::AddParam(uint32_t p) { __builtin_trap() /* STUB: not implemented */; }
bool MysqlRequest::AddParam(int64_t p) { __builtin_trap() /* STUB: not implemented */; }
bool MysqlRequest::AddParam(uint64_t p) { __builtin_trap() /* STUB: not implemented */; }
bool MysqlRequest::AddParam(float p) { __builtin_trap() /* STUB: not implemented */; }
bool MysqlRequest::AddParam(double p) { __builtin_trap() /* STUB: not implemented */; }
bool MysqlRequest::AddParam(const butil::StringPiece& p) { __builtin_trap() /* STUB: not implemented */; }

void MysqlRequest::Print(std::ostream& os) const { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const MysqlRequest& r) { __builtin_trap() /* STUB: not implemented */; }

MysqlResponse::MysqlResponse()
    : NonreflectableMessage<MysqlResponse>() { __builtin_trap() /* STUB: not implemented */; }

void MysqlResponse::SharedCtor() { __builtin_trap() /* STUB: not implemented */; }

MysqlResponse::~MysqlResponse() { __builtin_trap() /* STUB: not implemented */; }

void MysqlResponse::SharedDtor() { __builtin_trap() /* STUB: not implemented */; }

void MysqlResponse::SetCachedSize(int size) const { __builtin_trap() /* STUB: not implemented */; }

void MysqlResponse::Clear() { __builtin_trap() /* STUB: not implemented */; }

size_t MysqlResponse::ByteSizeLong() const { __builtin_trap() /* STUB: not implemented */; }

void MysqlResponse::MergeFrom(const MysqlResponse&) { __builtin_trap() /* STUB: not implemented */; }

bool MysqlResponse::IsInitialized() const { __builtin_trap() /* STUB: not implemented */; }

void MysqlResponse::Swap(MysqlResponse* other) { __builtin_trap() /* STUB: not implemented */; }

ParseError MysqlResponse::ConsumePartialIOBuf(butil::IOBuf& buf,
                                              bool is_auth,
                                              MysqlStmtType stmt_type) { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const MysqlResponse& response) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace brpc
