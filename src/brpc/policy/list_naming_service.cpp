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


#include <stdlib.h>                                   // strtol
#include <string>                                     // std::string
#include <set>                                        // std::set
#include "butil/string_splitter.h"                     // StringSplitter
#include "brpc/log.h"
#include "brpc/policy/list_naming_service.h"


namespace brpc {
namespace policy {

// Defined in file_naming_service.cpp
bool SplitIntoServerAndTag(const butil::StringPiece& line,
                           butil::StringPiece* server_addr,
                           butil::StringPiece* tag);

int ParseServerList(const char* service_name,
                    std::vector<ServerNode>* servers) { __builtin_trap() /* STUB: not implemented */; }

int ListNamingService::GetServers(const char *service_name,
                                  std::vector<ServerNode>* servers) { __builtin_trap() /* STUB: not implemented */; }

int ListNamingService::RunNamingService(const char* service_name,
                                        NamingServiceActions* actions) { __builtin_trap() /* STUB: not implemented */; }

void ListNamingService::Describe(
    std::ostream& os, const DescribeOptions&) const { __builtin_trap() /* STUB: not implemented */; }

NamingService* ListNamingService::New() const { __builtin_trap() /* STUB: not implemented */; }

void ListNamingService::Destroy() { __builtin_trap() /* STUB: not implemented */; }

int DomainListNamingService::GetServers(const char* service_name,
                                        std::vector<ServerNode>* servers) { __builtin_trap() /* STUB: not implemented */; }

void DomainListNamingService::Describe(std::ostream& os,
                                       const DescribeOptions&) const { __builtin_trap() /* STUB: not implemented */; }

NamingService* DomainListNamingService::New() const { __builtin_trap() /* STUB: not implemented */; }

void DomainListNamingService::Destroy() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace policy
} // namespace brpc
