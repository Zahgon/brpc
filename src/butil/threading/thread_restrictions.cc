// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/threading/thread_restrictions.h"

#if ENABLE_THREAD_RESTRICTIONS

#include "butil/lazy_instance.h"
#include "butil/logging.h"
#include "butil/threading/thread_local.h"

namespace butil {

namespace {

LazyInstance<ThreadLocalBoolean>::Leaky
    g_io_disallowed = LAZY_INSTANCE_INITIALIZER;

LazyInstance<ThreadLocalBoolean>::Leaky
    g_singleton_disallowed = LAZY_INSTANCE_INITIALIZER;

LazyInstance<ThreadLocalBoolean>::Leaky
    g_wait_disallowed = LAZY_INSTANCE_INITIALIZER;

}  // anonymous namespace

// static
bool ThreadRestrictions::SetIOAllowed(bool allowed) { __builtin_trap() /* STUB: not implemented */; }

// static
void ThreadRestrictions::AssertIOAllowed() { __builtin_trap() /* STUB: not implemented */; }

// static
bool ThreadRestrictions::SetSingletonAllowed(bool allowed) { __builtin_trap() /* STUB: not implemented */; }

// static
void ThreadRestrictions::AssertSingletonAllowed() { __builtin_trap() /* STUB: not implemented */; }

// static
void ThreadRestrictions::DisallowWaiting() { __builtin_trap() /* STUB: not implemented */; }

// static
void ThreadRestrictions::AssertWaitAllowed() { __builtin_trap() /* STUB: not implemented */; }

bool ThreadRestrictions::SetWaitAllowed(bool allowed) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil

#endif  // ENABLE_THREAD_RESTRICTIONS
