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

#include "brpc/backup_request_policy.h"

#include "butil/logging.h"
#include "bvar/reducer.h"
#include "bvar/window.h"
#include "butil/atomicops.h"
#include "butil/time.h"

namespace brpc {

// Standalone statistics module for tracking backup/total request ratio
// within a sliding time window. Each instance schedules two bvar::Window
// sampler tasks; keep this in mind for high channel-count deployments.
class BackupRateLimiter {
public:
    BackupRateLimiter(double max_backup_ratio,
                      int window_size_seconds,
                      int update_interval_seconds)
        : _max_backup_ratio(max_backup_ratio)
        , _update_interval_us(update_interval_seconds * 1000000LL)
        , _total_count()
        , _backup_count()
        , _total_window(&_total_count, window_size_seconds)
        , _backup_window(&_backup_count, window_size_seconds)
        , _cached_ratio(0.0)
        , _last_update_us(0) { __builtin_trap() /* STUB: not implemented */; }

    // All atomic operations use relaxed ordering intentionally.
    // This is best-effort rate limiting: a slightly stale ratio is
    // acceptable for approximate throttling. Within a single update interval,
    // the cached ratio is not updated, so bursts up to update_interval_seconds
    // in duration can exceed the configured max_backup_ratio transiently.
    bool ShouldAllow() const { __builtin_trap() /* STUB: not implemented */; }

    void OnRPCEnd(const Controller* /*controller*/) { __builtin_trap() /* STUB: not implemented */; }

private:
    double  _max_backup_ratio;
    int64_t _update_interval_us;

    bvar::Adder<int64_t>            _total_count;
    mutable bvar::Adder<int64_t>    _backup_count;
    bvar::Window<bvar::Adder<int64_t>> _total_window;
    bvar::Window<bvar::Adder<int64_t>> _backup_window;

    mutable butil::atomic<double>  _cached_ratio;
    mutable butil::atomic<int64_t> _last_update_us;
};

// Internal BackupRequestPolicy that composes a BackupRateLimiter
// for ratio-based suppression.
class RateLimitedBackupPolicy : public BackupRequestPolicy {
public:
    RateLimitedBackupPolicy(int32_t backup_request_ms,
                            double max_backup_ratio,
                            int window_size_seconds,
                            int update_interval_seconds)
        : _backup_request_ms(backup_request_ms)
        , _rate_limiter(max_backup_ratio, window_size_seconds,
                        update_interval_seconds) { __builtin_trap() /* STUB: not implemented */; }

    int32_t GetBackupRequestMs(const Controller* /*controller*/) const override { __builtin_trap() /* STUB: not implemented */; }

    bool DoBackup(const Controller* /*controller*/) const override { __builtin_trap() /* STUB: not implemented */; }

    void OnRPCEnd(const Controller* controller) override { __builtin_trap() /* STUB: not implemented */; }

private:
    int32_t _backup_request_ms;
    BackupRateLimiter _rate_limiter;
};

BackupRequestPolicy* CreateRateLimitedBackupPolicy(
    const RateLimitedBackupPolicyOptions& options) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
