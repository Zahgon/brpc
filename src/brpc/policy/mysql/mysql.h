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

#ifndef BRPC_MYSQL_H
#define BRPC_MYSQL_H

#include <string>
#include <vector>

#include "brpc/nonreflectable_message.h"
#include "brpc/pb_compat.h"
#include "butil/iobuf.h"
#include "butil/strings/string_piece.h"
#include "butil/arena.h"
#include "brpc/parse_result.h"
#include "brpc/policy/mysql/mysql_command.h"
#include "brpc/policy/mysql/mysql_reply.h"
#include "brpc/policy/mysql/mysql_transaction.h"
#include "brpc/policy/mysql/mysql_statement.h"

namespace brpc {
// Request to mysql.
// Notice that you can pipeline multiple commands in one request and sent
// them to ONE mysql-server together.
// Example:
//   MysqlRequest request;
//   request.Query("select * from table");
//   MysqlResponse response;
//   channel.CallMethod(NULL, &controller, &request, &response, NULL/*done*/);
//   if (!cntl.Failed()) {
//       LOG(INFO) << response.reply(0);
//   }

class MysqlStatementStub {
public:
    MysqlStatementStub(MysqlStatement* stmt);
    MysqlStatement* stmt();
    butil::IOBuf& execute_data();
    butil::Status PackExecuteCommand(butil::IOBuf* outbuf, uint32_t stmt_id);
    // prepare statement null mask
    struct NullMask {
        NullMask() : area(butil::IOBuf::INVALID_AREA) { __builtin_trap() /* STUB: not implemented */; }
        std::vector<uint8_t> mask;
        butil::IOBuf::Area area;
    };
    // prepare statement param types
    struct ParamTypes {
        ParamTypes() : area(butil::IOBuf::INVALID_AREA) { __builtin_trap() /* STUB: not implemented */; }
        std::vector<uint8_t> types;
        butil::IOBuf::Area area;
    };
    // null mask and param types
    NullMask& null_mask();
    ParamTypes& param_types();
    // save long data
    void save_long_data(uint16_t param_id, const butil::StringPiece& value);

private:
    MysqlStatement* _stmt;
    butil::IOBuf _execute_data;
    NullMask _null_mask;
    ParamTypes _param_types;
    // long data
    struct LongData {
        uint16_t param_id;
        butil::IOBuf long_data;
    };
    std::vector<LongData> _long_data;
};

inline MysqlStatementStub::MysqlStatementStub(MysqlStatement* stmt) : _stmt(stmt) { __builtin_trap() /* STUB: not implemented */; }

inline MysqlStatement* MysqlStatementStub::stmt() { __builtin_trap() /* STUB: not implemented */; }

inline butil::IOBuf& MysqlStatementStub::execute_data() { __builtin_trap() /* STUB: not implemented */; }

inline MysqlStatementStub::NullMask& MysqlStatementStub::null_mask() { __builtin_trap() /* STUB: not implemented */; }

inline MysqlStatementStub::ParamTypes& MysqlStatementStub::param_types() { __builtin_trap() /* STUB: not implemented */; }

inline void MysqlStatementStub::save_long_data(uint16_t param_id, const butil::StringPiece& value) { __builtin_trap() /* STUB: not implemented */; }

class MysqlRequest : public NonreflectableMessage<MysqlRequest> {
public:
    MysqlRequest();
    MysqlRequest(const MysqlTransaction* tx);
    MysqlRequest(MysqlStatement* stmt);
    MysqlRequest(const MysqlTransaction* tx, MysqlStatement* stmt);
    ~MysqlRequest() override;
    MysqlRequest(const MysqlRequest& from);
    inline MysqlRequest& operator=(const MysqlRequest& from) { __builtin_trap() /* STUB: not implemented */; }
    void Swap(MysqlRequest* other);

    // Serialize the request into `buf'. Return true on success.
    bool SerializeTo(butil::IOBuf* buf) const;

    // Protobuf methods.
    void MergeFrom(const MysqlRequest& from) override;
    void Clear() override;

    size_t ByteSizeLong() const override;
    int GetCachedSize() const PB_425_OVERRIDE { __builtin_trap() /* STUB: not implemented */; }

    // call query command
    bool Query(const butil::StringPiece& command);
    // add statement params
    bool AddParam(int8_t p);
    bool AddParam(uint8_t p);
    bool AddParam(int16_t p);
    bool AddParam(uint16_t p);
    bool AddParam(int32_t p);
    bool AddParam(uint32_t p);
    bool AddParam(int64_t p);
    bool AddParam(uint64_t p);
    bool AddParam(float p);
    bool AddParam(double p);
    bool AddParam(const butil::StringPiece& p);

    // True if previous command failed.
    bool has_error() const { __builtin_trap() /* STUB: not implemented */; }

    const MysqlTransaction* tx() const { __builtin_trap() /* STUB: not implemented */; }

    MysqlStatementStub* stmt() const { __builtin_trap() /* STUB: not implemented */; }

    void Print(std::ostream&) const;

private:
    void SharedCtor();
    void SharedDtor();
    void SetCachedSize(int size) const PB_425_OVERRIDE;

    bool _has_command;            // request has command
    bool _has_error;              // previous AddCommand had error
    butil::IOBuf _buf;            // the serialized request.
    mutable int _cached_size_;    // ByteSize
    const MysqlTransaction* _tx;  // transaction
    MysqlStatementStub* _stmt;    // statement
    uint16_t _param_index;        // statement param index
};

// Response from Mysql.
// Notice that a MysqlResponse instance may contain multiple replies
// due to pipelining.
class MysqlResponse : public NonreflectableMessage<MysqlResponse> {
public:
    MysqlResponse();
    ~MysqlResponse() override;
    // MysqlResponse does not support deep copy: MergeFrom() is a CHECK-fail
    // (see mysql.cpp), so CopyFrom()/copy-construction would silently drop all
    // parsed replies. Make the class explicitly non-copyable.
    MysqlResponse(const MysqlResponse& from) = delete;
    MysqlResponse& operator=(const MysqlResponse& from) = delete;
    void Swap(MysqlResponse* other);
    // Parse and consume intact replies from the buf, actual reply size may less then max_count, if
    // some command execute failed
    // Returns PARSE_OK on success.
    // Returns PARSE_ERROR_NOT_ENOUGH_DATA if data in `buf' is not enough to parse.
    // Returns PARSE_ERROR_ABSOLUTELY_WRONG if the parsing
    // failed.
    ParseError ConsumePartialIOBuf(butil::IOBuf& buf, bool is_auth, MysqlStmtType stmt_type);

    // Number of replies in this response.
    // (May have more than one reply due to pipeline)
    size_t reply_size() const { __builtin_trap() /* STUB: not implemented */; }

    const MysqlReply& reply(size_t index) const { __builtin_trap() /* STUB: not implemented */; }
    // implements Message ----------------------------------------------

    void MergeFrom(const MysqlResponse& from) override;
    void Clear() override;
    bool IsInitialized() const PB_527_OVERRIDE;

    size_t ByteSizeLong() const override;
    int GetCachedSize() const PB_425_OVERRIDE { __builtin_trap() /* STUB: not implemented */; }

private:
    void SharedCtor();
    void SharedDtor();
    void SetCachedSize(int size) const PB_425_OVERRIDE;

    MysqlReply _first_reply;
    std::vector<MysqlReply*> _other_replies;
    butil::Arena _arena;
    size_t _nreply;
    mutable int _cached_size_;
};

std::ostream& operator<<(std::ostream& os, const MysqlRequest&);
std::ostream& operator<<(std::ostream& os, const MysqlResponse&);

}  // namespace brpc

#endif  // BRPC_MYSQL_H
