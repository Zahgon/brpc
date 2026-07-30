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
#include "brpc/reloadable_flags.h"
#include "brpc/load_balancer.h"
#include "brpc/socket.h"


namespace brpc {

DEFINE_bool(show_lb_in_vars, false, "Describe LoadBalancers in vars");
DEFINE_int32(default_weight_of_wlb, 0, "Default weight value of Weighted LoadBalancer(wlb). "
             "wlb policy degradation is enabled when default_weight_of_wlb > 0 to avoid some "
             "problems when user is using wlb but forgot to set the weights of some of their "
             "downstream instances. Then these instances will be set default_weight_of_wlb as "
             "their weights. wlb policy degradation is not enabled by default.");
BRPC_VALIDATE_GFLAG(show_lb_in_vars, PassValidate);

// For assigning unique names for lb.
static butil::static_atomic<int> g_lb_counter = BUTIL_STATIC_ATOMIC_INIT(0);

bool LoadBalancer::IsServerAvailable(SocketId id, SocketUniquePtr* out) { __builtin_trap() /* STUB: not implemented */; }

void SharedLoadBalancer::DescribeLB(std::ostream& os, void* arg) { __builtin_trap() /* STUB: not implemented */; }

void SharedLoadBalancer::ExposeLB() { __builtin_trap() /* STUB: not implemented */; }

SharedLoadBalancer::SharedLoadBalancer()
    : _lb(NULL)
    , _weight_sum(0)
    , _exposed(false)
    , _st(DescribeLB, this) { __builtin_trap() /* STUB: not implemented */; }

SharedLoadBalancer::~SharedLoadBalancer() { __builtin_trap() /* STUB: not implemented */; }

int SharedLoadBalancer::Init(const char* lb_protocol) { __builtin_trap() /* STUB: not implemented */; }

void SharedLoadBalancer::Describe(std::ostream& os,
                                  const DescribeOptions& options) { __builtin_trap() /* STUB: not implemented */; }

bool SharedLoadBalancer::ParseParameters(const butil::StringPiece& lb_protocol,
                                         std::string* lb_name,
                                         butil::StringPiece* lb_params) { __builtin_trap() /* STUB: not implemented */; }
																				 
} // namespace brpc
