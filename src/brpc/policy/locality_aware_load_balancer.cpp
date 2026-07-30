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


#include <limits>                                            // numeric_limits
#include <gflags/gflags.h>
#include "butil/time.h"                                       // gettimeofday_us
#include "butil/fast_rand.h"
#include "brpc/log.h"
#include "brpc/socket.h"
#include "brpc/reloadable_flags.h"
#include "brpc/policy/locality_aware_load_balancer.h"

namespace brpc {
namespace policy {

DEFINE_int64(min_weight, 1000, "Minimum weight of a node in LALB");
DEFINE_double(punish_inflight_ratio, 1.5, "Decrease weight proportionally if "
              "average latency of the inflight requests exeeds average "
              "latency of the node times this ratio");
DEFINE_double(punish_error_ratio, 1.2,
              "Multiply latencies caused by errors with this ratio");

static const int64_t DEFAULT_QPS = 1;
static const size_t INITIAL_WEIGHT_TREE_SIZE = 128;
// 1008680231
static const int64_t WEIGHT_SCALE =
    std::numeric_limits<int64_t>::max() / 72000000 / (INITIAL_WEIGHT_TREE_SIZE - 1);

LocalityAwareLoadBalancer::LocalityAwareLoadBalancer()
    : _total(0) { __builtin_trap() /* STUB: not implemented */; }

LocalityAwareLoadBalancer::~LocalityAwareLoadBalancer() { __builtin_trap() /* STUB: not implemented */; }

bool LocalityAwareLoadBalancer::Add(Servers& bg, const Servers& fg,
                                    SocketId id,
                                    LocalityAwareLoadBalancer* lb) { __builtin_trap() /* STUB: not implemented */; }

bool LocalityAwareLoadBalancer::Remove(
    Servers& bg, SocketId id, LocalityAwareLoadBalancer* lb) { __builtin_trap() /* STUB: not implemented */; }

bool LocalityAwareLoadBalancer::RemoveAll(Servers& bg, const Servers& fg) { __builtin_trap() /* STUB: not implemented */; }

size_t LocalityAwareLoadBalancer::BatchAdd(
    Servers& bg, const Servers& fg, const std::vector<SocketId>& servers,
    LocalityAwareLoadBalancer* lb) { __builtin_trap() /* STUB: not implemented */; }

// FIXME(gejun): not work
size_t LocalityAwareLoadBalancer::BatchRemove(
    Servers& bg, const std::vector<SocketId>& servers,
    LocalityAwareLoadBalancer* lb) { __builtin_trap() /* STUB: not implemented */; }

bool LocalityAwareLoadBalancer::AddServer(const ServerId& id) { __builtin_trap() /* STUB: not implemented */; }

bool LocalityAwareLoadBalancer::RemoveServer(const ServerId& id) { __builtin_trap() /* STUB: not implemented */; }

size_t LocalityAwareLoadBalancer::AddServersInBatch(
    const std::vector<ServerId>& servers) { __builtin_trap() /* STUB: not implemented */; }

size_t LocalityAwareLoadBalancer::RemoveServersInBatch(
    const std::vector<ServerId>& servers) { __builtin_trap() /* STUB: not implemented */; }

int LocalityAwareLoadBalancer::SelectServer(const SelectIn& in, SelectOut* out) { __builtin_trap() /* STUB: not implemented */; }

void LocalityAwareLoadBalancer::Feedback(const CallInfo& info) { __builtin_trap() /* STUB: not implemented */; }

int64_t LocalityAwareLoadBalancer::Weight::Update(
    const CallInfo& ci, size_t index) { __builtin_trap() /* STUB: not implemented */; }

LocalityAwareLoadBalancer* LocalityAwareLoadBalancer::New(
    const butil::StringPiece&) const { __builtin_trap() /* STUB: not implemented */; }

void LocalityAwareLoadBalancer::Destroy() { __builtin_trap() /* STUB: not implemented */; }

void LocalityAwareLoadBalancer::Weight::Describe(std::ostream& os, int64_t now) { __builtin_trap() /* STUB: not implemented */; }

void LocalityAwareLoadBalancer::Describe(
    std::ostream& os, const DescribeOptions& options) { __builtin_trap() /* STUB: not implemented */; }

LocalityAwareLoadBalancer::Weight::Weight(int64_t initial_weight)
    : _weight(initial_weight)
    , _base_weight(initial_weight)
    , _begin_time_sum(0)
    , _begin_time_count(0)
    , _old_diff_sum(0)
    , _old_index((size_t)-1L)
    , _old_weight(0)
    , _avg_latency(0)
    , _time_q(_time_q_items, sizeof(_time_q_items), butil::NOT_OWN_STORAGE) { __builtin_trap() /* STUB: not implemented */; }

LocalityAwareLoadBalancer::Weight::~Weight() { __builtin_trap() /* STUB: not implemented */; }

int64_t LocalityAwareLoadBalancer::Weight::Disable() { __builtin_trap() /* STUB: not implemented */; }

int64_t LocalityAwareLoadBalancer::Weight::MarkOld(size_t index) { __builtin_trap() /* STUB: not implemented */; }
        
std::pair<int64_t, int64_t> LocalityAwareLoadBalancer::Weight::ClearOld() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace policy
} // namespace brpc
