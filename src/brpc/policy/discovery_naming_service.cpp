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
#include "butil/third_party/rapidjson/document.h"
#include "butil/third_party/rapidjson/memorybuffer.h"
#include "butil/third_party/rapidjson/writer.h"
#include "butil/string_printf.h"
#include "butil/strings/string_split.h"
#include "butil/fast_rand.h"
#include "bthread/bthread.h"
#include "brpc/channel.h"
#include "brpc/controller.h"
#include "brpc/policy/discovery_naming_service.h"

namespace brpc {
namespace policy {

#ifdef BILIBILI_INTERNAL
# define DEFAULT_DISCOVERY_API_ADDR "http://api.bilibili.co/discovery/nodes"
#else
# define DEFAULT_DISCOVERY_API_ADDR ""
#endif

DEFINE_string(discovery_api_addr, DEFAULT_DISCOVERY_API_ADDR, "The address of discovery api");
DEFINE_int32(discovery_timeout_ms, 3000, "Timeout for discovery requests");
DEFINE_string(discovery_env, "prod", "Environment of services");
DEFINE_string(discovery_status, "1", "Status of services. 1 for ready, 2 for not ready, 3 for all");
DEFINE_string(discovery_zone, "", "Zone of services");
DEFINE_int32(discovery_renew_interval_s, 30, "The interval between two consecutive renews");
DEFINE_int32(discovery_reregister_threshold, 3, "The renew error threshold beyond"
        " which Register would be called again");

static pthread_once_t s_init_discovery_channel_once = PTHREAD_ONCE_INIT;
static Channel* s_discovery_channel = NULL;

static int ListDiscoveryNodes(const char* discovery_api_addr, std::string* servers) { __builtin_trap() /* STUB: not implemented */; }

static void NewDiscoveryChannel() { __builtin_trap() /* STUB: not implemented */; }

inline Channel* GetOrNewDiscoveryChannel() { __builtin_trap() /* STUB: not implemented */; }

bool DiscoveryRegisterParam::IsValid() const { __builtin_trap() /* STUB: not implemented */; }

DiscoveryClient::DiscoveryClient()
    : _th(INVALID_BTHREAD)
    , _registered(false) { __builtin_trap() /* STUB: not implemented */; }

DiscoveryClient::~DiscoveryClient() { __builtin_trap() /* STUB: not implemented */; }

static int ParseCommonResult(const butil::IOBuf& buf, std::string* error_text) { __builtin_trap() /* STUB: not implemented */; }

int DiscoveryClient::DoRenew() const { __builtin_trap() /* STUB: not implemented */; }

void* DiscoveryClient::PeriodicRenew(void* arg) { __builtin_trap() /* STUB: not implemented */; }

int DiscoveryClient::Register(const DiscoveryRegisterParam& params) { __builtin_trap() /* STUB: not implemented */; }

int DiscoveryClient::DoRegister() { __builtin_trap() /* STUB: not implemented */; }

int DiscoveryClient::DoCancel() const { __builtin_trap() /* STUB: not implemented */; }

// ========== DiscoveryNamingService =============

int DiscoveryNamingService::GetServers(const char* service_name,
                                       std::vector<ServerNode>* servers) { __builtin_trap() /* STUB: not implemented */; }

void DiscoveryNamingService::Describe(std::ostream& os,
                                      const DescribeOptions&) const { __builtin_trap() /* STUB: not implemented */; }

NamingService* DiscoveryNamingService::New() const { __builtin_trap() /* STUB: not implemented */; }

void DiscoveryNamingService::Destroy() { __builtin_trap() /* STUB: not implemented */; }


} // namespace policy
} // namespace brpc
