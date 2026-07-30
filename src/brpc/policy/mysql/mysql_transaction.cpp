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

#include <sstream>
#include "butil/logging.h"  // LOG()
#include "brpc/policy/mysql/mysql_transaction.h"
#include "brpc/policy/mysql/mysql.h"
#include "brpc/socket.h"
#include "brpc/details/controller_private_accessor.h"

namespace brpc {
// mysql transaction isolation level string
const char* mysql_isolation_level[] = {
    "REPEATABLE READ", "READ COMMITTED", "READ UNCOMMITTED", "SERIALIZABLE"};

SocketId MysqlTransaction::GetSocketId() const { __builtin_trap() /* STUB: not implemented */; }

bool MysqlTransaction::DoneTransaction(const char* command) { __builtin_trap() /* STUB: not implemented */; }

MysqlTransactionUniquePtr NewMysqlTransaction(Channel& channel,
                                              const MysqlTransactionOptions& opts) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace brpc
