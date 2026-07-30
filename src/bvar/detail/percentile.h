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

// Date: 2015/09/15 10:44:17

#ifndef  BVAR_DETAIL_PERCENTILE_H
#define  BVAR_DETAIL_PERCENTILE_H

#include <string.h>                     // memset memcmp
#include <stdint.h>                     // uint32_t
#include <limits>                       // std::numeric_limits
#include <ostream>                      // std::ostream
#include <algorithm>                    // std::sort
#include <math.h>                       // ceil
#include "butil/macros.h"                // ARRAY_SIZE
#include "bvar/reducer.h"               // Reducer
#include "bvar/window.h"                // Window
#include "bvar/detail/combiner.h"       // AgentCombiner
#include "bvar/detail/sampler.h"        // ReducerSampler
#include "butil/fast_rand.h"
#if WITH_BABYLON_COUNTER
#include "babylon/concurrent/counter.h"
#endif // WITH_BABYLON_COUNTER

namespace bvar {
namespace detail {

// Round of expectation of a rational number |a/b| to a natural number.
inline unsigned long round_of_expectation(unsigned long a, unsigned long b) { __builtin_trap() /* STUB: not implemented */; }

// Storing latencies inside a interval.
template <size_t SAMPLE_SIZE>
class PercentileInterval {
public:
    PercentileInterval()
        : _num_added(0)
        , _sorted(false)
        , _num_samples(0) { __builtin_trap() /* STUB: not implemented */; }

    // Get index-th sample in ascending order.
    uint32_t get_sample_at(size_t index) { __builtin_trap() /* STUB: not implemented */; }

    // Add samples of another interval. This function tries to make each
    // sample in merged _samples has (approximately) equal probability to
    // remain.
    // This method is invoked when merging ThreadLocalPercentileSamples in to
    // GlobalPercentileSamples
    template <size_t size2>
    void merge(const PercentileInterval<size2> &rhs) { __builtin_trap() /* STUB: not implemented */; }

#if WITH_BABYLON_COUNTER
    size_t merge(const babylon::ConcurrentSampler::SampleBucket& bucket) {
        auto num_added = bucket.record_num.load(std::memory_order_acquire);
        if (num_added == 0) {
            return 0;
        }
        auto num_samples = std::min(num_added, static_cast<uint32_t>(bucket.capacity));
        // If there is space, deposit directly.
        if (_num_samples + num_samples <= SAMPLE_SIZE) {
            __builtin_memcpy(_samples + _num_samples, bucket.data,
                             sizeof(uint32_t) * num_samples);
            _num_samples += num_samples;
        } else {
            // Sample probability weighting.
            float ratio = static_cast<float>(num_samples) / num_added;
            // Try to deposit directly first.
            if (_num_samples < SAMPLE_SIZE) {
                auto copy_size = SAMPLE_SIZE - _num_samples;
                num_samples -= copy_size;
                __builtin_memcpy(_samples + _num_samples,
                                 bucket.data + num_samples, sizeof(uint32_t) * copy_size);
            }
            // The remaining samples are stored according to probability.
            for (size_t i = 0; i < num_samples; ++i) {
                auto index = butil::fast_rand() %
                    static_cast<uint64_t>((_num_added + i) * ratio + 1);
                if (index < SAMPLE_SIZE) {
                    _samples[index] = bucket.data[i];
                }
            }
            _num_samples = SAMPLE_SIZE;
        }
        _num_added += num_added;
        return num_added;
    }
#endif // WITH_BABYLON_COUNTER

    // Randomly pick n samples from mutable_rhs to |this|
    template <size_t size2>
    void merge_with_expectation(PercentileInterval<size2>& mutable_rhs, size_t n) {
        CHECK(n <= mutable_rhs._num_samples);
        _num_added += mutable_rhs._num_added;
        if (_num_samples + n <= SAMPLE_SIZE && n == mutable_rhs._num_samples) {
            memcpy(_samples + _num_samples, mutable_rhs._samples, sizeof(_samples[0]) * n);
            _num_samples += n;
            return;
        }
        for (size_t i = 0; i < n; ++i) {
            size_t index = butil::fast_rand_less_than(mutable_rhs._num_samples - i);
            if (_num_samples < SAMPLE_SIZE) {
                _samples[_num_samples++] = mutable_rhs._samples[index];
            } else {
                _samples[butil::fast_rand_less_than(_num_samples)]
                        = mutable_rhs._samples[index];
            }
            std::swap(mutable_rhs._samples[index],
                      mutable_rhs._samples[mutable_rhs._num_samples - i - 1]);
        }
    }

    // Add an unsigned 32-bit latency (what percentile actually accepts) to a
    // non-full interval, which is invoked by Percentile::operator<< to add a
    // sample into the ThreadLocalPercentileSamples.
    // Returns true if the input was stored.
    bool add32(uint32_t x) {
        if (BAIDU_UNLIKELY(_num_samples >= SAMPLE_SIZE)) {
            LOG(ERROR) << "This interval was full";
            return false;
        }
        ++_num_added;
        _samples[_num_samples++] = x;
        return true;
    }

    // Add a signed latency.
    bool add64(int64_t x) {
        if (x >= 0) {
            return add32((uint32_t)x);
        }
        return false;
    }

    // Remove all samples inside.
    void clear() {
        _num_added = 0;
        _sorted = false;
        _num_samples = 0;
    }

    // True if no more room for new samples.
    bool full() const { return _num_samples == SAMPLE_SIZE; }

    // True if there's no samples.
    bool empty() const { return !_num_samples; }

    // #samples ever added by calling add*()
    uint32_t added_count() const { return _num_added; }

    // #samples stored.
    uint32_t sample_count() const { return _num_samples; }

    // For debuggin.
    void describe(std::ostream &os) const {
        os << "(num_added=" << added_count() << ")[";
        for (size_t j = 0; j < _num_samples; ++j) {
            os << ' ' << _samples[j];
        }
        os << " ]";
    }

    // True if two PercentileInterval are exactly same, namely same # of added and
    // same samples, mainly for debuggin.
    bool operator==(const PercentileInterval& rhs) const {
        return (_num_added == rhs._num_added &&
                _num_samples == rhs._num_samples &&
                memcmp(_samples, rhs._samples,  _num_samples * sizeof(uint32_t)) == 0);
    }

private:
template <size_t size2> friend class PercentileInterval;
    BAIDU_CASSERT(SAMPLE_SIZE <= 65536, SAMPLE_SIZE_must_be_16bit);

    uint32_t _num_added;
    bool _sorted;
    uint16_t _num_samples;
    uint32_t _samples[SAMPLE_SIZE];
};

static const size_t NUM_INTERVALS = 32;

// This declartion is a must for gcc 3.4
class AddLatency;

// Group of PercentileIntervals.
template <size_t SAMPLE_SIZE_IN>
class PercentileSamples {
public:
#if !WITH_BABYLON_COUNTER
friend class AddLatency;
#endif // WITH_BABYLON_COUNTER

    static const size_t SAMPLE_SIZE = SAMPLE_SIZE_IN;
    
    PercentileSamples() { __builtin_trap() /* STUB: not implemented */; }

    ~PercentileSamples() { __builtin_trap() /* STUB: not implemented */; }

    // Copy-construct from another PercentileSamples.
    // Copy/assigning happen at per-second scale. should be OK.
    PercentileSamples(const PercentileSamples& rhs) { __builtin_trap() /* STUB: not implemented */; }

    // Assign from another PercentileSamples.
    // Notice that we keep empty _intervals to avoid future allocations.
    void operator=(const PercentileSamples& rhs) { __builtin_trap() /* STUB: not implemented */; }
    
    // Get the `ratio'-ile value. E.g. 0.99 means 99%-ile value.
    // Since we store samples in different intervals internally. We first
    // address the interval by multiplying ratio with _num_added, then
    // find the sample inside the interval. We've tested an alternative
    // method that store all samples together w/o any intervals (or in another
    // word, only one interval), the method is much simpler but is not as
    // stable as current impl. CDF plotted by the method changes dramatically
    // from seconds to seconds. It seems that separating intervals probably
    // keep more long-tail values.
    uint32_t get_number(double ratio) { __builtin_trap() /* STUB: not implemented */; }

    // Add samples in another PercentileSamples.
    template <size_t size2>
    void merge(const PercentileSamples<size2> &rhs) { __builtin_trap() /* STUB: not implemented */; }

#if WITH_BABYLON_COUNTER
    void merge(const babylon::ConcurrentSampler::SampleBucket& bucket, size_t index) { __builtin_trap() /* STUB: not implemented */; }
#endif // WITH_BABYLON_COUNTER

    // Combine multiple into a single PercentileSamples
    template <typename Iterator>
    void combine_of(const Iterator& begin, const Iterator& end) { __builtin_trap() /* STUB: not implemented */; }

   // For debuggin.
    void describe(std::ostream &os) const { __builtin_trap() /* STUB: not implemented */; }

    // True if intervals of two PercentileSamples are exactly same.
    bool operator==(const PercentileSamples& rhs) const { __builtin_trap() /* STUB: not implemented */; }

private:
template <size_t size1> friend class PercentileSamples;

    // Get/create interval on-demand.
    PercentileInterval<SAMPLE_SIZE>& get_interval_at(size_t index) { __builtin_trap() /* STUB: not implemented */; }
    // sum of _num_added of all intervals. we update this value after any
    // changes to intervals inside to make it O(1)-time accessible.
    size_t _num_added;
    PercentileInterval<SAMPLE_SIZE>* _intervals[NUM_INTERVALS];
};

template <size_t sz> const size_t PercentileSamples<sz>::SAMPLE_SIZE;

template <size_t size>
std::ostream &operator<<(std::ostream &os, const PercentileInterval<size> &p) { __builtin_trap() /* STUB: not implemented */; }

template <size_t size>
std::ostream &operator<<(std::ostream &os, const PercentileSamples<size> &p) { __builtin_trap() /* STUB: not implemented */; }

// NOTE: we intentionally minus 2 uint32_t from sample-size to make the struct
// size be power of 2 and more friendly to memory allocators.
typedef PercentileSamples<254> GlobalPercentileSamples;
typedef PercentileSamples<30> ThreadLocalPercentileSamples;

namespace detail {
struct AddPercentileSamples {
    template <size_t size1, size_t size2>
    void operator()(PercentileSamples<size1> &b1,
                    const PercentileSamples<size2> &b2) const {
        b1.merge(b2);
    }
};
} // namespace detail

// A specialized reducer for finding the percentile of latencies.
// NOTE: DON'T use it directly, use LatencyRecorder instead.
#if !WITH_BABYLON_COUNTER
class Percentile {
public:
    typedef GlobalPercentileSamples value_type;
    typedef ReducerSampler<Percentile, GlobalPercentileSamples,
                           detail::AddPercentileSamples, VoidOp>sampler_type;
    typedef AgentCombiner <GlobalPercentileSamples,
                           ThreadLocalPercentileSamples,
                           detail::AddPercentileSamples> combiner_type;
    typedef combiner_type::self_shared_type shared_combiner_type;
    typedef combiner_type::Agent agent_type;

    Percentile();
    ~Percentile();

    detail::AddPercentileSamples op() const { __builtin_trap() /* STUB: not implemented */; }
    VoidOp inv_op() const { __builtin_trap() /* STUB: not implemented */; }

    // The sampler for windows over percentile.
    sampler_type* get_sampler() { __builtin_trap() /* STUB: not implemented */; }
    
    value_type reset();
    
    value_type get_value() const;
    
    Percentile& operator<<(int64_t latency);

    bool valid() const { __builtin_trap() /* STUB: not implemented */; }
    
    // This name is useful for warning negative latencies in operator<<
    void set_debug_name(const butil::StringPiece& name) { __builtin_trap() /* STUB: not implemented */; }

private:
    DISALLOW_COPY_AND_ASSIGN(Percentile);

    shared_combiner_type _combiner;
    sampler_type* _sampler;
    std::string _debug_name;
};
#else
class Percentile {
public:
    typedef GlobalPercentileSamples value_type;
    typedef detail::AddPercentileSamples AddPercentileSamples;
    typedef AddPercentileSamples Op;
    typedef VoidOp InvOp;
    typedef ReducerSampler<Percentile, value_type, Op, InvOp> sampler_type;

    Percentile() { __builtin_trap() /* STUB: not implemented */; }

    DISALLOW_COPY_AND_MOVE(Percentile);
    ~Percentile() noexcept { __builtin_trap() /* STUB: not implemented */; }

    Op op() const { __builtin_trap() /* STUB: not implemented */; }
    InvOp inv_op() const { __builtin_trap() /* STUB: not implemented */; }

    sampler_type* get_sampler() { __builtin_trap() /* STUB: not implemented */; }

    value_type reset();

    value_type get_value() const { __builtin_trap() /* STUB: not implemented */; }

    Percentile& operator<<(int64_t value);

    bool valid() const { __builtin_trap() /* STUB: not implemented */; }

    // This name is useful for warning negative latencies in operator<<
    void set_debug_name(const butil::StringPiece& name) { __builtin_trap() /* STUB: not implemented */; }

private:
    babylon::ConcurrentSampler _concurrent_sampler;
    sampler_type* _sampler{nullptr};
    std::string _debug_name;
};
#endif // WITH_BABYLON_COUNTER

}  // namespace detail
}  // namespace bvar

#endif  //BVAR_DETAIL_PERCENTILE_H
