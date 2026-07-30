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


#include "brpc/details/health_check.h"
#include "brpc/socket.h"
#include "brpc/channel.h"
#include "brpc/controller.h"
#include "brpc/details/controller_private_accessor.h"
#include "brpc/global.h"
#include "brpc/log.h"
#include "bthread/unstable.h"
#include "bthread/bthread.h"

namespace brpc {

// Declared at socket.cpp
extern SocketVarsCollector* g_vars;

class HealthCheckChannel : public brpc::Channel {
public:
    HealthCheckChannel() { __builtin_trap() /* STUB: not implemented */; }
    ~HealthCheckChannel() { __builtin_trap() /* STUB: not implemented */; }

    int Init(SocketId id, const ChannelOptions* options);
};

int HealthCheckChannel::Init(SocketId id, const ChannelOptions* options) { __builtin_trap() /* STUB: not implemented */; }

class OnAppHealthCheckDone : public google::protobuf::Closure {
public:
    virtual void Run();

    HealthCheckChannel channel;
    brpc::Controller cntl;
    SocketId id;
    int64_t interval_s;
    int64_t last_check_time_ms;
    HealthCheckOption hc_option;
};

class HealthCheckManager {
public:
    static void StartCheck(SocketId id, int64_t check_interval_s);
    static void* AppCheck(void* arg);
};

void HealthCheckManager::StartCheck(SocketId id, int64_t check_interval_s) { __builtin_trap() /* STUB: not implemented */; }

void* HealthCheckManager::AppCheck(void* arg) { __builtin_trap() /* STUB: not implemented */; }

void OnAppHealthCheckDone::Run() { __builtin_trap() /* STUB: not implemented */; }

class HealthCheckTask : public PeriodicTask {
public:
    explicit HealthCheckTask(SocketId id);
    bool OnTriggeringTask(timespec* next_abstime) override;
    void OnDestroyingTask() override;

private:
    SocketId _id;
    bool _first_time;
};

HealthCheckTask::HealthCheckTask(SocketId id)
    : _id(id)
    , _first_time(true) { __builtin_trap() /* STUB: not implemented */; }

bool HealthCheckTask::OnTriggeringTask(timespec* next_abstime) { __builtin_trap() /* STUB: not implemented */; }

void HealthCheckTask::OnDestroyingTask() { __builtin_trap() /* STUB: not implemented */; }

void StartHealthCheck(SocketId id, int64_t delay_ms) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
