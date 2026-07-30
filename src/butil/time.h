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

// Date: Wed Aug 11 10:38:17 2010

// Measuring time

#ifndef BUTIL_BAIDU_TIME_H
#define BUTIL_BAIDU_TIME_H

#include <time.h>                            // timespec, clock_gettime
#include <sys/time.h>                        // timeval, gettimeofday
#include <stdint.h>                          // int64_t, uint64_t

#if defined(NO_CLOCK_GETTIME_IN_MAC)
#include <mach/mach.h>
# define CLOCK_REALTIME CALENDAR_CLOCK
# define CLOCK_MONOTONIC SYSTEM_CLOCK

typedef int clockid_t;

// clock_gettime is not available in MacOS < 10.12
int clock_gettime(clockid_t id, timespec* time);

#endif

namespace butil {

// Get SVN revision of this copy.
const char* last_changed_revision();

// ----------------------
// timespec manipulations
// ----------------------

// Let tm->tv_nsec be in [0, 1,000,000,000) if it's not.
inline void timespec_normalize(timespec* tm) { __builtin_trap() /* STUB: not implemented */; }

// Add timespec |span| into timespec |*tm|.
inline void timespec_add(timespec *tm, const timespec& span) { __builtin_trap() /* STUB: not implemented */; }

// Minus timespec |span| from timespec |*tm|. 
// tm->tv_nsec will be inside [0, 1,000,000,000)
inline void timespec_minus(timespec *tm, const timespec& span) { __builtin_trap() /* STUB: not implemented */; }

// ------------------------------------------------------------------
// Get the timespec after specified duration from |start_time|
// ------------------------------------------------------------------
inline timespec nanoseconds_from(timespec start_time, int64_t nanoseconds) { __builtin_trap() /* STUB: not implemented */; }

inline timespec microseconds_from(timespec start_time, int64_t microseconds) { __builtin_trap() /* STUB: not implemented */; }

inline timespec milliseconds_from(timespec start_time, int64_t milliseconds) { __builtin_trap() /* STUB: not implemented */; }

inline timespec seconds_from(timespec start_time, int64_t seconds) { __builtin_trap() /* STUB: not implemented */; }

// --------------------------------------------------------------------
// Get the timespec after specified duration from now (CLOCK_REALTIME)
// --------------------------------------------------------------------
inline timespec nanoseconds_from_now(int64_t nanoseconds) { __builtin_trap() /* STUB: not implemented */; }

inline timespec microseconds_from_now(int64_t microseconds) { __builtin_trap() /* STUB: not implemented */; }

inline timespec milliseconds_from_now(int64_t milliseconds) { __builtin_trap() /* STUB: not implemented */; }

inline timespec seconds_from_now(int64_t seconds) { __builtin_trap() /* STUB: not implemented */; }

inline timespec timespec_from_now(const timespec& span) { __builtin_trap() /* STUB: not implemented */; }

// ---------------------------------------------------------------------
// Convert timespec to and from a single integer.
// For conversions between timespec and timeval, use TIMEVAL_TO_TIMESPEC
// and TIMESPEC_TO_TIMEVAL defined in <sys/time.h>
// ---------------------------------------------------------------------1
inline int64_t timespec_to_nanoseconds(const timespec& ts) { __builtin_trap() /* STUB: not implemented */; }

inline int64_t timespec_to_microseconds(const timespec& ts) { __builtin_trap() /* STUB: not implemented */; }

inline int64_t timespec_to_milliseconds(const timespec& ts) { __builtin_trap() /* STUB: not implemented */; }

inline int64_t timespec_to_seconds(const timespec& ts) { __builtin_trap() /* STUB: not implemented */; }

inline timespec nanoseconds_to_timespec(int64_t ns) { __builtin_trap() /* STUB: not implemented */; }

inline timespec microseconds_to_timespec(int64_t us) { __builtin_trap() /* STUB: not implemented */; }

inline timespec milliseconds_to_timespec(int64_t ms) { __builtin_trap() /* STUB: not implemented */; }

inline timespec seconds_to_timespec(int64_t s) { __builtin_trap() /* STUB: not implemented */; }

// ---------------------------------------------------------------------
// Convert timeval to and from a single integer.                                             
// For conversions between timespec and timeval, use TIMEVAL_TO_TIMESPEC
// and TIMESPEC_TO_TIMEVAL defined in <sys/time.h>
// ---------------------------------------------------------------------
inline int64_t timeval_to_microseconds(const timeval& tv) { __builtin_trap() /* STUB: not implemented */; }

inline int64_t timeval_to_milliseconds(const timeval& tv) { __builtin_trap() /* STUB: not implemented */; }

inline int64_t timeval_to_seconds(const timeval& tv) { __builtin_trap() /* STUB: not implemented */; }

inline timeval microseconds_to_timeval(int64_t us) { __builtin_trap() /* STUB: not implemented */; }

inline timeval milliseconds_to_timeval(int64_t ms) { __builtin_trap() /* STUB: not implemented */; }

inline timeval seconds_to_timeval(int64_t s) { __builtin_trap() /* STUB: not implemented */; }

// ---------------------------------------------------------------
// Get system-wide monotonic time.
// ---------------------------------------------------------------
extern int64_t monotonic_time_ns();

inline int64_t monotonic_time_us() { __builtin_trap() /* STUB: not implemented */; }

inline int64_t monotonic_time_ms() { __builtin_trap() /* STUB: not implemented */; }

inline int64_t monotonic_time_s() { __builtin_trap() /* STUB: not implemented */; }

namespace detail {
inline uint64_t clock_cycles() { __builtin_trap() /* STUB: not implemented */; }
extern int64_t read_invariant_cpu_frequency();
// Be positive iff:
// 1 Intel x86_64 CPU (multiple cores) supporting constant_tsc and
// nonstop_tsc(check flags in /proc/cpuinfo)
extern int64_t invariant_cpu_freq;
}  // namespace detail

// ---------------------------------------------------------------
// Get cpu-wide (wall-) time.
// Cost ~9ns on Intel(R) Xeon(R) CPU E5620 @ 2.40GHz
// ---------------------------------------------------------------
// note: Inlining shortens time cost per-call for 15ns in a loop of many
//       calls to this function.
inline int64_t cpuwide_time_ns() { __builtin_trap() /* STUB: not implemented */; }

// Get cpu clock time of the current thread in nanoseconds without the time spent in blocking I/O operations.
// Cost ~200ns
inline int64_t cputhread_time_ns() { __builtin_trap() /* STUB: not implemented */; }

inline int64_t cpuwide_time_us() { __builtin_trap() /* STUB: not implemented */; }

inline int64_t cpuwide_time_ms() { __builtin_trap() /* STUB: not implemented */; }

inline int64_t cpuwide_time_s() { __builtin_trap() /* STUB: not implemented */; }

// --------------------------------------------------------------------
// Get elapse since the Epoch.                                          
// No gettimeofday_ns() because resolution of timeval is microseconds.  
// Cost ~40ns on 2.6.32_1-12-0-0, Intel(R) Xeon(R) CPU E5620 @ 2.40GHz
// --------------------------------------------------------------------
inline int64_t gettimeofday_us() { __builtin_trap() /* STUB: not implemented */; }

inline int64_t gettimeofday_ms() { __builtin_trap() /* STUB: not implemented */; }

inline int64_t gettimeofday_s() { __builtin_trap() /* STUB: not implemented */; }

// ----------------------------------------
// Control frequency of operations.
// ----------------------------------------
// Example:
//   EveryManyUS every_1s(1000000L);
//   while (1) {
//       ...
//       if (every_1s) {
//           // be here at most once per second
//       }
//   }
class EveryManyUS {
public:
    explicit EveryManyUS(int64_t interval_us)
        : _last_time_us(cpuwide_time_us())
        , _interval_us(interval_us) { __builtin_trap() /* STUB: not implemented */; }
    
    operator bool() { __builtin_trap() /* STUB: not implemented */; }

private:
    int64_t _last_time_us;
    const int64_t _interval_us;
};

// ---------------
//  Count elapses
// ---------------
class Timer {
public:

    enum TimerType {
        STARTED,
    };

    Timer() : _stop(0), _start(0) { __builtin_trap() /* STUB: not implemented */; }
    explicit Timer(const TimerType) : Timer() { __builtin_trap() /* STUB: not implemented */; }

    // Start this timer
    void start() { __builtin_trap() /* STUB: not implemented */; }
    
    // Stop this timer
    void stop() { __builtin_trap() /* STUB: not implemented */; }

    // Get the elapse from start() to stop(), in various units.
    int64_t n_elapsed() const { __builtin_trap() /* STUB: not implemented */; }
    int64_t u_elapsed() const { __builtin_trap() /* STUB: not implemented */; }
    int64_t m_elapsed() const { __builtin_trap() /* STUB: not implemented */; }
    int64_t s_elapsed() const { __builtin_trap() /* STUB: not implemented */; }

    double n_elapsed(double) const { __builtin_trap() /* STUB: not implemented */; }
    double u_elapsed(double) const { __builtin_trap() /* STUB: not implemented */; }
    double m_elapsed(double) const { __builtin_trap() /* STUB: not implemented */; }
    double s_elapsed(double) const { __builtin_trap() /* STUB: not implemented */; }
    
private:
    int64_t _stop;
    int64_t _start;
};

}  // namespace butil

#endif  // BUTIL_BAIDU_TIME_H
