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
//
// Author(s): Yang,Liming <yangliming01@baidu.com>

#include <vector>
#include "brpc/policy/mysql/mysql_authenticator.h"
#include "brpc/policy/mysql/mysql_auth_scramble.h"
#include "brpc/policy/mysql/mysql_command.h"
#include "brpc/policy/mysql/mysql_reply.h"
#include "brpc/policy/mysql/mysql_common.h"
#include "butil/base64.h"
#include "butil/iobuf.h"
#include "butil/logging.h"  // LOG()
#include "butil/sys_byteorder.h"

namespace brpc {
namespace policy {

namespace {
const butil::StringPiece mysql_native_password("mysql_native_password");
const butil::StringPiece caching_sha2_password("caching_sha2_password");
const char* auth_param_delim = "\t";
bool MysqlHandleParams(const butil::StringPiece& params, std::string* param_cmd) { __builtin_trap() /* STUB: not implemented */; }
};  // namespace

// user + "\t" + password + "\t" + schema + "\t" + collation + "\t" + param
bool MysqlAuthenticator::SerializeToString(std::string* str) const { __builtin_trap() /* STUB: not implemented */; }

void MysqlParseAuthenticator(const butil::StringPiece& raw,
                             std::string* user,
                             std::string* password,
                             std::string* schema,
                             std::string* collation) { __builtin_trap() /* STUB: not implemented */; }

void MysqlParseParams(const butil::StringPiece& raw, std::string* params) { __builtin_trap() /* STUB: not implemented */; }

int MysqlPackAuthenticator(const MysqlReply::Auth& auth,
                           const butil::StringPiece& user,
                           const butil::StringPiece& password,
                           const butil::StringPiece& schema,
                           const butil::StringPiece& collation,
                           std::string* auth_cmd) { __builtin_trap() /* STUB: not implemented */; }

int MysqlPackParams(const butil::StringPiece& params, std::string* param_cmd) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace policy
}  // namespace brpc
