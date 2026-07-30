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

#include "butil/sys_byteorder.h"
#include "butil/logging.h"  // LOG()
#include "brpc/policy/mysql/mysql_command.h"
#include "brpc/policy/mysql/mysql_common.h"
#include "brpc/policy/mysql/mysql.h"

namespace brpc {

namespace {
const uint32_t max_allowed_packet = 67108864;
const uint32_t max_packet_size = 16777215;

template <class H, class F, class D>
butil::Status MakePacket(butil::IOBuf* outbuf, const H& head, const F& func, const D& data) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace

butil::Status MysqlMakeCommand(butil::IOBuf* outbuf,
                               const MysqlCommandType type,
                               const butil::StringPiece& command) { __builtin_trap() /* STUB: not implemented */; }

butil::Status MysqlMakeExecutePacket(butil::IOBuf* outbuf,
                                     uint32_t stmt_id,
                                     const butil::IOBuf& edata) { __builtin_trap() /* STUB: not implemented */; }

butil::Status MysqlMakeExecuteData(MysqlStatementStub* stmt,
                                   uint16_t index,
                                   const void* value,
                                   MysqlFieldType type,
                                   bool is_unsigned) { __builtin_trap() /* STUB: not implemented */; }

butil::Status MysqlMakeLongDataPacket(butil::IOBuf* outbuf,
                                      uint32_t stmt_id,
                                      uint16_t param_id,
                                      const butil::IOBuf& ldata) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace brpc
