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

#include "nacos_naming_service.h"

#include <gflags/gflags.h>

#include <set>

#include "brpc/http_status_code.h"
#include "brpc/log.h"
#include "butil/iobuf.h"
#include "butil/logging.h"
#include "butil/third_party/rapidjson/document.h"

namespace brpc {
namespace policy {

DEFINE_string(nacos_address, "",
              "The query string of request nacos for discovering service.");
DEFINE_string(nacos_service_discovery_path, "/nacos/v1/ns/instance/list",
              "The url path for discovering service.");
DEFINE_string(nacos_service_auth_path, "/nacos/v1/auth/login",
              "The url path for authentiction.");
DEFINE_int32(nacos_connect_timeout_ms, 200,
             "Timeout for creating connections to nacos in milliseconds");
DEFINE_string(nacos_username, "", "nacos username");
DEFINE_string(nacos_password, "", "nacos password");
DEFINE_string(nacos_load_balancer, "rr", "nacos load balancer name");

int NacosNamingService::Connect() { __builtin_trap() /* STUB: not implemented */; }

int NacosNamingService::RefreshAccessToken(const char *service_name) { __builtin_trap() /* STUB: not implemented */; }

int NacosNamingService::GetServerNodes(const char *service_name,
                                       bool token_changed,
                                       std::vector<ServerNode> *nodes) { __builtin_trap() /* STUB: not implemented */; }

NacosNamingService::NacosNamingService()
    : _nacos_connected(false), _cache_ms(-1), _token_expire_time(0) { __builtin_trap() /* STUB: not implemented */; }

int NacosNamingService::GetNamingServiceAccessIntervalMs() const { __builtin_trap() /* STUB: not implemented */; }

int NacosNamingService::GetServers(const char *service_name,
                                   std::vector<ServerNode> *servers) { __builtin_trap() /* STUB: not implemented */; }

void NacosNamingService::Describe(std::ostream &os,
                                  const DescribeOptions &) const { __builtin_trap() /* STUB: not implemented */; }

NamingService *NacosNamingService::New() const { __builtin_trap() /* STUB: not implemented */; }

void NacosNamingService::Destroy() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace policy
}  // namespace brpc
