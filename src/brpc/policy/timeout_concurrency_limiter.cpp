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

#include "brpc/policy/timeout_concurrency_limiter.h"
#include "brpc/controller.h"
#include "brpc/errno.pb.h"
#include <cmath>
#include <gflags/gflags.h>

namespace brpc {
namespace policy {

DEFINE_int32(timeout_cl_sample_window_size_ms, 1000,
             "Duration of the sampling window.");
DEFINE_int32(timeout_cl_min_sample_count, 100,
             "During the duration of the sampling window, if the number of "
             "requests collected is less than this value, the sampling window "
             "will be discarded.");
DEFINE_int32(timeout_cl_max_sample_count, 200,
             "During the duration of the sampling window, once the number of "
             "requests collected is greater than this value, even if the "
             "duration of the window has not ended, the max_concurrency will "
             "be updated and a new sampling window will be started.");
DEFINE_double(timeout_cl_sampling_interval_ms, 0.1,
              "Interval for sampling request in auto concurrency limiter");
DEFINE_int32(timeout_cl_initial_avg_latency_us, 500,
             "Initial max concurrency for gradient concurrency limiter");
DEFINE_bool(
    timeout_cl_enable_error_punish, true,
    "Whether to consider failed requests when calculating maximum concurrency");
DEFINE_double(
    timeout_cl_fail_punish_ratio, 1.0,
    "Use the failed requests to punish normal requests. The larger "
    "the configuration item, the more aggressive the penalty strategy.");
DEFINE_int32(timeout_cl_default_timeout_ms, 500,
             "Default timeout for rpc request");
DEFINE_int32(timeout_cl_max_concurrency, 100,
             "When average latency statistics not refresh, this flag can keep "
             "requests not exceed this max concurrency");

TimeoutConcurrencyLimiter::TimeoutConcurrencyLimiter()
    : _avg_latency_us(FLAGS_timeout_cl_initial_avg_latency_us),
      _last_sampling_time_us(0),
      _timeout_ms(FLAGS_timeout_cl_default_timeout_ms),
      _max_concurrency(FLAGS_timeout_cl_max_concurrency) { __builtin_trap() /* STUB: not implemented */; }

TimeoutConcurrencyLimiter::TimeoutConcurrencyLimiter(
    const TimeoutConcurrencyConf &conf)
    : _avg_latency_us(FLAGS_timeout_cl_initial_avg_latency_us),
      _last_sampling_time_us(0),
      _timeout_ms(conf.timeout_ms),
      _max_concurrency(conf.max_concurrency) { __builtin_trap() /* STUB: not implemented */; }

TimeoutConcurrencyLimiter *TimeoutConcurrencyLimiter::New(
    const AdaptiveMaxConcurrency &amc) const { __builtin_trap() /* STUB: not implemented */; }

bool TimeoutConcurrencyLimiter::OnRequested(int current_concurrency,
                                            Controller *cntl) { __builtin_trap() /* STUB: not implemented */; }

void TimeoutConcurrencyLimiter::OnResponded(int error_code,
                                            int64_t latency_us) { __builtin_trap() /* STUB: not implemented */; }

int TimeoutConcurrencyLimiter::MaxConcurrency() { __builtin_trap() /* STUB: not implemented */; }

int TimeoutConcurrencyLimiter::ResetMaxConcurrency(
    const AdaptiveMaxConcurrency &) { __builtin_trap() /* STUB: not implemented */; }

bool TimeoutConcurrencyLimiter::AddSample(int error_code, int64_t latency_us,
                                          int64_t sampling_time_us) { __builtin_trap() /* STUB: not implemented */; }

void TimeoutConcurrencyLimiter::ResetSampleWindow(int64_t sampling_time_us) { __builtin_trap() /* STUB: not implemented */; }

void TimeoutConcurrencyLimiter::AdjustAvgLatency(int64_t avg_latency_us) { __builtin_trap() /* STUB: not implemented */; }

void TimeoutConcurrencyLimiter::UpdateAvgLatency() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace policy
}  // namespace brpc
