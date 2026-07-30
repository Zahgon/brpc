// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/threading/platform_thread.h"

#include <errno.h>
#include <sched.h>

#include "butil/lazy_instance.h"
#include "butil/logging.h"
#include "butil/memory/scoped_ptr.h"
#include "butil/safe_strerror_posix.h"
#include "butil/threading/thread_id_name_manager.h"
#include "butil/threading/thread_restrictions.h"

#if !defined(OS_NACL)
#include <sys/prctl.h>
#include <sys/resource.h>
#include <sys/syscall.h>
#include <sys/time.h>
#include <unistd.h>
#endif

namespace butil {

namespace {

int ThreadNiceValue(ThreadPriority priority) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace

// NOTE(gejun): PR_SET_NAME was added in 2.6.9, should be working on most of
// our machines, but missing from our linux headers.
#if !defined(PR_SET_NAME)
#define PR_SET_NAME 15
#endif

// static
void PlatformThread::SetName(const char* name) { __builtin_trap() /* STUB: not implemented */; }
// static
void PlatformThread::SetNameSimple(const char* name) { __builtin_trap() /* STUB: not implemented */; }

// static
void PlatformThread::SetThreadPriority(PlatformThreadHandle handle,
                                       ThreadPriority priority) { __builtin_trap() /* STUB: not implemented */; }

void InitThreading() { __builtin_trap() /* STUB: not implemented */; }

void InitOnThread() { __builtin_trap() /* STUB: not implemented */; }

void TerminateOnThread() { __builtin_trap() /* STUB: not implemented */; }

size_t GetDefaultThreadStackSize(const pthread_attr_t& attributes) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
