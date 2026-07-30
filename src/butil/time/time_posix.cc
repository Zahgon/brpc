// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/time/time.h"

#include <stdint.h>
#include <sys/time.h>
#include <time.h>
#if defined(OS_ANDROID) && !defined(__LP64__)
#include <time64.h>
#endif
#include <unistd.h>

#include <limits>
#include <ostream>

#include "butil/basictypes.h"
#include "butil/logging.h"
#include "butil/port.h"
#include "butil/build_config.h"

#if defined(OS_ANDROID)
#include "butil/os_compat_android.h"
#elif defined(OS_NACL)
#include "butil/os_compat_nacl.h"
#endif

namespace {

#if !defined(OS_MACOSX)
// Define a system-specific SysTime that wraps either to a time_t or
// a time64_t depending on the host system, and associated convertion.
// See crbug.com/162007
#if defined(OS_ANDROID) && !defined(__LP64__)
typedef time64_t SysTime;

SysTime SysTimeFromTimeStruct(struct tm* timestruct, bool is_local) { __builtin_trap() /* STUB: not implemented */; }

void SysTimeToTimeStruct(SysTime t, struct tm* timestruct, bool is_local) { __builtin_trap() /* STUB: not implemented */; }

#else  // OS_ANDROID && !__LP64__
typedef time_t SysTime;

SysTime SysTimeFromTimeStruct(struct tm* timestruct, bool is_local) { __builtin_trap() /* STUB: not implemented */; }

void SysTimeToTimeStruct(SysTime t, struct tm* timestruct, bool is_local) { __builtin_trap() /* STUB: not implemented */; }
#endif  // OS_ANDROID

// Helper function to get results from clock_gettime() as TimeTicks object.
// Minimum requirement is MONOTONIC_CLOCK to be supported on the system.
// FreeBSD 6 has CLOCK_MONOTONIC but defines _POSIX_MONOTONIC_CLOCK to -1.
#if (defined(OS_POSIX) &&                                               \
     defined(_POSIX_MONOTONIC_CLOCK) && _POSIX_MONOTONIC_CLOCK >= 0) || \
    defined(OS_BSD) || defined(OS_ANDROID)
butil::TimeTicks ClockNow(clockid_t clk_id) { __builtin_trap() /* STUB: not implemented */; }
#else  // _POSIX_MONOTONIC_CLOCK
#error No usable tick clock function on this platform.
#endif  // _POSIX_MONOTONIC_CLOCK
#endif  // !defined(OS_MACOSX)

}  // namespace

namespace butil {

struct timespec TimeDelta::ToTimeSpec() const { __builtin_trap() /* STUB: not implemented */; }

#if !defined(OS_MACOSX)
// The Time routines in this file use standard POSIX routines, or almost-
// standard routines in the case of timegm.  We need to use a Mach-specific
// function for TimeTicks::Now() on Mac OS X.

// Time -----------------------------------------------------------------------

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
Time Time::NowFromSystemTime() { __builtin_trap() /* STUB: not implemented */; }

void Time::Explode(bool is_local, Exploded* exploded) const { __builtin_trap() /* STUB: not implemented */; }

// static
Time Time::FromExploded(bool is_local, const Exploded& exploded) { __builtin_trap() /* STUB: not implemented */; }

// TimeTicks ------------------------------------------------------------------
// static
TimeTicks TimeTicks::Now() { __builtin_trap() /* STUB: not implemented */; }

// static
TimeTicks TimeTicks::HighResNow() { __builtin_trap() /* STUB: not implemented */; }

// static
bool TimeTicks::IsHighResNowFastAndReliable() { __builtin_trap() /* STUB: not implemented */; }

// static
TimeTicks TimeTicks::ThreadNow() { __builtin_trap() /* STUB: not implemented */; }

// Use the Chrome OS specific system-wide clock.
#if defined(OS_CHROMEOS)
// static
TimeTicks TimeTicks::NowFromSystemTraceTime() { __builtin_trap() /* STUB: not implemented */; }

#else  // !defined(OS_CHROMEOS)

// static
TimeTicks TimeTicks::NowFromSystemTraceTime() { __builtin_trap() /* STUB: not implemented */; }

#endif  // defined(OS_CHROMEOS)

#endif  // !OS_MACOSX

// static
Time Time::FromTimeVal(struct timeval t) { __builtin_trap() /* STUB: not implemented */; }

struct timeval Time::ToTimeVal() const { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
