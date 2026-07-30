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

#include <vector>
#include <gflags/gflags.h>
#include "butil/logging.h"
#include "brpc/socket.h"
#include "brpc/policy/mysql/mysql_statement.h"

namespace brpc {
DEFINE_int32(mysql_statement_map_size,
             100,
             "Mysql statement map size, usually equal to max bthread number");

MysqlStatementUniquePtr NewMysqlStatement(const Channel& channel, const butil::StringPiece& str) { __builtin_trap() /* STUB: not implemented */; }

uint32_t MysqlStatement::StatementId(SocketId socket_id) const { __builtin_trap() /* STUB: not implemented */; }

void MysqlStatement::SetStatementId(SocketId socket_id, uint32_t stmt_id) { __builtin_trap() /* STUB: not implemented */; }

namespace {
// Count only top-level placeholder '?' in a SQL statement, skipping any '?'
// that appears inside a single-quoted / double-quoted / backtick-quoted
// literal, or inside a -- , # , or /* */ comment. This mirrors how a SQL
// lexer treats quoting so a valid statement containing a literal '?'
// (e.g. WHERE name = '?') is not miscounted and wrongly rejected on prepare.
uint16_t CountPlaceholders(const std::string& s) { __builtin_trap() /* STUB: not implemented */; }
}  // namespace

void MysqlStatement::Init(const Channel& channel) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace brpc
