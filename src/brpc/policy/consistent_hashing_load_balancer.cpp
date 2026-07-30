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


#include <algorithm>                                           // std::set_union
#include <array>
#include <gflags/gflags.h>
#include <openssl/md5.h>
#include "butil/containers/flat_map.h"
#include "butil/errno.h"
#include "butil/strings/string_number_conversions.h"
#include "brpc/socket.h"
#include "brpc/policy/consistent_hashing_load_balancer.h"
#include "brpc/policy/hasher.h"

namespace brpc {
namespace policy {

// TODO: or 160?
DEFINE_int32(chash_num_replicas, 100, 
             "default number of replicas per server in chash");
DEFINE_bool(consistent_hashing_enable_server_tag, false, 
             "if consistent hashing enable server with tag");

// Defined in hasher.cpp.
const char* GetHashName(HashFunc hasher);

class ReplicaPolicy {
public:
    virtual ~ReplicaPolicy() = default;

    virtual bool Build(ServerId server, 
                       size_t num_replicas,
                       std::vector<ConsistentHashingLoadBalancer::Node>* replicas) const = 0;
    virtual const char* name() const = 0;
};

class DefaultReplicaPolicy : public ReplicaPolicy {
public:
    DefaultReplicaPolicy(HashFunc hash) : _hash_func(hash) { __builtin_trap() /* STUB: not implemented */; }

    virtual bool Build(ServerId server,
                       size_t num_replicas,
                       std::vector<ConsistentHashingLoadBalancer::Node>* replicas) const;

    virtual const char* name() const { __builtin_trap() /* STUB: not implemented */; }

private:
    HashFunc _hash_func;
};

bool DefaultReplicaPolicy::Build(ServerId server,
                                 size_t num_replicas,
                                 std::vector<ConsistentHashingLoadBalancer::Node>* replicas) const { __builtin_trap() /* STUB: not implemented */; }

class KetamaReplicaPolicy : public ReplicaPolicy {
public:
    virtual bool Build(ServerId server,
                       size_t num_replicas,
                       std::vector<ConsistentHashingLoadBalancer::Node>* replicas) const;

    virtual const char* name() const { __builtin_trap() /* STUB: not implemented */; }
};

bool KetamaReplicaPolicy::Build(ServerId server,
                                size_t num_replicas,
                                std::vector<ConsistentHashingLoadBalancer::Node>* replicas) const { __builtin_trap() /* STUB: not implemented */; }

namespace {

pthread_once_t s_replica_policy_once = PTHREAD_ONCE_INIT;
const std::array<const ReplicaPolicy*, CONS_HASH_LB_LAST>* g_replica_policy = nullptr;

void InitReplicaPolicy() { __builtin_trap() /* STUB: not implemented */; }

inline const ReplicaPolicy* GetReplicaPolicy(ConsistentHashingLoadBalancerType type) { __builtin_trap() /* STUB: not implemented */; }

} // namespace

ConsistentHashingLoadBalancer::ConsistentHashingLoadBalancer(
    ConsistentHashingLoadBalancerType type)
    : _num_replicas(FLAGS_chash_num_replicas), _type(type) { __builtin_trap() /* STUB: not implemented */; }

size_t ConsistentHashingLoadBalancer::AddBatch(
        std::vector<Node> &bg, const std::vector<Node> &fg, 
        const std::vector<Node> &servers, bool *executed) { __builtin_trap() /* STUB: not implemented */; }

size_t ConsistentHashingLoadBalancer::RemoveBatch(
        std::vector<Node> &bg, const std::vector<Node> &fg,
        const std::vector<ServerId> &servers, bool *executed) { __builtin_trap() /* STUB: not implemented */; }

size_t ConsistentHashingLoadBalancer::Remove(
        std::vector<Node> &bg, const std::vector<Node> &fg,
        const ServerId& server, bool *executed) { __builtin_trap() /* STUB: not implemented */; }

bool ConsistentHashingLoadBalancer::AddServer(const ServerId& server) { __builtin_trap() /* STUB: not implemented */; }

size_t ConsistentHashingLoadBalancer::AddServersInBatch(
    const std::vector<ServerId> &servers) { __builtin_trap() /* STUB: not implemented */; }

bool ConsistentHashingLoadBalancer::RemoveServer(const ServerId& server) { __builtin_trap() /* STUB: not implemented */; }

size_t ConsistentHashingLoadBalancer::RemoveServersInBatch(
    const std::vector<ServerId> &servers) { __builtin_trap() /* STUB: not implemented */; }

LoadBalancer *ConsistentHashingLoadBalancer::New(const butil::StringPiece& params) const { __builtin_trap() /* STUB: not implemented */; }

void ConsistentHashingLoadBalancer::Destroy() { __builtin_trap() /* STUB: not implemented */; }

int ConsistentHashingLoadBalancer::SelectServer(
    const SelectIn &in, SelectOut *out) { __builtin_trap() /* STUB: not implemented */; }

void ConsistentHashingLoadBalancer::Describe(
    std::ostream &os, const DescribeOptions& options) { __builtin_trap() /* STUB: not implemented */; }

void ConsistentHashingLoadBalancer::GetLoads(
    std::map<butil::EndPoint, double> *load_map) { __builtin_trap() /* STUB: not implemented */; }

bool ConsistentHashingLoadBalancer::SetParameters(const butil::StringPiece& params) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace policy
} // namespace brpc
