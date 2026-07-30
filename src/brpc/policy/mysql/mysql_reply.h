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

#ifndef BRPC_MYSQL_REPLY_H
#define BRPC_MYSQL_REPLY_H

#include "butil/iobuf.h"  // butil::IOBuf
#include "butil/arena.h"
#include "butil/sys_byteorder.h"
#include "butil/logging.h"  // LOG()
#include "brpc/parse_result.h"
#include "brpc/policy/mysql/mysql_common.h"

namespace brpc {

class CheckParsed {
public:
    CheckParsed() : _is_parsed(false) { __builtin_trap() /* STUB: not implemented */; }
    bool is_parsed() const { __builtin_trap() /* STUB: not implemented */; }
    void set_parsed() { __builtin_trap() /* STUB: not implemented */; }

private:
    bool _is_parsed;
};

enum MysqlRspType : uint8_t {
    MYSQL_RSP_OK = 0x00,
    MYSQL_RSP_ERROR = 0xFF,
    MYSQL_RSP_RESULTSET = 0x01,
    MYSQL_RSP_EOF = 0xFE,
    MYSQL_RSP_AUTH = 0xFB,            // add for mysql auth
    MYSQL_RSP_PREPARE_OK = 0xFC,      // add for prepared statement
    MYSQL_RSP_UNKNOWN = 0xFD,         // add for other case
    MYSQL_RSP_AUTH_MORE_DATA = 0xFA,  // add for caching_sha2_password auth
};

const char* MysqlRspTypeToString(MysqlRspType);

class MysqlReply {
public:
    // Mysql Auth package
    class Auth : private CheckParsed {
    public:
        Auth();
        uint8_t protocol() const;
        butil::StringPiece version() const;
        uint32_t thread_id() const;
        butil::StringPiece salt() const;
        uint16_t capability() const;
        uint8_t collation() const;
        uint16_t status() const;
        uint16_t extended_capability() const;
        uint8_t auth_plugin_length() const;
        butil::StringPiece salt2() const;
        butil::StringPiece auth_plugin() const;

    private:
        ParseError Parse(butil::IOBuf& buf, butil::Arena* arena);

        DISALLOW_COPY_AND_ASSIGN(Auth);
        friend class MysqlReply;

        uint8_t _protocol;
        butil::StringPiece _version;
        uint32_t _thread_id;
        butil::StringPiece _salt;
        uint16_t _capability;
        uint8_t _collation;
        uint16_t _status;
        uint16_t _extended_capability;
        uint8_t _auth_plugin_length;
        butil::StringPiece _salt2;
        butil::StringPiece _auth_plugin;
    };
    // Mysql AuthMoreData package (0x01) sent during caching_sha2_password
    // authentication.  Exposes the raw bytes that follow the 0x01 tag, e.g.
    // a single status byte (0x03 fast-auth-success / 0x04 full-auth-required)
    // or the server's PEM-encoded RSA public key.
    class AuthMoreData : private CheckParsed {
    public:
        AuthMoreData();
        // Bytes after the 0x01 tag (status byte or PEM public key).
        butil::StringPiece data() const;
        // Sequence id of this packet's header.  The client's follow-up
        // packet must carry seq+1 (MySQL packet sequence rule).
        uint8_t seq() const;

    private:
        ParseError Parse(butil::IOBuf& buf, butil::Arena* arena);

        DISALLOW_COPY_AND_ASSIGN(AuthMoreData);
        friend class MysqlReply;

        butil::StringPiece _data;
        uint8_t _seq;
    };
    // Mysql Prepared Statement Ok
    class Column;
    // Mysql Eof package
    class Eof : private CheckParsed {
    public:
        Eof();
        uint16_t warning() const;
        uint16_t status() const;

    private:
        ParseError Parse(butil::IOBuf& buf);

        DISALLOW_COPY_AND_ASSIGN(Eof);
        friend class MysqlReply;

        uint16_t _warning;
        uint16_t _status;
    };
    // Mysql PrepareOk package
    class PrepareOk : private CheckParsed {
    public:
        PrepareOk();
        uint32_t stmt_id() const;
        uint16_t column_count() const;
        uint16_t param_count() const;
        uint16_t warning() const;
        const Column& param(uint16_t index) const;
        const Column& column(uint16_t index) const;

    private:
        ParseError Parse(butil::IOBuf& buf, butil::Arena* arena);

        DISALLOW_COPY_AND_ASSIGN(PrepareOk);
        friend class MysqlReply;

        class Header : private CheckParsed {
        public:
            Header() : _stmt_id(0), _column_count(0), _param_count(0), _warning(0) { __builtin_trap() /* STUB: not implemented */; }
            uint32_t _stmt_id;
            uint16_t _column_count;
            uint16_t _param_count;
            uint16_t _warning;
            ParseError Parse(butil::IOBuf& buf);
        };
        Header _header;
        Column* _params;
        Eof _eof1;
        Column* _columns;
        Eof _eof2;
    };
    // Mysql Ok package
    class Ok : private CheckParsed {
    public:
        Ok();
        uint64_t affect_row() const;
        uint64_t index() const;
        uint16_t status() const;
        uint16_t warning() const;
        butil::StringPiece msg() const;

    private:
        ParseError Parse(butil::IOBuf& buf, butil::Arena* arena);

        DISALLOW_COPY_AND_ASSIGN(Ok);
        friend class MysqlReply;

        uint64_t _affect_row;
        uint64_t _index;
        uint16_t _status;
        uint16_t _warning;
        butil::StringPiece _msg;
    };
    // Mysql Error package
    class Error : private CheckParsed {
    public:
        Error();
        uint16_t errcode() const;
        butil::StringPiece status() const;
        butil::StringPiece msg() const;

    private:
        ParseError Parse(butil::IOBuf& buf, butil::Arena* arena);

        DISALLOW_COPY_AND_ASSIGN(Error);
        friend class MysqlReply;

        uint16_t _errcode;
        butil::StringPiece _status;
        butil::StringPiece _msg;
    };
    // Mysql Column
    class Column : private CheckParsed {
    public:
        Column();
        butil::StringPiece catalog() const;
        butil::StringPiece database() const;
        butil::StringPiece table() const;
        butil::StringPiece origin_table() const;
        butil::StringPiece name() const;
        butil::StringPiece origin_name() const;
        uint16_t charset() const;
        uint32_t length() const;
        MysqlFieldType type() const;
        MysqlFieldFlag flag() const;
        uint8_t decimal() const;

    private:
        ParseError Parse(butil::IOBuf& buf, butil::Arena* arena);

        DISALLOW_COPY_AND_ASSIGN(Column);
        friend class MysqlReply;

        butil::StringPiece _catalog;
        butil::StringPiece _database;
        butil::StringPiece _table;
        butil::StringPiece _origin_table;
        butil::StringPiece _name;
        butil::StringPiece _origin_name;
        uint16_t _charset;
        uint32_t _length;
        MysqlFieldType _type;
        MysqlFieldFlag _flag;
        uint8_t _decimal;
    };
    // Mysql Field
    class Field : private CheckParsed {
    public:
        Field();
        int8_t stiny() const;
        uint8_t tiny() const;
        int16_t ssmall() const;
        uint16_t small() const;
        int32_t sinteger() const;
        uint32_t integer() const;
        int64_t sbigint() const;
        uint64_t bigint() const;
        float float32() const;
        double float64() const;
        butil::StringPiece string() const;
        bool is_stiny() const;
        bool is_tiny() const;
        bool is_ssmall() const;
        bool is_small() const;
        bool is_sinteger() const;
        bool is_integer() const;
        bool is_sbigint() const;
        bool is_bigint() const;
        bool is_float32() const;
        bool is_float64() const;
        bool is_string() const;
        bool is_nil() const;

    private:
        ParseError Parse(butil::IOBuf& buf, const MysqlReply::Column* column, butil::Arena* arena);
        ParseError Parse(butil::IOBuf& buf,
                         const MysqlReply::Column* column,
                         uint64_t column_index,
                         uint64_t column_number,
                         const uint8_t* null_mask,
                         butil::Arena* arena);
        ParseError ParseBinaryTime(butil::IOBuf& buf,
                                   const MysqlReply::Column* column,
                                   butil::StringPiece& str,
                                   butil::Arena* arena);
        ParseError ParseBinaryDataTime(butil::IOBuf& buf,
                                       const MysqlReply::Column* column,
                                       butil::StringPiece& str,
                                       butil::Arena* arena);
        ParseError ParseMicrosecs(butil::IOBuf& buf, uint8_t decimal, char* d);
        DISALLOW_COPY_AND_ASSIGN(Field);
        friend class MysqlReply;

        union {
            int8_t stiny;
            uint8_t tiny;
            int16_t ssmall;
            uint16_t small;
            int32_t sinteger;
            uint32_t integer;
            int64_t sbigint;
            uint64_t bigint;
            float float32;
            double float64;
            butil::StringPiece str;
        } _data = {.str = NULL};
        MysqlFieldType _type;
        bool _unsigned;
        bool _is_nil;
    };
    // Mysql Row
    class Row : private CheckParsed {
    public:
        Row();
        uint64_t field_count() const;
        const Field& field(const uint64_t index) const;

    private:
        ParseError Parse(butil::IOBuf& buf,
                         const Column* columns,
                         uint64_t column_number,
                         Field* fields,
                         bool binary,
                         butil::Arena* arena);

        DISALLOW_COPY_AND_ASSIGN(Row);
        friend class MysqlReply;

        Field* _fields;
        uint64_t _field_count;
        Row* _next;
    };

public:
    MysqlReply();
    ParseError ConsumePartialIOBuf(butil::IOBuf& buf,
                                   butil::Arena* arena,
                                   bool is_auth,
                                   MysqlStmtType stmt_type,
                                   bool* more_results);
    void Swap(MysqlReply& other);
    void Print(std::ostream& os) const;
    // response type
    MysqlRspType type() const;
    // get auth
    const Auth& auth() const;
    // get auth-more-data (caching_sha2_password)
    const AuthMoreData& auth_more_data() const;
    const Ok& ok() const;
    const PrepareOk& prepare_ok() const;
    const Error& error() const;
    const Eof& eof() const;
    // get column number
    uint64_t column_count() const;
    // get one column
    const Column& column(const uint64_t index) const;
    // get row number
    uint64_t row_count() const;
    // get one row
    const Row& next() const;
    bool is_auth() const;
    bool is_auth_more_data() const;
    bool is_ok() const;
    bool is_prepare_ok() const;
    bool is_error() const;
    bool is_eof() const;
    bool is_resultset() const;

private:
    // Mysql result set header
    struct ResultSetHeader : private CheckParsed {
        ResultSetHeader() : _column_count(0), _extra_msg(0) { __builtin_trap() /* STUB: not implemented */; }
        ParseError Parse(butil::IOBuf& buf);
        uint64_t _column_count;
        uint64_t _extra_msg;

    private:
        DISALLOW_COPY_AND_ASSIGN(ResultSetHeader);
    };
    // Mysql result set
    struct ResultSet : private CheckParsed {
        ResultSet() : _columns(NULL), _row_count(0) { __builtin_trap() /* STUB: not implemented */; }
        ParseError Parse(butil::IOBuf& buf, butil::Arena* arena, bool binary);
        ResultSetHeader _header;
        Column* _columns;
        Eof _eof1;
        // row list begin
        Row* _first;
        Row* _last;
        Row* _cur;
        uint64_t _row_count;
        // row list end
        Eof _eof2;

    private:
        DISALLOW_COPY_AND_ASSIGN(ResultSet);
        Row _dummy;
    };
    // member values
    MysqlRspType _type;
    union {
        Auth* auth;
        AuthMoreData* auth_more_data;
        ResultSet* result_set;
        Ok* ok;
        PrepareOk* prepare_ok;
        Error* error;
        Eof* eof;
        uint64_t padding;  // For swapping, must cover all bytes.
    } _data;

    DISALLOW_COPY_AND_ASSIGN(MysqlReply);
};

// mysql reply
inline MysqlReply::MysqlReply() { __builtin_trap() /* STUB: not implemented */; }
inline void MysqlReply::Swap(MysqlReply& other) { __builtin_trap() /* STUB: not implemented */; }
inline std::ostream& operator<<(std::ostream& os, const MysqlReply& r) { __builtin_trap() /* STUB: not implemented */; }
inline MysqlRspType MysqlReply::type() const { __builtin_trap() /* STUB: not implemented */; }
inline const MysqlReply::Auth& MysqlReply::auth() const { __builtin_trap() /* STUB: not implemented */; }
inline const MysqlReply::AuthMoreData& MysqlReply::auth_more_data() const { __builtin_trap() /* STUB: not implemented */; }
inline const MysqlReply::PrepareOk& MysqlReply::prepare_ok() const { __builtin_trap() /* STUB: not implemented */; }
inline const MysqlReply::Ok& MysqlReply::ok() const { __builtin_trap() /* STUB: not implemented */; }
inline const MysqlReply::Error& MysqlReply::error() const { __builtin_trap() /* STUB: not implemented */; }
inline const MysqlReply::Eof& MysqlReply::eof() const { __builtin_trap() /* STUB: not implemented */; }
inline uint64_t MysqlReply::column_count() const { __builtin_trap() /* STUB: not implemented */; }
inline const MysqlReply::Column& MysqlReply::column(const uint64_t index) const { __builtin_trap() /* STUB: not implemented */; }
inline uint64_t MysqlReply::row_count() const { __builtin_trap() /* STUB: not implemented */; }
inline const MysqlReply::Row& MysqlReply::next() const { __builtin_trap() /* STUB: not implemented */; }
inline bool MysqlReply::is_auth() const { __builtin_trap() /* STUB: not implemented */; }
inline bool MysqlReply::is_auth_more_data() const { __builtin_trap() /* STUB: not implemented */; }
inline bool MysqlReply::is_prepare_ok() const { __builtin_trap() /* STUB: not implemented */; }
inline bool MysqlReply::is_ok() const { __builtin_trap() /* STUB: not implemented */; }
inline bool MysqlReply::is_error() const { __builtin_trap() /* STUB: not implemented */; }
inline bool MysqlReply::is_eof() const { __builtin_trap() /* STUB: not implemented */; }
inline bool MysqlReply::is_resultset() const { __builtin_trap() /* STUB: not implemented */; }
// mysql auth
inline MysqlReply::Auth::Auth()
    : _protocol(0),
      _thread_id(0),
      _capability(0),
      _collation(0),
      _status(0),
      _extended_capability(0),
      _auth_plugin_length(0) { __builtin_trap() /* STUB: not implemented */; }
inline uint8_t MysqlReply::Auth::protocol() const { __builtin_trap() /* STUB: not implemented */; }
inline butil::StringPiece MysqlReply::Auth::version() const { __builtin_trap() /* STUB: not implemented */; }
inline uint32_t MysqlReply::Auth::thread_id() const { __builtin_trap() /* STUB: not implemented */; }
inline butil::StringPiece MysqlReply::Auth::salt() const { __builtin_trap() /* STUB: not implemented */; }
inline uint16_t MysqlReply::Auth::capability() const { __builtin_trap() /* STUB: not implemented */; }
inline uint8_t MysqlReply::Auth::collation() const { __builtin_trap() /* STUB: not implemented */; }
inline uint16_t MysqlReply::Auth::status() const { __builtin_trap() /* STUB: not implemented */; }
inline uint16_t MysqlReply::Auth::extended_capability() const { __builtin_trap() /* STUB: not implemented */; }
inline uint8_t MysqlReply::Auth::auth_plugin_length() const { __builtin_trap() /* STUB: not implemented */; }
inline butil::StringPiece MysqlReply::Auth::salt2() const { __builtin_trap() /* STUB: not implemented */; }
inline butil::StringPiece MysqlReply::Auth::auth_plugin() const { __builtin_trap() /* STUB: not implemented */; }
// mysql auth-more-data
inline MysqlReply::AuthMoreData::AuthMoreData() : _seq(0) { __builtin_trap() /* STUB: not implemented */; }
inline butil::StringPiece MysqlReply::AuthMoreData::data() const { __builtin_trap() /* STUB: not implemented */; }
inline uint8_t MysqlReply::AuthMoreData::seq() const { __builtin_trap() /* STUB: not implemented */; }
// mysql prepared statement ok
inline MysqlReply::PrepareOk::PrepareOk() : _params(NULL), _columns(NULL) { __builtin_trap() /* STUB: not implemented */; }
inline uint32_t MysqlReply::PrepareOk::stmt_id() const { __builtin_trap() /* STUB: not implemented */; }
inline uint16_t MysqlReply::PrepareOk::column_count() const { __builtin_trap() /* STUB: not implemented */; }
inline uint16_t MysqlReply::PrepareOk::param_count() const { __builtin_trap() /* STUB: not implemented */; }
inline uint16_t MysqlReply::PrepareOk::warning() const { __builtin_trap() /* STUB: not implemented */; }
inline const MysqlReply::Column& MysqlReply::PrepareOk::param(uint16_t index) const { __builtin_trap() /* STUB: not implemented */; }
inline const MysqlReply::Column& MysqlReply::PrepareOk::column(uint16_t index) const { __builtin_trap() /* STUB: not implemented */; }
// mysql reply ok
inline MysqlReply::Ok::Ok() : _affect_row(0), _index(0), _status(0), _warning(0) { __builtin_trap() /* STUB: not implemented */; }
inline uint64_t MysqlReply::Ok::affect_row() const { __builtin_trap() /* STUB: not implemented */; }
inline uint64_t MysqlReply::Ok::index() const { __builtin_trap() /* STUB: not implemented */; }
inline uint16_t MysqlReply::Ok::status() const { __builtin_trap() /* STUB: not implemented */; }
inline uint16_t MysqlReply::Ok::warning() const { __builtin_trap() /* STUB: not implemented */; }
inline butil::StringPiece MysqlReply::Ok::msg() const { __builtin_trap() /* STUB: not implemented */; }
// mysql reply error
inline MysqlReply::Error::Error() : _errcode(0) { __builtin_trap() /* STUB: not implemented */; }
inline uint16_t MysqlReply::Error::errcode() const { __builtin_trap() /* STUB: not implemented */; }
inline butil::StringPiece MysqlReply::Error::status() const { __builtin_trap() /* STUB: not implemented */; }
inline butil::StringPiece MysqlReply::Error::msg() const { __builtin_trap() /* STUB: not implemented */; }
// mysql reply eof
inline MysqlReply::Eof::Eof() : _warning(0), _status(0) { __builtin_trap() /* STUB: not implemented */; }
inline uint16_t MysqlReply::Eof::warning() const { __builtin_trap() /* STUB: not implemented */; }
inline uint16_t MysqlReply::Eof::status() const { __builtin_trap() /* STUB: not implemented */; }
// mysql reply column
inline MysqlReply::Column::Column() : _length(0), _type(MYSQL_FIELD_TYPE_NULL), _decimal(0) { __builtin_trap() /* STUB: not implemented */; }
inline butil::StringPiece MysqlReply::Column::catalog() const { __builtin_trap() /* STUB: not implemented */; }
inline butil::StringPiece MysqlReply::Column::database() const { __builtin_trap() /* STUB: not implemented */; }
inline butil::StringPiece MysqlReply::Column::table() const { __builtin_trap() /* STUB: not implemented */; }
inline butil::StringPiece MysqlReply::Column::origin_table() const { __builtin_trap() /* STUB: not implemented */; }
inline butil::StringPiece MysqlReply::Column::name() const { __builtin_trap() /* STUB: not implemented */; }
inline butil::StringPiece MysqlReply::Column::origin_name() const { __builtin_trap() /* STUB: not implemented */; }
inline uint16_t MysqlReply::Column::charset() const { __builtin_trap() /* STUB: not implemented */; }
inline uint32_t MysqlReply::Column::length() const { __builtin_trap() /* STUB: not implemented */; }
inline MysqlFieldType MysqlReply::Column::type() const { __builtin_trap() /* STUB: not implemented */; }
inline MysqlFieldFlag MysqlReply::Column::flag() const { __builtin_trap() /* STUB: not implemented */; }
inline uint8_t MysqlReply::Column::decimal() const { __builtin_trap() /* STUB: not implemented */; }
// mysql reply row
inline MysqlReply::Row::Row() : _fields(NULL), _field_count(0), _next(NULL) { __builtin_trap() /* STUB: not implemented */; }
inline uint64_t MysqlReply::Row::field_count() const { __builtin_trap() /* STUB: not implemented */; }
inline const MysqlReply::Field& MysqlReply::Row::field(const uint64_t index) const { __builtin_trap() /* STUB: not implemented */; }
// mysql reply field
inline MysqlReply::Field::Field()
    : _type(MYSQL_FIELD_TYPE_NULL), _unsigned(false), _is_nil(false) { __builtin_trap() /* STUB: not implemented */; }
inline int8_t MysqlReply::Field::stiny() const { __builtin_trap() /* STUB: not implemented */; }
inline uint8_t MysqlReply::Field::tiny() const { __builtin_trap() /* STUB: not implemented */; }
inline int16_t MysqlReply::Field::ssmall() const { __builtin_trap() /* STUB: not implemented */; }
inline uint16_t MysqlReply::Field::small() const { __builtin_trap() /* STUB: not implemented */; }
inline int32_t MysqlReply::Field::sinteger() const { __builtin_trap() /* STUB: not implemented */; }
inline uint32_t MysqlReply::Field::integer() const { __builtin_trap() /* STUB: not implemented */; }
inline int64_t MysqlReply::Field::sbigint() const { __builtin_trap() /* STUB: not implemented */; }
inline uint64_t MysqlReply::Field::bigint() const { __builtin_trap() /* STUB: not implemented */; }
inline float MysqlReply::Field::float32() const { __builtin_trap() /* STUB: not implemented */; }
inline double MysqlReply::Field::float64() const { __builtin_trap() /* STUB: not implemented */; }
inline butil::StringPiece MysqlReply::Field::string() const { __builtin_trap() /* STUB: not implemented */; }
inline bool MysqlReply::Field::is_stiny() const { __builtin_trap() /* STUB: not implemented */; }
inline bool MysqlReply::Field::is_tiny() const { __builtin_trap() /* STUB: not implemented */; }
inline bool MysqlReply::Field::is_ssmall() const { __builtin_trap() /* STUB: not implemented */; }
inline bool MysqlReply::Field::is_small() const { __builtin_trap() /* STUB: not implemented */; }
inline bool MysqlReply::Field::is_sinteger() const { __builtin_trap() /* STUB: not implemented */; }
inline bool MysqlReply::Field::is_integer() const { __builtin_trap() /* STUB: not implemented */; }
inline bool MysqlReply::Field::is_sbigint() const { __builtin_trap() /* STUB: not implemented */; }
inline bool MysqlReply::Field::is_bigint() const { __builtin_trap() /* STUB: not implemented */; }
inline bool MysqlReply::Field::is_float32() const { __builtin_trap() /* STUB: not implemented */; }
inline bool MysqlReply::Field::is_float64() const { __builtin_trap() /* STUB: not implemented */; }
inline bool MysqlReply::Field::is_string() const { __builtin_trap() /* STUB: not implemented */; }
inline bool MysqlReply::Field::is_nil() const { __builtin_trap() /* STUB: not implemented */; }

}  // namespace brpc

#endif  // BRPC_MYSQL_REPLY_H
