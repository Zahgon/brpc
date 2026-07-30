// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/time/time.h"

#include <limits>
#include <ostream>

#include "butil/float_util.h"
#include "butil/lazy_instance.h"
#include "butil/logging.h"

namespace butil {

// TimeDelta ------------------------------------------------------------------

// static
TimeDelta TimeDelta::Max() { __builtin_trap() /* STUB: not implemented */; }

int TimeDelta::InDays() const { __builtin_trap() /* STUB: not implemented */; }

int TimeDelta::InHours() const { __builtin_trap() /* STUB: not implemented */; }

int TimeDelta::InMinutes() const { __builtin_trap() /* STUB: not implemented */; }

double TimeDelta::InSecondsF() const { __builtin_trap() /* STUB: not implemented */; }

int64_t TimeDelta::InSeconds() const { __builtin_trap() /* STUB: not implemented */; }

double TimeDelta::InMillisecondsF() const { __builtin_trap() /* STUB: not implemented */; }

int64_t TimeDelta::InMilliseconds() const { __builtin_trap() /* STUB: not implemented */; }

int64_t TimeDelta::InMillisecondsRoundedUp() const { __builtin_trap() /* STUB: not implemented */; }

int64_t TimeDelta::InMicroseconds() const { __builtin_trap() /* STUB: not implemented */; }

// Time -----------------------------------------------------------------------

// static
Time Time::Max() { __builtin_trap() /* STUB: not implemented */; }

// static
Time Time::FromTimeT(time_t tt) { __builtin_trap() /* STUB: not implemented */; }

time_t Time::ToTimeT() const { __builtin_trap() /* STUB: not implemented */; }

// static
Time Time::FromDoubleT(double dt) { __builtin_trap() /* STUB: not implemented */; }

double Time::ToDoubleT() const { __builtin_trap() /* STUB: not implemented */; }

#if defined(OS_POSIX)
// static
Time Time::FromTimeSpec(const timespec& ts) { __builtin_trap() /* STUB: not implemented */; }
#endif

// static
Time Time::FromJsTime(double ms_since_epoch) { __builtin_trap() /* STUB: not implemented */; }

double Time::ToJsTime() const { __builtin_trap() /* STUB: not implemented */; }

int64_t Time::ToJavaTime() const { __builtin_trap() /* STUB: not implemented */; }

// static
Time Time::UnixEpoch() { __builtin_trap() /* STUB: not implemented */; }

Time Time::LocalMidnight() const { __builtin_trap() /* STUB: not implemented */; }

// static
bool Time::FromStringInternal(const char* time_string,
                              bool is_local,
                              Time* parsed_time) { __builtin_trap() /* STUB: not implemented */; }

// Local helper class to hold the conversion from Time to TickTime at the
// time of the Unix epoch.
class UnixEpochSingleton {
 public:
  UnixEpochSingleton()
      : unix_epoch_(TimeTicks::Now() - (Time::Now() - Time::UnixEpoch())) { __builtin_trap() /* STUB: not implemented */; }

  TimeTicks unix_epoch() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  const TimeTicks unix_epoch_;

  DISALLOW_COPY_AND_ASSIGN(UnixEpochSingleton);
};

static LazyInstance<UnixEpochSingleton>::Leaky
    leaky_unix_epoch_singleton_instance = LAZY_INSTANCE_INITIALIZER;

// Static
TimeTicks TimeTicks::UnixEpoch() { __builtin_trap() /* STUB: not implemented */; }

// Time::Exploded -------------------------------------------------------------

inline bool is_in_range(int value, int lo, int hi) { __builtin_trap() /* STUB: not implemented */; }

bool Time::Exploded::HasValidValues() const { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
