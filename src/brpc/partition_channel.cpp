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


#include "butil/containers/flat_map.h"
#include "brpc/log.h"
#include "brpc/load_balancer.h"
#include "brpc/details/naming_service_thread.h"
#include "brpc/partition_channel.h"
#include "brpc/global.h"


namespace brpc {

// ================= PartitionChannelBase ====================

// Base of PartitionChannel and DynamicPartitionChannel.
class PartitionChannelBase : public ParallelChannel,
                             public NamingServiceWatcher {
public:
    PartitionChannelBase();
    ~PartitionChannelBase();

    int Init(int num_partition_kinds,
             PartitionParser* partition_parser,
             const char* load_balancer_name,
             const PartitionChannelOptions* options);

    int partition_count() const { __builtin_trap() /* STUB: not implemented */; }

    size_t AddServersInBatch(const std::vector<ServerId>& servers);
    size_t RemoveServersInBatch(const std::vector<ServerId>& servers);

private:
    bool initialized() const { __builtin_trap() /* STUB: not implemented */; }
    void PartitionServersIntoTemps(const std::vector<ServerId>& servers);
    void OnAddedServers(const std::vector<ServerId>& servers);
    void OnRemovedServers(const std::vector<ServerId>& servers);

    struct SubChannel : public Channel {
        SharedLoadBalancer* lb() { __builtin_trap() /* STUB: not implemented */; }
        std::vector<ServerId> tmp;
    };

    SubChannel* _subs;
    PartitionParser* _parser;
};

PartitionChannelBase::PartitionChannelBase()
    : _subs(NULL)
    , _parser(NULL) { __builtin_trap() /* STUB: not implemented */; }

PartitionChannelBase::~PartitionChannelBase() { __builtin_trap() /* STUB: not implemented */; }

int PartitionChannelBase::Init(int num_partition_kinds,
                               PartitionParser* partition_parser,
                               const char* load_balancer_name,
                               const PartitionChannelOptions* options_in) { __builtin_trap() /* STUB: not implemented */; }
    
void PartitionChannelBase::PartitionServersIntoTemps(
    const std::vector<ServerId>& servers) { __builtin_trap() /* STUB: not implemented */; }

size_t PartitionChannelBase::AddServersInBatch(
    const std::vector<ServerId>& servers) { __builtin_trap() /* STUB: not implemented */; }
    
size_t PartitionChannelBase::RemoveServersInBatch(
    const std::vector<ServerId>& servers) { __builtin_trap() /* STUB: not implemented */; }

void PartitionChannelBase::OnAddedServers(
    const std::vector<ServerId>& servers) { __builtin_trap() /* STUB: not implemented */; }

void PartitionChannelBase::OnRemovedServers(
    const std::vector<ServerId>& servers) { __builtin_trap() /* STUB: not implemented */; }

// ================= PartitionChannel ====================

PartitionChannelOptions::PartitionChannelOptions()
    : ChannelOptions(), fail_limit(-1) { __builtin_trap() /* STUB: not implemented */; }

PartitionChannel::PartitionChannel()
    : _pchan(NULL)
    , _parser(NULL) { __builtin_trap() /* STUB: not implemented */; }

PartitionChannel::~PartitionChannel() { __builtin_trap() /* STUB: not implemented */; }

int PartitionChannel::Init(int num_partition_kinds,
                           PartitionParser* partition_parser,
                           const char* ns_url, 
                           const char* load_balancer_name,
                           const PartitionChannelOptions* options_in) { __builtin_trap() /* STUB: not implemented */; }

void PartitionChannel::CallMethod(
    const google::protobuf::MethodDescriptor* method,
    google::protobuf::RpcController* controller,
    const google::protobuf::Message* request,
    google::protobuf::Message* response,
    google::protobuf::Closure* done) { __builtin_trap() /* STUB: not implemented */; }

int PartitionChannel::partition_count() const { __builtin_trap() /* STUB: not implemented */; }

int PartitionChannel::CheckHealth() { __builtin_trap() /* STUB: not implemented */; }

// ================= DynamicPartitionChannel ====================

class DynamicPartitionChannel::Partitioner : public NamingServiceWatcher {
public:
    void PartitionServersIntoTemps(const std::vector<ServerId>& servers) { __builtin_trap() /* STUB: not implemented */; }

    void OnAddedServers(const std::vector<ServerId>& servers) { __builtin_trap() /* STUB: not implemented */; }
    
    void OnRemovedServers(const std::vector<ServerId>& servers) { __builtin_trap() /* STUB: not implemented */; }

    Partitioner()
        : _schan(NULL)
        , _parser(NULL)
    { __builtin_trap() /* STUB: not implemented */; }

    ~Partitioner() { __builtin_trap() /* STUB: not implemented */; }
    
    int Init(SelectiveChannel* schan,
             PartitionParser* parser,
             const char* load_balancer_name,
             const PartitionChannelOptions* options) { __builtin_trap() /* STUB: not implemented */; }

private:
    struct SubPartitionChannel : public PartitionChannelBase {
        SubPartitionChannel() : num_servers(0) { __builtin_trap() /* STUB: not implemented */; }
        int num_servers;
        SelectiveChannel::ChannelHandle handle;  // uninitialized
        std::vector<ServerId> tmp;
    };
    typedef butil::FlatMap<int, SubPartitionChannel*> PartChanMap;
    
    PartChanMap _part_chan_map;
    SelectiveChannel* _schan;
    PartitionParser* _parser;
    std::string _load_balancer_name;
    PartitionChannelOptions _options;
};

DynamicPartitionChannel::DynamicPartitionChannel()
    : _partitioner(NULL)
    , _parser(NULL) { __builtin_trap() /* STUB: not implemented */; }

DynamicPartitionChannel::~DynamicPartitionChannel() { __builtin_trap() /* STUB: not implemented */; }

int DynamicPartitionChannel::Init(
    PartitionParser* partition_parser,
    const char* ns_url, 
    const char* load_balancer_name,
    const PartitionChannelOptions* options_in) { __builtin_trap() /* STUB: not implemented */; }

void DynamicPartitionChannel::CallMethod(
    const google::protobuf::MethodDescriptor* method,
    google::protobuf::RpcController* controller,
    const google::protobuf::Message* request,
    google::protobuf::Message* response,
    google::protobuf::Closure* done) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
