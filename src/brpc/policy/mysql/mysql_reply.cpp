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

#include "brpc/policy/mysql/mysql_common.h"
#include "brpc/policy/mysql/mysql_reply.h"
#include "butil/logging.h"  // LOG()

namespace brpc {

#define MY_ALLOC_CHECK(expr)                     \
    do {                                         \
        if ((expr) == false) {                   \
            return PARSE_ERROR_ABSOLUTELY_WRONG; \
        }                                        \
    } while (0)

#define MY_PARSE_CHECK(expr)    \
    do {                        \
        ParseError rc = (expr); \
        if (rc != PARSE_OK) {   \
            return rc;          \
        }                       \
    } while (0)

template <class Type>
inline bool my_alloc_check(butil::Arena* arena, const size_t n, Type*& pointer) { __builtin_trap() /* STUB: not implemented */; }

template <>
inline bool my_alloc_check(butil::Arena* arena, const size_t n, char*& pointer) { __builtin_trap() /* STUB: not implemented */; }

namespace {
struct MysqlHeader {
    uint32_t payload_size;
    uint32_t seq;
};
const char* digits01 =
    "0123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123"
    "456789";
const char* digits10 =
    "0000000000111111111122222222223333333333444444444455555555556666666666777777777788888888889999"
    "999999";

// Emit a zero fractional-second part ".000..." for a column that declares
// `decimal` digits but whose binary value carries no microsecond bytes on the
// wire (e.g. DATETIME(3) with a zero fraction is sent with len==7, TIME(3)
// with len==8). Keeps the formatted string length consistent with dstlen.
inline void write_zero_microsecs(uint8_t decimal, char* d) { __builtin_trap() /* STUB: not implemented */; }
}  // namespace

const char* MysqlRspTypeToString(MysqlRspType type) { __builtin_trap() /* STUB: not implemented */; }

// check if the buf is contain a full package
inline bool is_full_package(const butil::IOBuf& buf) { __builtin_trap() /* STUB: not implemented */; }
// if is eof package
inline bool is_an_eof(const butil::IOBuf& buf) { __builtin_trap() /* STUB: not implemented */; }
// parse header
inline bool parse_header(butil::IOBuf& buf, MysqlHeader* value) { __builtin_trap() /* STUB: not implemented */; }
// use this carefully, we depending on parse_header for checking IOBuf contain full package
inline uint64_t parse_encode_length(butil::IOBuf& buf) { __builtin_trap() /* STUB: not implemented */; }

ParseError MysqlReply::ConsumePartialIOBuf(butil::IOBuf& buf,
                                           butil::Arena* arena,
                                           bool is_auth,
                                           MysqlStmtType stmt_type,
                                           bool* more_results) { __builtin_trap() /* STUB: not implemented */; }

void MysqlReply::Print(std::ostream& os) const { __builtin_trap() /* STUB: not implemented */; }

ParseError MysqlReply::Auth::Parse(butil::IOBuf& buf, butil::Arena* arena) { __builtin_trap() /* STUB: not implemented */; }

ParseError MysqlReply::AuthMoreData::Parse(butil::IOBuf& buf, butil::Arena* arena) { __builtin_trap() /* STUB: not implemented */; }

ParseError MysqlReply::ResultSetHeader::Parse(butil::IOBuf& buf) { __builtin_trap() /* STUB: not implemented */; }

ParseError MysqlReply::Column::Parse(butil::IOBuf& buf, butil::Arena* arena) { __builtin_trap() /* STUB: not implemented */; }

ParseError MysqlReply::Ok::Parse(butil::IOBuf& buf, butil::Arena* arena) { __builtin_trap() /* STUB: not implemented */; }

ParseError MysqlReply::Eof::Parse(butil::IOBuf& buf) { __builtin_trap() /* STUB: not implemented */; }

ParseError MysqlReply::Error::Parse(butil::IOBuf& buf, butil::Arena* arena) { __builtin_trap() /* STUB: not implemented */; }

ParseError MysqlReply::Row::Parse(butil::IOBuf& buf,
                                  const MysqlReply::Column* columns,
                                  uint64_t column_count,
                                  MysqlReply::Field* fields,
                                  bool binary,
                                  butil::Arena* arena) { __builtin_trap() /* STUB: not implemented */; }

ParseError MysqlReply::Field::Parse(butil::IOBuf& buf,
                                    const MysqlReply::Column* column,
                                    butil::Arena* arena) { __builtin_trap() /* STUB: not implemented */; }

ParseError MysqlReply::Field::Parse(butil::IOBuf& buf,
                                    const MysqlReply::Column* column,
                                    uint64_t column_index,
                                    uint64_t column_count,
                                    const uint8_t* null_mask,
                                    butil::Arena* arena) { __builtin_trap() /* STUB: not implemented */; }

ParseError MysqlReply::Field::ParseBinaryTime(butil::IOBuf& buf,
                                              const MysqlReply::Column* column,
                                              butil::StringPiece& str,
                                              butil::Arena* arena) { __builtin_trap() /* STUB: not implemented */; }

ParseError MysqlReply::Field::ParseBinaryDataTime(butil::IOBuf& buf,
                                                  const MysqlReply::Column* column,
                                                  butil::StringPiece& str,
                                                  butil::Arena* arena) { __builtin_trap() /* STUB: not implemented */; }

ParseError MysqlReply::Field::ParseMicrosecs(butil::IOBuf& buf, uint8_t decimal, char* d) { __builtin_trap() /* STUB: not implemented */; }

ParseError MysqlReply::ResultSet::Parse(butil::IOBuf& buf, butil::Arena* arena, bool binary) { __builtin_trap() /* STUB: not implemented */; }

ParseError MysqlReply::PrepareOk::Parse(butil::IOBuf& buf, butil::Arena* arena) { __builtin_trap() /* STUB: not implemented */; }

ParseError MysqlReply::PrepareOk::Header::Parse(butil::IOBuf& buf) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace brpc
