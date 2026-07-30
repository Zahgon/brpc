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

#include <cmath>
#include <gflags/gflags.h>
#include "brpc/errno.pb.h"
#include "brpc/policy/auto_concurrency_limiter.h"

namespace bthread {

DECLARE_int32(bthread_concurrency);

}  // namespace bthread

namespace brpc {
namespace policy {

DEFINE_int32(auto_cl_sample_window_size_ms, 1000, "Duration of the sampling window.");
DEFINE_int32(auto_cl_min_sample_count, 100,
             "During the duration of the sampling window, if the number of "
             "requests collected is less than this value, the sampling window "
             "will be discarded.");
DEFINE_int32(auto_cl_max_sample_count, 200,
             "During the duration of the sampling window, once the number of "
             "requests collected is greater than this value, even if the "
             "duration of the window has not ended, the max_concurrency will "
             "be updated and a new sampling window will be started.");
DEFINE_double(auto_cl_sampling_interval_ms, 0.1, 
             "Interval for sampling request in auto concurrency limiter");
DEFINE_int32(auto_cl_initial_max_concurrency, 40,
             "Initial max concurrency for gradient concurrency limiter");
DEFINE_int32(auto_cl_noload_latency_remeasure_interval_ms, 50000, 
             "Interval for remeasurement of noload_latency. In the period of "
             "remeasurement of noload_latency will halve max_concurrency.");
DEFINE_double(auto_cl_alpha_factor_for_ema, 0.1,
              "The smoothing coefficient used in the calculation of ema, "
              "the value range is 0-1. The smaller the value, the smaller "
              "the effect of a single sample_window on max_concurrency.");
DEFINE_bool(auto_cl_enable_error_punish, true,
            "Whether to consider failed requests when calculating maximum concurrency");
DEFINE_double(auto_cl_fail_punish_ratio, 1.0,
              "Use the failed requests to punish normal requests. The larger "
              "the configuration item, the more aggressive the penalty strategy.");
DEFINE_double(auto_cl_max_explore_ratio, 0.3, 
              "The larger the value, the higher the tolerance of the server to "
              "the fluctuation of latency at low load, and the the greater the "
              "maximum growth rate of qps. Correspondingly, the server will have "
              "a higher latency for a short period of time after the overload.");
DEFINE_double(auto_cl_min_explore_ratio, 0.06,
              "Auto concurrency limiter will perform fault tolerance based on "
              "this parameter when judging the load situation of the server. "
              "It should be a positive value close to 0, the larger it is, "
              "the higher the latency of the server at full load.");
DEFINE_double(auto_cl_change_rate_of_explore_ratio, 0.02, 
              "The speed of change of auto_cl_max_explore_ratio when the "
              "load situation of the server changes, The value range is "
              "(0 - `max_explore_ratio')");
DEFINE_double(auto_cl_reduce_ratio_while_remeasure, 0.9, 
              "This value affects the reduction ratio to mc during retesting "
              "noload_latency. The value range is (0-1)");
DEFINE_int32(auto_cl_latency_fluctuation_correction_factor, 1,
             "Affect the judgement of the server's load situation. The larger "
             "the value, the higher the tolerance for the fluctuation of the "
             "latency. If the value is too large, the latency will be higher "
             "when the server is overloaded.");
DEFINE_double(auto_cl_error_rate_punish_threshold, 0,
              "Threshold for error-rate-based punishment attenuation. "
              "Valid range: [0, 1). 0 (default) disables the feature. "
              "Values >= 1 are ignored and treated as 0. "
              "e.g. 0.1: error rates below 10%% produce zero punishment; "
              "above it the punishment scales linearly from 0 to full strength. "
              "Only effective when auto_cl_enable_error_punish is true.");

AutoConcurrencyLimiter::AutoConcurrencyLimiter()
    : _max_concurrency(FLAGS_auto_cl_initial_max_concurrency)
    , _remeasure_start_us(NextResetTime(butil::cpuwide_time_us()))
    , _reset_latency_us(0)
    , _min_latency_us(-1)
    , _ema_max_qps(-1)
    , _explore_ratio(FLAGS_auto_cl_max_explore_ratio)
    , _last_sampling_time_us(0)
    , _total_succ_req(0) { __builtin_trap() /* STUB: not implemented */; }

AutoConcurrencyLimiter* AutoConcurrencyLimiter::New(const AdaptiveMaxConcurrency&) const { __builtin_trap() /* STUB: not implemented */; }

bool AutoConcurrencyLimiter::OnRequested(int current_concurrency, Controller*) { __builtin_trap() /* STUB: not implemented */; }

void AutoConcurrencyLimiter::OnResponded(int error_code, int64_t latency_us) { __builtin_trap() /* STUB: not implemented */; }

int AutoConcurrencyLimiter::MaxConcurrency() { __builtin_trap() /* STUB: not implemented */; }

int AutoConcurrencyLimiter::ResetMaxConcurrency(const AdaptiveMaxConcurrency&) { __builtin_trap() /* STUB: not implemented */; }

int64_t AutoConcurrencyLimiter::NextResetTime(int64_t sampling_time_us) { __builtin_trap() /* STUB: not implemented */; }

bool AutoConcurrencyLimiter::AddSample(int error_code, 
                                       int64_t latency_us, 
                                       int64_t sampling_time_us) { __builtin_trap() /* STUB: not implemented */; }

void AutoConcurrencyLimiter::ResetSampleWindow(int64_t sampling_time_us) { __builtin_trap() /* STUB: not implemented */; }

void AutoConcurrencyLimiter::UpdateMinLatency(int64_t latency_us) { __builtin_trap() /* STUB: not implemented */; }

void AutoConcurrencyLimiter::UpdateQps(double qps) { __builtin_trap() /* STUB: not implemented */; }

void AutoConcurrencyLimiter::AdjustMaxConcurrency(int next_max_concurrency) { __builtin_trap() /* STUB: not implemented */; }

void AutoConcurrencyLimiter::UpdateMaxConcurrency(int64_t sampling_time_us) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace policy
}  // namespace brpc
