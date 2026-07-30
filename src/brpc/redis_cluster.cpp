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

#include "brpc/redis_cluster.h"

#include <ctype.h>
#include <errno.h>
#include <stdlib.h>

#include <algorithm>
#include <set>
#include <sstream>

#include "butil/endpoint.h"
#include "butil/logging.h"
#include "brpc/controller.h"
#include "brpc/redis_command.h"

namespace brpc {
namespace {

static const size_t kRedisClusterSlotCount = 16384;

static const uint16_t kCrc16Table[256] = {
    0x0000,0x1021,0x2042,0x3063,0x4084,0x50A5,0x60C6,0x70E7,
    0x8108,0x9129,0xA14A,0xB16B,0xC18C,0xD1AD,0xE1CE,0xF1EF,
    0x1231,0x0210,0x3273,0x2252,0x52B5,0x4294,0x72F7,0x62D6,
    0x9339,0x8318,0xB37B,0xA35A,0xD3BD,0xC39C,0xF3FF,0xE3DE,
    0x2462,0x3443,0x0420,0x1401,0x64E6,0x74C7,0x44A4,0x5485,
    0xA56A,0xB54B,0x8528,0x9509,0xE5EE,0xF5CF,0xC5AC,0xD58D,
    0x3653,0x2672,0x1611,0x0630,0x76D7,0x66F6,0x5695,0x46B4,
    0xB75B,0xA77A,0x9719,0x8738,0xF7DF,0xE7FE,0xD79D,0xC7BC,
    0x48C4,0x58E5,0x6886,0x78A7,0x0840,0x1861,0x2802,0x3823,
    0xC9CC,0xD9ED,0xE98E,0xF9AF,0x8948,0x9969,0xA90A,0xB92B,
    0x5AF5,0x4AD4,0x7AB7,0x6A96,0x1A71,0x0A50,0x3A33,0x2A12,
    0xDBFD,0xCBDC,0xFBBF,0xEB9E,0x9B79,0x8B58,0xBB3B,0xAB1A,
    0x6CA6,0x7C87,0x4CE4,0x5CC5,0x2C22,0x3C03,0x0C60,0x1C41,
    0xEDAE,0xFD8F,0xCDEC,0xDDCD,0xAD2A,0xBD0B,0x8D68,0x9D49,
    0x7E97,0x6EB6,0x5ED5,0x4EF4,0x3E13,0x2E32,0x1E51,0x0E70,
    0xFF9F,0xEFBE,0xDFDD,0xCFFC,0xBF1B,0xAF3A,0x9F59,0x8F78,
    0x9188,0x81A9,0xB1CA,0xA1EB,0xD10C,0xC12D,0xF14E,0xE16F,
    0x1080,0x00A1,0x30C2,0x20E3,0x5004,0x4025,0x7046,0x6067,
    0x83B9,0x9398,0xA3FB,0xB3DA,0xC33D,0xD31C,0xE37F,0xF35E,
    0x02B1,0x1290,0x22F3,0x32D2,0x4235,0x5214,0x6277,0x7256,
    0xB5EA,0xA5CB,0x95A8,0x8589,0xF56E,0xE54F,0xD52C,0xC50D,
    0x34E2,0x24C3,0x14A0,0x0481,0x7466,0x6447,0x5424,0x4405,
    0xA7DB,0xB7FA,0x8799,0x97B8,0xE75F,0xF77E,0xC71D,0xD73C,
    0x26D3,0x36F2,0x0691,0x16B0,0x6657,0x7676,0x4615,0x5634,
    0xD94C,0xC96D,0xF90E,0xE92F,0x99C8,0x89E9,0xB98A,0xA9AB,
    0x5844,0x4865,0x7806,0x6827,0x18C0,0x08E1,0x3882,0x28A3,
    0xCB7D,0xDB5C,0xEB3F,0xFB1E,0x8BF9,0x9BD8,0xABBB,0xBB9A,
    0x4A75,0x5A54,0x6A37,0x7A16,0x0AF1,0x1AD0,0x2AB3,0x3A92,
    0xFD2E,0xED0F,0xDD6C,0xCD4D,0xBDAA,0xAD8B,0x9DE8,0x8DC9,
    0x7C26,0x6C07,0x5C64,0x4C45,0x3CA2,0x2C83,0x1CE0,0x0CC1,
    0xEF1F,0xFF3E,0xCF5D,0xDF7C,0xAF9B,0xBFBA,0x8FD9,0x9FF8,
    0x6E17,0x7E36,0x4E55,0x5E74,0x2E93,0x3EB2,0x0ED1,0x1EF0
};

static std::string Trim(const std::string& in) { __builtin_trap() /* STUB: not implemented */; }

static std::vector<std::string> SplitByChar(const std::string& text, char delim) { __builtin_trap() /* STUB: not implemented */; }

static std::vector<std::string> SplitByWhitespace(const std::string& text) { __builtin_trap() /* STUB: not implemented */; }

static std::string EndpointHost(const std::string& endpoint) { __builtin_trap() /* STUB: not implemented */; }

static bool EncodeReply(const RedisReply& reply, butil::IOBuf* out) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace

RedisClusterChannelOptions::RedisClusterChannelOptions()
    : max_redirect(5)
    , refresh_interval_s(30)
    , enable_periodic_refresh(true)
    , topology_refresh_timeout_ms(1000) { __builtin_trap() /* STUB: not implemented */; }

RedisClusterChannel::SingleCommandResult::SingleCommandResult()
    : ok(false)
    , is_status_ok(false)
    , integer_value(0)
    , is_error(false) { __builtin_trap() /* STUB: not implemented */; }

struct RedisClusterChannel::AsyncCall {
    RedisClusterChannel* self;
    Controller* cntl;
    const RedisRequest* request;
    RedisResponse* response;
    google::protobuf::Closure* done;
};

RedisClusterChannel::RedisClusterChannel()
    : _stop_refresh(false)
    , _refresh_started(false)
    , _refresh_tid(0) { __builtin_trap() /* STUB: not implemented */; }

RedisClusterChannel::~RedisClusterChannel() { __builtin_trap() /* STUB: not implemented */; }

int RedisClusterChannel::Init(const std::string& seed_nodes,
                              const RedisClusterChannelOptions* options) { __builtin_trap() /* STUB: not implemented */; }

void RedisClusterChannel::CallMethod(
    const google::protobuf::MethodDescriptor* /*method*/,
    google::protobuf::RpcController* controller_base,
    const google::protobuf::Message* request_base,
    google::protobuf::Message* response_base,
    google::protobuf::Closure* done) { __builtin_trap() /* STUB: not implemented */; }

bool RedisClusterChannel::CallMethodImpl(Controller* cntl,
                                         const RedisRequest& request,
                                         RedisResponse* response) { __builtin_trap() /* STUB: not implemented */; }

bool RedisClusterChannel::ParseRequest(const RedisRequest& request,
                                       std::vector<ParsedCommand>* commands,
                                       Controller* cntl) const { __builtin_trap() /* STUB: not implemented */; }

bool RedisClusterChannel::ExecuteCommand(const ParsedCommand& cmd,
                                         butil::IOBuf* encoded_reply,
                                         Controller* cntl) { __builtin_trap() /* STUB: not implemented */; }

bool RedisClusterChannel::ExecuteSingleCommand(const std::vector<std::string>& args,
                                               const std::string* forced_endpoint,
                                               SingleCommandResult* result,
                                               Controller* cntl) { __builtin_trap() /* STUB: not implemented */; }

bool RedisClusterChannel::ExecuteMGet(const ParsedCommand& cmd,
                                      butil::IOBuf* encoded_reply,
                                      Controller* cntl) { __builtin_trap() /* STUB: not implemented */; }

bool RedisClusterChannel::ExecuteMSet(const ParsedCommand& cmd,
                                      butil::IOBuf* encoded_reply,
                                      Controller* cntl) { __builtin_trap() /* STUB: not implemented */; }

bool RedisClusterChannel::ExecuteIntegerAggregate(const ParsedCommand& cmd,
                                                  butil::IOBuf* encoded_reply,
                                                  Controller* cntl) { __builtin_trap() /* STUB: not implemented */; }

bool RedisClusterChannel::ExecuteEvalLike(const ParsedCommand& cmd,
                                          butil::IOBuf* encoded_reply,
                                          Controller* cntl) { __builtin_trap() /* STUB: not implemented */; }

bool RedisClusterChannel::PickEndpointForKey(const std::string& key,
                                             std::string* endpoint,
                                             int* slot) const { __builtin_trap() /* STUB: not implemented */; }

bool RedisClusterChannel::PickAnyEndpoint(std::string* endpoint) const { __builtin_trap() /* STUB: not implemented */; }

bool RedisClusterChannel::SendToEndpoint(const std::string& endpoint,
                                         const std::vector<std::string>& args,
                                         bool asking,
                                         SingleCommandResult* result,
                                         RedirectInfo* redirect,
                                         Controller* cntl) { __builtin_trap() /* STUB: not implemented */; }

bool RedisClusterChannel::RefreshTopology() { __builtin_trap() /* STUB: not implemented */; }

bool RedisClusterChannel::RefreshTopologyFromEndpoint(const std::string& endpoint) { __builtin_trap() /* STUB: not implemented */; }

bool RedisClusterChannel::FetchAndParseClusterSlots(
    Channel* channel,
    const std::string& endpoint,
    std::vector<std::string>* slot_to_endpoint,
    std::vector<std::string>* discovered_endpoints) { __builtin_trap() /* STUB: not implemented */; }

bool RedisClusterChannel::FetchAndParseClusterNodes(
    Channel* channel,
    std::vector<std::string>* slot_to_endpoint,
    std::vector<std::string>* discovered_endpoints) { __builtin_trap() /* STUB: not implemented */; }

void RedisClusterChannel::ApplyTopology(
    const std::vector<std::string>& slot_to_endpoint,
    const std::vector<std::string>& discovered_endpoints) { __builtin_trap() /* STUB: not implemented */; }

Channel* RedisClusterChannel::GetOrCreateChannel(const std::string& endpoint) { __builtin_trap() /* STUB: not implemented */; }

uint16_t RedisClusterChannel::HashSlot(const std::string& key) { __builtin_trap() /* STUB: not implemented */; }

std::string RedisClusterChannel::ExtractHashtag(const std::string& key) { __builtin_trap() /* STUB: not implemented */; }

bool RedisClusterChannel::ParseRedirectReply(const SingleCommandResult& result,
                                             RedirectInfo* redirect) { __builtin_trap() /* STUB: not implemented */; }

bool RedisClusterChannel::BuildRedisRequest(const std::vector<std::string>& args,
                                            RedisRequest* request) { __builtin_trap() /* STUB: not implemented */; }

void RedisClusterChannel::AppendIntegerReply(butil::IOBuf* buf, int64_t value) { __builtin_trap() /* STUB: not implemented */; }

void RedisClusterChannel::AppendStatusReply(butil::IOBuf* buf,
                                            const std::string& value) { __builtin_trap() /* STUB: not implemented */; }

void RedisClusterChannel::AppendErrorReply(butil::IOBuf* buf,
                                           const std::string& value) { __builtin_trap() /* STUB: not implemented */; }

void RedisClusterChannel::AppendArrayHeader(butil::IOBuf* buf, size_t size) { __builtin_trap() /* STUB: not implemented */; }

bool RedisClusterChannel::ParseRedisNodeAddress(const std::string& token,
                                                std::string* endpoint) { __builtin_trap() /* STUB: not implemented */; }

bool RedisClusterChannel::ParseInt(const std::string& s, int64_t* out) { __builtin_trap() /* STUB: not implemented */; }

bool RedisClusterChannel::IsNoKeyCommand(const std::string& cmd) { __builtin_trap() /* STUB: not implemented */; }

void* RedisClusterChannel::RunPeriodicRefresh(void* arg) { __builtin_trap() /* STUB: not implemented */; }

void* RedisClusterChannel::RunAsyncCall(void* arg) { __builtin_trap() /* STUB: not implemented */; }

int RedisClusterChannel::CheckHealth() { __builtin_trap() /* STUB: not implemented */; }

int RedisClusterChannel::Weight() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace brpc
