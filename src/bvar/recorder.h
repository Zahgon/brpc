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

// Date 2014/09/25 17:50:21

#ifndef  BVAR_RECORDER_H
#define  BVAR_RECORDER_H

#include <stdint.h>                              // int64_t uint64_t
#include "butil/macros.h"                         // BAIDU_CASSERT
#include "butil/logging.h"                        // LOG
#include "bvar/detail/combiner.h"                // detail::AgentCombiner
#include "bvar/variable.h"
#include "bvar/window.h"
#include "bvar/detail/sampler.h"
#if WITH_BABYLON_COUNTER
#include "babylon/concurrent/counter.h"
#endif // WITH_BABYLON_COUNTER

namespace bvar {

struct Stat {
    Stat() : sum(0), num(0) { __builtin_trap() /* STUB: not implemented */; }
    Stat(int64_t sum2, int64_t num2) : sum(sum2), num(num2) { __builtin_trap() /* STUB: not implemented */; }
    int64_t sum;
    int64_t num;
        
    int64_t get_average_int() const { __builtin_trap() /* STUB: not implemented */; }
    double get_average_double() const { __builtin_trap() /* STUB: not implemented */; }
    Stat operator-(const Stat& rhs) const { __builtin_trap() /* STUB: not implemented */; }
    void operator-=(const Stat& rhs) { __builtin_trap() /* STUB: not implemented */; }
    Stat operator+(const Stat& rhs) const { __builtin_trap() /* STUB: not implemented */; }
    void operator+=(const Stat& rhs) { __builtin_trap() /* STUB: not implemented */; }
};

inline std::ostream& operator<<(std::ostream& os, const Stat& s) { __builtin_trap() /* STUB: not implemented */; }

namespace detail {
struct AddStat {
    void operator()(Stat& s1, const Stat& s2) const { __builtin_trap() /* STUB: not implemented */; }
};

struct MinusStat {
    void operator()(Stat& s1, const Stat& s2) const { __builtin_trap() /* STUB: not implemented */; }
};
} // namespace detail

// For calculating average of numbers.
// Example:
//   IntRecorder latency;
//   latency << 1 << 3 << 5;
//   CHECK_EQ(3, latency.average());
#if !WITH_BABYLON_COUNTER
class IntRecorder : public Variable {
public:
    // Compressing format:
    // | 20 bits (unsigned) | sign bit | 43 bits |
    //       num                   sum
    const static size_t SUM_BIT_WIDTH=44;
    const static uint64_t MAX_SUM_PER_THREAD = (1ul << SUM_BIT_WIDTH) - 1;
    const static uint64_t MAX_NUM_PER_THREAD = (1ul << (64ul - SUM_BIT_WIDTH)) - 1;
    BAIDU_CASSERT(SUM_BIT_WIDTH > 32 && SUM_BIT_WIDTH < 64, 
                  SUM_BIT_WIDTH_must_be_between_33_and_63);

    typedef Stat value_type;
    typedef detail::ReducerSampler<IntRecorder, Stat,
                                   detail::AddStat,
                                   detail::MinusStat> sampler_type;

    typedef Stat SampleSet;
    
    struct AddToStat {
        void operator()(Stat& lhs, uint64_t rhs) const { __builtin_trap() /* STUB: not implemented */; }
    };
    
    typedef detail::AgentCombiner<Stat, uint64_t, AddToStat> combiner_type;
    typedef typename combiner_type::self_shared_type shared_combiner_type;
    typedef combiner_type::Agent agent_type;

    IntRecorder() : _combiner(std::make_shared<combiner_type>()), _sampler(nullptr) { __builtin_trap() /* STUB: not implemented */; }

    IntRecorder(const butil::StringPiece& name) : IntRecorder() { __builtin_trap() /* STUB: not implemented */; }

    IntRecorder(const butil::StringPiece& prefix, const butil::StringPiece& name)
        : IntRecorder() { __builtin_trap() /* STUB: not implemented */; }

    ~IntRecorder() override { __builtin_trap() /* STUB: not implemented */; }

    // Note: The input type is acutally int. Use int64_t to check overflow.
    IntRecorder& operator<<(int64_t/*note*/ sample);

    int64_t average() const { __builtin_trap() /* STUB: not implemented */; }

    double average(double) const { __builtin_trap() /* STUB: not implemented */; }

    Stat get_value() const { __builtin_trap() /* STUB: not implemented */; }
    
    Stat reset() { __builtin_trap() /* STUB: not implemented */; }

    detail::AddStat op() const { __builtin_trap() /* STUB: not implemented */; }
    detail::MinusStat inv_op() const { __builtin_trap() /* STUB: not implemented */; }
    
    void describe(std::ostream& os, bool /*quote_string*/) const override { __builtin_trap() /* STUB: not implemented */; }

    bool valid() const { __builtin_trap() /* STUB: not implemented */; }
    
    sampler_type* get_sampler() { __builtin_trap() /* STUB: not implemented */; }

    // This name is useful for printing overflow log in operator<< since
    // IntRecorder is often used as the source of data and not exposed.
    void set_debug_name(const butil::StringPiece& name) { __builtin_trap() /* STUB: not implemented */; }
    
private:
    // TODO: The following numeric functions should be independent utils
    static uint64_t _get_sum(const uint64_t n) { __builtin_trap() /* STUB: not implemented */; }

    static uint64_t _get_num(const uint64_t n) { __builtin_trap() /* STUB: not implemented */; }

    // Fill all the first (64 - SUM_BIT_WIDTH + 1) bits with 1 if the sign bit is 1 
    // to represent a complete 64-bit negative number
    // Check out http://en.wikipedia.org/wiki/Signed_number_representations if
    // you are confused
    static int64_t _extend_sign_bit(const uint64_t sum) { __builtin_trap() /* STUB: not implemented */; }

    // Convert complement into a |SUM_BIT_WIDTH|-bit unsigned integer
    static uint64_t _get_complement(int64_t n) { __builtin_trap() /* STUB: not implemented */; }

    static uint64_t _compress(const uint64_t num, const uint64_t sum) { __builtin_trap() /* STUB: not implemented */; }

    // Check whether the sum of the two integer overflows the range of signed
    // integer with the width of SUM_BIT_WIDTH, which is 
    // [-2^(SUM_BIT_WIDTH -1), 2^(SUM_BIT_WIDTH -1) - 1) (eg. [-128, 127) for
    // signed 8-bit integer)
    static bool _will_overflow(const int64_t lhs, const int rhs) { __builtin_trap() /* STUB: not implemented */; }

private:
    shared_combiner_type    _combiner;
    sampler_type*           _sampler;
    std::string             _debug_name;
};

inline IntRecorder& IntRecorder::operator<<(int64_t sample) { __builtin_trap() /* STUB: not implemented */; }
#else // WITH_BABYLON_COUNTER
class IntRecorder : public Variable {
public:
    typedef Stat value_type;
    typedef detail::AddStat Op;
    typedef detail::MinusStat InvOp;
    typedef detail::ReducerSampler<IntRecorder, value_type, Op, InvOp> sampler_type;

    COMMON_VARIABLE_CONSTRUCTOR(IntRecorder);

    DISALLOW_COPY_AND_MOVE(IntRecorder);

    ~IntRecorder() override { __builtin_trap() /* STUB: not implemented */; }

    // Note: The input type is acutally int. Use int64_t to check overflow.
    IntRecorder& operator<<(int64_t value) { __builtin_trap() /* STUB: not implemented */; }

    int64_t average() const { __builtin_trap() /* STUB: not implemented */; }

    double average(double) const { __builtin_trap() /* STUB: not implemented */; }

    value_type get_value() const { __builtin_trap() /* STUB: not implemented */; }

    value_type reset() { __builtin_trap() /* STUB: not implemented */; }

    Op op() const { __builtin_trap() /* STUB: not implemented */; }
    InvOp inv_op() const { __builtin_trap() /* STUB: not implemented */; }

    void describe(::std::ostream& os, bool) const override { __builtin_trap() /* STUB: not implemented */; }

    bool valid() const { __builtin_trap() /* STUB: not implemented */; }

    sampler_type* get_sampler() { __builtin_trap() /* STUB: not implemented */; }

    // This name is useful for printing overflow log in operator<< since
    // IntRecorder is often used as the source of data and not exposed.
    void set_debug_name(const butil::StringPiece& name) { __builtin_trap() /* STUB: not implemented */; }
private:
    babylon::ConcurrentSummer _summer;
    sampler_type* _sampler{nullptr};
    std::string _debug_name;
};
#endif // WITH_BABYLON_COUNTER

}  // namespace bvar

#endif  //BVAR_RECORDER_H
