// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/threading/watchdog.h"

#include "butil/compiler_specific.h"
#include "butil/lazy_instance.h"
#include "butil/logging.h"
#include "butil/threading/platform_thread.h"

namespace butil {

namespace {

// When the debugger breaks (when we alarm), all the other alarms that are
// armed will expire (also alarm).  To diminish this effect, we track any
// delay due to debugger breaks, and we *try* to adjust the effective start
// time of other alarms to step past the debugging break.
// Without this safety net, any alarm will typically trigger a host of follow
// on alarms from callers that specify old times.

struct StaticData {
  // Lock for access of static data...
  Lock lock;

  // When did we last alarm and get stuck (for a while) in a debugger?
  TimeTicks last_debugged_alarm_time;

  // How long did we sit on a break in the debugger?
  TimeDelta last_debugged_alarm_delay;
};

LazyInstance<StaticData>::Leaky g_static_data = LAZY_INSTANCE_INITIALIZER;

}  // namespace

// Start thread running in a Disarmed state.
Watchdog::Watchdog(const TimeDelta& duration,
                   const std::string& thread_watched_name,
                   bool enabled)
  : enabled_(enabled),
    lock_(),
    condition_variable_(&lock_),
    state_(DISARMED),
    duration_(duration),
    thread_watched_name_(thread_watched_name),
    delegate_(this) { __builtin_trap() /* STUB: not implemented */; }

// Notify watchdog thread, and wait for it to finish up.
Watchdog::~Watchdog() { __builtin_trap() /* STUB: not implemented */; }

void Watchdog::Cleanup() { __builtin_trap() /* STUB: not implemented */; }

bool Watchdog::IsJoinable() { __builtin_trap() /* STUB: not implemented */; }

void Watchdog::Arm() { __builtin_trap() /* STUB: not implemented */; }

void Watchdog::ArmSomeTimeDeltaAgo(const TimeDelta& time_delta) { __builtin_trap() /* STUB: not implemented */; }

// Start clock for watchdog.
void Watchdog::ArmAtStartTime(const TimeTicks start_time) { __builtin_trap() /* STUB: not implemented */; }

// Disable watchdog so that it won't do anything when time expires.
void Watchdog::Disarm() { __builtin_trap() /* STUB: not implemented */; }

void Watchdog::Alarm() { __builtin_trap() /* STUB: not implemented */; }

//------------------------------------------------------------------------------
// Internal private methods that the watchdog thread uses.

void Watchdog::ThreadDelegate::ThreadMain() { __builtin_trap() /* STUB: not implemented */; }

void Watchdog::ThreadDelegate::SetThreadName() const { __builtin_trap() /* STUB: not implemented */; }

// static
void Watchdog::ResetStaticData() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
