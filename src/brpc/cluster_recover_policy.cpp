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


#include <vector>
#include <gflags/gflags.h>
#include "brpc/cluster_recover_policy.h"
#include "butil/scoped_lock.h"
#include "butil/synchronization/lock.h"
#include "brpc/server_id.h"
#include "brpc/socket.h"
#include "butil/fast_rand.h"
#include "butil/time.h"
#include "butil/string_splitter.h"

namespace brpc {

DEFINE_int64(detect_available_server_interval_ms, 10, "The interval "
        "to detect available server count in DefaultClusterRecoverPolicy");

DefaultClusterRecoverPolicy::DefaultClusterRecoverPolicy(
        int64_t min_working_instances, int64_t hold_seconds)
    : _recovering(false)
    , _min_working_instances(min_working_instances)
    , _last_usable(0)
    , _last_usable_change_time_ms(0)
    , _hold_seconds(hold_seconds)
    , _usable_cache(0)
    , _usable_cache_time_ms(0) { __builtin_trap() /* STUB: not implemented */; }

void DefaultClusterRecoverPolicy::StartRecover() { __builtin_trap() /* STUB: not implemented */; }

bool DefaultClusterRecoverPolicy::StopRecoverIfNecessary() { __builtin_trap() /* STUB: not implemented */; }

uint64_t DefaultClusterRecoverPolicy::GetUsableServerCount(
        int64_t now_ms, const std::vector<ServerId>& server_list) { __builtin_trap() /* STUB: not implemented */; }


bool DefaultClusterRecoverPolicy::DoReject(const std::vector<ServerId>& server_list) { __builtin_trap() /* STUB: not implemented */; }

bool GetRecoverPolicyByParams(const butil::StringPiece& params,
                              std::shared_ptr<ClusterRecoverPolicy>* ptr_out) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
