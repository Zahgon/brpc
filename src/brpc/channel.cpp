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


#include <inttypes.h>
#include <google/protobuf/descriptor.h>
#include <gflags/gflags.h>
#include <memory>
#include "butil/time.h"                              // milliseconds_from_now
#include "butil/logging.h"
#include "butil/third_party/murmurhash3/murmurhash3.h"
#include "butil/strings/string_util.h"
#include "bthread/unstable.h"                        // bthread_timer_add
#include "brpc/socket_map.h"                         // SocketMapInsert
#include "brpc/compress.h"
#include "brpc/global.h"
#include "brpc/span.h"
#include "brpc/details/load_balancer_with_naming.h"
#include "brpc/controller.h"
#include "brpc/channel.h"
#include "brpc/serialized_request.h"
#include "brpc/serialized_response.h"
#include "brpc/details/usercode_backup_pool.h"       // TooManyUserCode
#include "brpc/rdma/rdma_helper.h"
#include "brpc/policy/esp_authenticator.h"
#include "brpc/transport_factory.h"
#include "brpc/details/controller_private_accessor.h"

namespace brpc {

DECLARE_bool(enable_rpcz);
DECLARE_bool(usercode_in_pthread);
DEFINE_string(health_check_path, "", "Http path of health check call."
    "By default health check succeeds if the server is connectable."
    "If this flag is set, health check is not completed until a http "
    "call to the path succeeds within -health_check_timeout_ms(to make "
    "sure the server functions well).");
DEFINE_int32(health_check_timeout_ms, 500, "The timeout for both establishing "
    "the connection and the http call to -health_check_path over the connection");

ChannelOptions::ChannelOptions()
    : connect_timeout_ms(200)
    , timeout_ms(500)
    , backup_request_ms(-1)
    , max_retry(3)
    , enable_circuit_breaker(false)
    , protocol(PROTOCOL_BAIDU_STD)
    , connection_type(CONNECTION_TYPE_UNKNOWN)
    , succeed_without_server(true)
    , log_succeed_without_server(true)
    , socket_mode(SOCKET_MODE_TCP)
    , auth(NULL)
    , backup_request_policy(NULL)
    , retry_policy(NULL)
    , ns_filter(NULL)
{ __builtin_trap() /* STUB: not implemented */; }

ChannelSSLOptions* ChannelOptions::mutable_ssl_options() { __builtin_trap() /* STUB: not implemented */; }

static ChannelSignature ComputeChannelSignature(const ChannelOptions& opt) { __builtin_trap() /* STUB: not implemented */; }

Channel::Channel(ProfilerLinker)
    : _server_id(INVALID_SOCKET_ID)
    , _serialize_request(NULL)
    , _pack_request(NULL)
    , _get_method_name(NULL)
    , _preferred_index(-1) { __builtin_trap() /* STUB: not implemented */; }

Channel::~Channel() { __builtin_trap() /* STUB: not implemented */; }


int Channel::InitChannelOptions(const ChannelOptions* options) { __builtin_trap() /* STUB: not implemented */; }

int Channel::Init(const char* server_addr_and_port,
                  const ChannelOptions* options) { __builtin_trap() /* STUB: not implemented */; }

int Channel::Init(const char* server_addr, int port,
                  const ChannelOptions* options) { __builtin_trap() /* STUB: not implemented */; }

static int CreateSocketSSLContext(const ChannelOptions& options,
                                  std::shared_ptr<SocketSSLContext>* ssl_ctx) { __builtin_trap() /* STUB: not implemented */; }

int Channel::Init(butil::EndPoint server_addr_and_port,
                  const ChannelOptions* options) { __builtin_trap() /* STUB: not implemented */; }

int Channel::InitSingle(const butil::EndPoint& server_addr_and_port,
                        const char* raw_server_address,
                        const ChannelOptions* options,
                        int raw_port) { __builtin_trap() /* STUB: not implemented */; }

int Channel::Init(const char* ns_url,
                  const char* lb_name,
                  const ChannelOptions* options) { __builtin_trap() /* STUB: not implemented */; }

static void HandleTimeout(void* arg) { __builtin_trap() /* STUB: not implemented */; }

static void HandleBackupRequest(void* arg) { __builtin_trap() /* STUB: not implemented */; }

void Channel::CallMethod(const google::protobuf::MethodDescriptor* method,
                         google::protobuf::RpcController* controller_base,
                         const google::protobuf::Message* request,
                         google::protobuf::Message* response,
                         google::protobuf::Closure* done) { __builtin_trap() /* STUB: not implemented */; }

void Channel::Describe(std::ostream& os, const DescribeOptions& opt) const { __builtin_trap() /* STUB: not implemented */; }

int Channel::Weight() { __builtin_trap() /* STUB: not implemented */; }

int Channel::CheckHealth() { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
