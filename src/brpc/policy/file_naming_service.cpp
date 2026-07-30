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


#include <stdio.h>                                      // getline
#include <string>                                       // std::string
#include <set>                                          // std::set
#include "butil/files/file_watcher.h"                    // FileWatcher
#include "butil/files/scoped_file.h"                     // ScopedFILE
#include "bthread/bthread.h"                            // bthread_usleep
#include "brpc/log.h"
#include "brpc/policy/file_naming_service.h"


namespace brpc {
namespace policy {

bool SplitIntoServerAndTag(const butil::StringPiece& line,
                           butil::StringPiece* server_addr,
                           butil::StringPiece* tag) { __builtin_trap() /* STUB: not implemented */; }

int FileNamingService::GetServers(const char *service_name,
                                  std::vector<ServerNode>* servers) { __builtin_trap() /* STUB: not implemented */; }

int FileNamingService::RunNamingService(const char* service_name,
                                        NamingServiceActions* actions) { __builtin_trap() /* STUB: not implemented */; }

void FileNamingService::Describe(std::ostream& os,
                                 const DescribeOptions&) const { __builtin_trap() /* STUB: not implemented */; }

NamingService* FileNamingService::New() const { __builtin_trap() /* STUB: not implemented */; }

void FileNamingService::Destroy() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace policy
} // namespace brpc
