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


#include <ostream>
#include <iomanip>
#include <netinet/tcp.h>
#include <gflags/gflags.h>
#include "brpc/closure_guard.h"        // ClosureGuard
#include "brpc/controller.h"           // Controller
#include "brpc/socket_map.h"           // SocketMapList
#include "brpc/acceptor.h"             // Acceptor
#include "brpc/server.h"
#include "brpc/nshead_service.h"
#include "brpc/builtin/common.h"
#include "brpc/builtin/connections_service.h"


namespace brpc {

int64_t GetChannelConnectionCount();

DEFINE_bool(show_hostname_instead_of_ip, false,
            "/connections shows hostname instead of ip");
BRPC_VALIDATE_GFLAG(show_hostname_instead_of_ip, PassValidate);

DEFINE_int32(max_shown_connections, 1024,
             "Print stats of at most so many connections (soft limit)");

// NOTE: The returned string must be 3-char wide in text mode.
inline const char* SSLStateToYesNo(SSLState s, bool use_html) { __builtin_trap() /* STUB: not implemented */; }

struct NameOfPoint {
    explicit NameOfPoint(const butil::EndPoint& pt_) : pt(pt_) { __builtin_trap() /* STUB: not implemented */; }
    butil::EndPoint pt;
};

std::ostream& operator<<(std::ostream& os, const NameOfPoint& nop) { __builtin_trap() /* STUB: not implemented */; }

inline bool EndsWith(const std::string& str, const char* suffix) { __builtin_trap() /* STUB: not implemented */; }

static std::string BriefName(const std::string& cname) { __builtin_trap() /* STUB: not implemented */; }

void ConnectionsService::PrintConnections(
    std::ostream& os, const std::vector<SocketId>& conns,
    bool use_html, const Server* server, bool is_channel_conn) const { __builtin_trap() /* STUB: not implemented */; }

void ConnectionsService::default_method(
    ::google::protobuf::RpcController* cntl_base,
    const ::brpc::ConnectionsRequest*,
    ::brpc::ConnectionsResponse*,
    ::google::protobuf::Closure* done) { __builtin_trap() /* STUB: not implemented */; }

void ConnectionsService::GetTabInfo(TabInfoList* info_list) const { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
