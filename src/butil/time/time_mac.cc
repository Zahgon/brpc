// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/time/time.h"

#include <CoreFoundation/CFDate.h>
#include <CoreFoundation/CFTimeZone.h>
#include <mach/mach.h>
#include <mach/mach_time.h>
#include <sys/sysctl.h>
#include <sys/time.h>
#include <sys/types.h>
#include <time.h>

#include "butil/basictypes.h"
#include "butil/logging.h"
#include "butil/mac/scoped_cftyperef.h"
#include "butil/mac/scoped_mach_port.h"

namespace {

uint64_t ComputeCurrentTicks() { __builtin_trap() /* STUB: not implemented */; }

uint64_t ComputeThreadTicks() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace

namespace butil {

// The Time routines in this file use Mach and CoreFoundation APIs, since the
// POSIX definition of time_t in Mac OS X wraps around after 2038--and
// there are already cookie expiration dates, etc., past that time out in
// the field.  Using CFDate prevents that problem, and using mach_absolute_time
// for TimeTicks gives us nice high-resolution interval timing.

// Time -----------------------------------------------------------------------

// Core Foundation uses a double second count since 2001-01-01 00:00:00 UTC.
// The UNIX epoch is 1970-01-01 00:00:00 UTC.
// Windows uses a Gregorian epoch of 1601.  We need to match this internally
// so that our time representations match across all platforms.  See bug 14734.
//   irb(main):010:0> Time.at(0).getutc()
//   => Thu Jan 01 00:00:00 UTC 1970
//   irb(main):011:0> Time.at(-11644473600).getutc()
//   => Mon Jan 01 00:00:00 UTC 1601
static const int64_t kWindowsEpochDeltaSeconds = GG_INT64_C(11644473600);

// static
const int64_t Time::kWindowsEpochDeltaMicroseconds =
    kWindowsEpochDeltaSeconds * Time::kMicrosecondsPerSecond;

// Some functions in time.cc use time_t directly, so we provide an offset
// to convert from time_t (Unix epoch) and internal (Windows epoch).
// static
const int64_t Time::kTimeTToMicrosecondsOffset = kWindowsEpochDeltaMicroseconds;

// static
Time Time::Now() { __builtin_trap() /* STUB: not implemented */; }

// static
Time Time::FromCFAbsoluteTime(CFAbsoluteTime t) { __builtin_trap() /* STUB: not implemented */; }

CFAbsoluteTime Time::ToCFAbsoluteTime() const { __builtin_trap() /* STUB: not implemented */; }

// static
Time Time::NowFromSystemTime() { __builtin_trap() /* STUB: not implemented */; }

// static
Time Time::FromExploded(bool is_local, const Exploded& exploded) { __builtin_trap() /* STUB: not implemented */; }

void Time::Explode(bool is_local, Exploded* exploded) const { __builtin_trap() /* STUB: not implemented */; }

// TimeTicks ------------------------------------------------------------------

// static
TimeTicks TimeTicks::Now() { __builtin_trap() /* STUB: not implemented */; }

// static
TimeTicks TimeTicks::HighResNow() { __builtin_trap() /* STUB: not implemented */; }

// static
bool TimeTicks::IsHighResNowFastAndReliable() { __builtin_trap() /* STUB: not implemented */; }

// static
TimeTicks TimeTicks::ThreadNow() { __builtin_trap() /* STUB: not implemented */; }

// static
TimeTicks TimeTicks::NowFromSystemTraceTime() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
