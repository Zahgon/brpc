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

#include <cctype>
#include <limits>

#include "butil/logging.h"
#include "brpc/log.h"
#include "brpc/redis_command.h"
#include "gflags/gflags.h"

namespace {

const size_t CTX_WIDTH = 5;
const size_t CRLF_NOT_FOUND = (size_t)-1;

size_t FindCRLF(const butil::IOBuf& buf, size_t max_scan_size) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

namespace brpc {

DECLARE_int32(redis_max_allocation_size);

// Much faster than snprintf(..., "%lu", d);
inline size_t AppendDecimal(char* outbuf, unsigned long d) { __builtin_trap() /* STUB: not implemented */; }

// This function is the hotspot of RedisCommandFormatV() when format is
// short or does not have many %. In a 100K-time call to formating of
// "GET key1", the time spent on RedisRequest.AddCommand() are ~700ns
// vs. ~400ns while using snprintf() vs. AppendDecimal() respectively.
inline void AppendHeader(std::string& buf, char fc, unsigned long value) { __builtin_trap() /* STUB: not implemented */; }
inline void AppendHeader(butil::IOBuf& buf, char fc, unsigned long value) { __builtin_trap() /* STUB: not implemented */; }

static void FlushComponent(std::string* out, std::string* compbuf, int* ncomp) { __builtin_trap() /* STUB: not implemented */; }

// Support hiredis-style format, namely everything is same with printf except
// that %b corresponds to binary-data + length. Notice that we can't use
// %.*s (printf built-in) which ends scaning at \0 and is not binary-safe.
// Some code is copied or modified from redisvFormatCommand() in
// https://github.com/redis/hiredis/blob/master/hiredis.c to keep close
// compatibility with hiredis.
butil::Status
RedisCommandFormatV(butil::IOBuf* outbuf, const char* fmt, va_list ap) { __builtin_trap() /* STUB: not implemented */; }

butil::Status RedisCommandFormat(butil::IOBuf* buf, const char* fmt, ...) { __builtin_trap() /* STUB: not implemented */; }

butil::Status
RedisCommandNoFormat(butil::IOBuf* outbuf, const butil::StringPiece& cmd) { __builtin_trap() /* STUB: not implemented */; }

butil::Status RedisCommandByComponents(butil::IOBuf* output,
                                      const butil::StringPiece* components,
                                      size_t ncomponents) { __builtin_trap() /* STUB: not implemented */; }

RedisCommandParser::RedisCommandParser()
    : _parsing_array(false)
    , _length(0)
    , _index(0) { __builtin_trap() /* STUB: not implemented */; }

size_t RedisCommandParser::ParsedArgsSize() { __builtin_trap() /* STUB: not implemented */; }

ParseError RedisCommandParser::Consume(butil::IOBuf& buf,
                                       std::vector<butil::StringPiece>* args,
                                       butil::Arena* arena) { __builtin_trap() /* STUB: not implemented */; }

RedisCommandConsumeState RedisCommandParser::ConsumeImpl(butil::IOBuf& buf,
                                                         butil::Arena* arena,
                                                         ParseError* err) { __builtin_trap() /* STUB: not implemented */; }

void RedisCommandParser::Reset() { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
