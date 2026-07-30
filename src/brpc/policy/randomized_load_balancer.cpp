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


#include "butil/macros.h"
#include "butil/fast_rand.h"
#include "bthread/prime_offset.h"
#include "brpc/socket.h"
#include "brpc/policy/randomized_load_balancer.h"
#include "butil/strings/string_number_conversions.h"

namespace brpc {
namespace policy {

bool RandomizedLoadBalancer::Add(Servers& bg, const ServerId& id) { __builtin_trap() /* STUB: not implemented */; }

bool RandomizedLoadBalancer::Remove(Servers& bg, const ServerId& id) { __builtin_trap() /* STUB: not implemented */; }

size_t RandomizedLoadBalancer::BatchAdd(
    Servers& bg, const std::vector<ServerId>& servers) { __builtin_trap() /* STUB: not implemented */; }

size_t RandomizedLoadBalancer::BatchRemove(
    Servers& bg, const std::vector<ServerId>& servers) { __builtin_trap() /* STUB: not implemented */; }

bool RandomizedLoadBalancer::AddServer(const ServerId& id) { __builtin_trap() /* STUB: not implemented */; }

bool RandomizedLoadBalancer::RemoveServer(const ServerId& id) { __builtin_trap() /* STUB: not implemented */; }

size_t RandomizedLoadBalancer::AddServersInBatch(
    const std::vector<ServerId>& servers) { __builtin_trap() /* STUB: not implemented */; }

size_t RandomizedLoadBalancer::RemoveServersInBatch(
    const std::vector<ServerId>& servers) { __builtin_trap() /* STUB: not implemented */; }

int RandomizedLoadBalancer::SelectServer(const SelectIn& in, SelectOut* out) { __builtin_trap() /* STUB: not implemented */; }

RandomizedLoadBalancer* RandomizedLoadBalancer::New(
    const butil::StringPiece& params) const { __builtin_trap() /* STUB: not implemented */; }

void RandomizedLoadBalancer::Destroy() { __builtin_trap() /* STUB: not implemented */; }

void RandomizedLoadBalancer::Describe(
    std::ostream &os, const DescribeOptions& options) { __builtin_trap() /* STUB: not implemented */; }

bool RandomizedLoadBalancer::SetParameters(const butil::StringPiece& params) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace policy
} // namespace brpc
