// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/synchronization/condition_variable.h"

#include <errno.h>
#include <sys/time.h>

#include "butil/logging.h"
#include "butil/synchronization/lock.h"
#include "butil/threading/thread_restrictions.h"
#include "butil/time/time.h"

namespace butil {

ConditionVariable::ConditionVariable(Mutex* user_lock)
    : user_mutex_(user_lock->native_handle()) { __builtin_trap() /* STUB: not implemented */; }

ConditionVariable::~ConditionVariable() { __builtin_trap() /* STUB: not implemented */; }

void ConditionVariable::Wait() { __builtin_trap() /* STUB: not implemented */; }

void ConditionVariable::TimedWait(const TimeDelta& max_time) { __builtin_trap() /* STUB: not implemented */; }

void ConditionVariable::Broadcast() { __builtin_trap() /* STUB: not implemented */; }

void ConditionVariable::Signal() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
