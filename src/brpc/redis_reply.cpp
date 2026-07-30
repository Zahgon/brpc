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


#include <limits>
#include "butil/logging.h"
#include "butil/string_printf.h"
#include "brpc/redis_reply.h"
#include "gflags/gflags.h"

namespace brpc {

DEFINE_int32(redis_max_allocation_size, 64 * 1024 * 1024, 
             "Maximum memory allocation size in bytes for a single redis request or reply (64MB by default)");
DEFINE_int32(redis_max_reply_depth, 128,
             "Maximum nesting depth for redis array replies");

//BAIDU_CASSERT(sizeof(RedisReply) == 24, size_match);
const int RedisReply::npos = -1;

const char* RedisReplyTypeToString(RedisReplyType type) { __builtin_trap() /* STUB: not implemented */; }

bool RedisReply::SerializeTo(butil::IOBufAppender* appender) { __builtin_trap() /* STUB: not implemented */; }

ParseError RedisReply::ConsumePartialIOBuf(butil::IOBuf& buf) { __builtin_trap() /* STUB: not implemented */; }

ParseError RedisReply::ConsumePartialIOBuf(butil::IOBuf& buf, int depth) { __builtin_trap() /* STUB: not implemented */; }

class RedisStringPrinter {
public:
    RedisStringPrinter(const char* str, size_t length)
        : _str(str, length) { __builtin_trap() /* STUB: not implemented */; }
    void Print(std::ostream& os) const;
private:
    butil::StringPiece _str;
};

static std::ostream&
operator<<(std::ostream& os, const RedisStringPrinter& printer) { __builtin_trap() /* STUB: not implemented */; }

void RedisStringPrinter::Print(std::ostream& os) const { __builtin_trap() /* STUB: not implemented */; }

// Mimic how official redis-cli prints.
void RedisReply::Print(std::ostream& os) const { __builtin_trap() /* STUB: not implemented */; }

void RedisReply::CopyFromDifferentArena(const RedisReply& other) { __builtin_trap() /* STUB: not implemented */; }

void RedisReply::SetArray(int size) { __builtin_trap() /* STUB: not implemented */; }

void RedisReply::SetStringImpl(const butil::StringPiece& str, RedisReplyType type) { __builtin_trap() /* STUB: not implemented */; }

void RedisReply::FormatStringImpl(const char* fmt, va_list args, RedisReplyType type) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
