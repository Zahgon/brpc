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


#include "brpc/retry_policy.h"
#include "butil/fast_rand.h"


namespace brpc {

bool RpcRetryPolicy::DoRetry(const Controller* controller) const { __builtin_trap() /* STUB: not implemented */; }

// NOTE(gejun): g_default_policy can't be deleted on process's exit because
// client-side may still retry and use the policy at exit
static pthread_once_t g_default_policy_once = PTHREAD_ONCE_INIT;
static RpcRetryPolicy* g_default_policy = NULL;
static void init_default_policy() { __builtin_trap() /* STUB: not implemented */; }
const RetryPolicy* DefaultRetryPolicy() { __builtin_trap() /* STUB: not implemented */; }

int32_t RpcRetryPolicyWithFixedBackoff::GetBackoffTimeMs(
    const Controller* controller) const { __builtin_trap() /* STUB: not implemented */; }

int32_t RpcRetryPolicyWithJitteredBackoff::GetBackoffTimeMs(
    const Controller* controller) const { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
