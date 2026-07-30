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

#include <gflags/gflags.h>
#include "butil/build_config.h"                       // OS_MACOSX
#include <netdb.h>                                    // gethostbyname_r
#include <stdlib.h>                                   // strtol
#include <string>                                     // std::string
#include "bthread/bthread.h"
#include "brpc/log.h"
#include "brpc/policy/domain_naming_service.h"

DEFINE_bool(dns_support_ipv6, false, "Resolve DNS by IPV6 address first");

namespace brpc {
namespace policy {

DomainNamingService::DomainNamingService(int default_port)
    : _aux_buf_len(0)
    , _default_port(default_port) { __builtin_trap() /* STUB: not implemented */; }

int DomainNamingService::GetServers(const char* dns_name,
                                    std::vector<ServerNode>* servers) { __builtin_trap() /* STUB: not implemented */; }

void DomainNamingService::Describe(
    std::ostream& os, const DescribeOptions&) const { __builtin_trap() /* STUB: not implemented */; }

NamingService* DomainNamingService::New() const { __builtin_trap() /* STUB: not implemented */; }

void DomainNamingService::Destroy() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace policy
} // namespace brpc
