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

// Date: 2014/09/22 11:57:43

#include <gflags/gflags.h>
#include "butil/unique_ptr.h"
#include "butil/reloadable_flags.h"
#include "bvar/latency_recorder.h"

namespace bvar {

static bool valid_percentile(const char*, int32_t v) { __builtin_trap() /* STUB: not implemented */; }

// Reloading following gflags does not change names of the corresponding bvars.
// Avoid reloading in practice.
DEFINE_int32(bvar_latency_p1, 80, "First latency percentile");
BUTIL_VALIDATE_GFLAG(bvar_latency_p1, valid_percentile);

DEFINE_int32(bvar_latency_p2, 90, "Second latency percentile");
BUTIL_VALIDATE_GFLAG(bvar_latency_p2, valid_percentile);

DEFINE_int32(bvar_latency_p3, 99, "Third latency percentile");
BUTIL_VALIDATE_GFLAG(bvar_latency_p3, valid_percentile);

namespace detail {

typedef PercentileSamples<1022> CombinedPercentileSamples;

CDF::CDF(PercentileWindow* w) : _w(w) {}

CDF::~CDF() {
    hide();
}
    
void CDF::describe(std::ostream& os, bool) const { __builtin_trap() /* STUB: not implemented */; }

int CDF::describe_series(
    std::ostream& os, const SeriesOptions& options) const { __builtin_trap() /* STUB: not implemented */; }

// Return random int value with expectation = `dval'
static int64_t double_to_random_int(double dval) { __builtin_trap() /* STUB: not implemented */; }

static int64_t get_window_recorder_qps(void* arg) { __builtin_trap() /* STUB: not implemented */; }

static int64_t get_recorder_count(void* arg) { __builtin_trap() /* STUB: not implemented */; }

// Caller is responsible for deleting the return value.
static CombinedPercentileSamples* combine(PercentileWindow* w) { __builtin_trap() /* STUB: not implemented */; }

template <int64_t numerator, int64_t denominator>
static int64_t get_percetile(void* arg) { __builtin_trap() /* STUB: not implemented */; }

static int64_t get_p1(void* arg) { __builtin_trap() /* STUB: not implemented */; }
static int64_t get_p2(void* arg) { __builtin_trap() /* STUB: not implemented */; }
static int64_t get_p3(void* arg) { __builtin_trap() /* STUB: not implemented */; }

static Vector<int64_t, 4> get_latencies(void *arg) { __builtin_trap() /* STUB: not implemented */; }

LatencyRecorderBase::LatencyRecorderBase(time_t window_size)
    : _max_latency(0)
    , _latency_window(&_latency, window_size)
    , _max_latency_window(&_max_latency, window_size)
    , _count(get_recorder_count, &_latency)
    , _qps(get_window_recorder_qps, &_latency_window)
    , _latency_percentile_window(&_latency_percentile, window_size)
    , _latency_p1(get_p1, this)
    , _latency_p2(get_p2, this)
    , _latency_p3(get_p3, this)
    , _latency_999(get_percetile<999, 1000>, this)
    , _latency_9999(get_percetile<9999, 10000>, this)
    , _latency_cdf(&_latency_percentile_window)
    , _latency_percentiles(get_latencies, &_latency_percentile_window)
{ __builtin_trap() /* STUB: not implemented */; }

}  // namespace detail

Vector<int64_t, 4> LatencyRecorder::latency_percentiles() const { __builtin_trap() /* STUB: not implemented */; }

int64_t LatencyRecorder::qps(time_t window_size) const { __builtin_trap() /* STUB: not implemented */; }

int LatencyRecorder::expose(const butil::StringPiece& prefix1,
                            const butil::StringPiece& prefix2) { __builtin_trap() /* STUB: not implemented */; }

int64_t LatencyRecorder::latency_percentile(double ratio) const { __builtin_trap() /* STUB: not implemented */; }

void LatencyRecorder::hide() { __builtin_trap() /* STUB: not implemented */; }

DEFINE_uint64(latency_scale_factor, 1, "latency scale factor, used by method status, etc., latency_us = latency * latency_scale_factor");

LatencyRecorder& LatencyRecorder::operator<<(int64_t latency) { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const LatencyRecorder& rec) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace bvar
