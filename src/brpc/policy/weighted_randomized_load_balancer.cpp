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


#include <algorithm>

#include "butil/fast_rand.h"
#include "bthread/prime_offset.h"
#include "brpc/socket.h"
#include "brpc/policy/weighted_randomized_load_balancer.h"
#include "butil/strings/string_number_conversions.h"

namespace brpc {
namespace policy {

static bool server_compare(const WeightedRandomizedLoadBalancer::Server& lhs,
                           const WeightedRandomizedLoadBalancer::Server& rhs) { __builtin_trap() /* STUB: not implemented */; }

bool WeightedRandomizedLoadBalancer::Add(Servers& bg, const ServerId& id) { __builtin_trap() /* STUB: not implemented */; }

bool WeightedRandomizedLoadBalancer::Remove(Servers& bg, const ServerId& id) { __builtin_trap() /* STUB: not implemented */; }

size_t WeightedRandomizedLoadBalancer::BatchAdd(
    Servers& bg, const std::vector<ServerId>& servers) { __builtin_trap() /* STUB: not implemented */; }

size_t WeightedRandomizedLoadBalancer::BatchRemove(
    Servers& bg, const std::vector<ServerId>& servers) { __builtin_trap() /* STUB: not implemented */; }

bool WeightedRandomizedLoadBalancer::AddServer(const ServerId& id) { __builtin_trap() /* STUB: not implemented */; }

bool WeightedRandomizedLoadBalancer::RemoveServer(const ServerId& id) { __builtin_trap() /* STUB: not implemented */; }

size_t WeightedRandomizedLoadBalancer::AddServersInBatch(
    const std::vector<ServerId>& servers) { __builtin_trap() /* STUB: not implemented */; }

size_t WeightedRandomizedLoadBalancer::RemoveServersInBatch(
    const std::vector<ServerId>& servers) { __builtin_trap() /* STUB: not implemented */; }

int WeightedRandomizedLoadBalancer::SelectServer(const SelectIn& in, SelectOut* out) { __builtin_trap() /* STUB: not implemented */; }

LoadBalancer* WeightedRandomizedLoadBalancer::New(
    const butil::StringPiece&) const { __builtin_trap() /* STUB: not implemented */; }

void WeightedRandomizedLoadBalancer::Destroy() { __builtin_trap() /* STUB: not implemented */; }

void WeightedRandomizedLoadBalancer::Describe(
    std::ostream &os, const DescribeOptions& options) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace policy
} // namespace brpc
