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
#include "butil/synchronization/waitable_event.h"
#include "butil/threading/thread_id_name_manager.h"
#include "butil/threading/thread_restrictions.h"

#if defined(OS_MACOSX)
#include <sys/resource.h>
#include <algorithm>
#endif

#if defined(OS_LINUX)
#include <sys/prctl.h>
#include <sys/resource.h>
#include <sys/syscall.h>
#include <sys/time.h>
#include <unistd.h>
#endif

namespace butil {

void InitThreading();
void InitOnThread();
void TerminateOnThread();
size_t GetDefaultThreadStackSize(const pthread_attr_t& attributes);

namespace {

struct ThreadParams {
  ThreadParams()
      : delegate(NULL),
        joinable(false),
        priority(kThreadPriority_Normal),
        handle(NULL),
        handle_set(false, false) { __builtin_trap() /* STUB: not implemented */; }

  PlatformThread::Delegate* delegate;
  bool joinable;
  ThreadPriority priority;
  PlatformThreadHandle* handle;
  WaitableEvent handle_set;
};

void* ThreadFunc(void* params) { __builtin_trap() /* STUB: not implemented */; }

bool CreateThread(size_t stack_size, bool joinable,
                  PlatformThread::Delegate* delegate,
                  PlatformThreadHandle* thread_handle,
                  ThreadPriority priority) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace

// static
PlatformThreadId PlatformThread::CurrentId() { __builtin_trap() /* STUB: not implemented */; }

// static
PlatformThreadRef PlatformThread::CurrentRef() { __builtin_trap() /* STUB: not implemented */; }

// static
PlatformThreadHandle PlatformThread::CurrentHandle() { __builtin_trap() /* STUB: not implemented */; }

// static
void PlatformThread::YieldCurrentThread() { __builtin_trap() /* STUB: not implemented */; }

// static
void PlatformThread::Sleep(TimeDelta duration) { __builtin_trap() /* STUB: not implemented */; }

// static
const char* PlatformThread::GetName() { __builtin_trap() /* STUB: not implemented */; }

// static
bool PlatformThread::Create(size_t stack_size, Delegate* delegate,
                            PlatformThreadHandle* thread_handle) { __builtin_trap() /* STUB: not implemented */; }

// static
bool PlatformThread::CreateWithPriority(size_t stack_size, Delegate* delegate,
                                        PlatformThreadHandle* thread_handle,
                                        ThreadPriority priority) { __builtin_trap() /* STUB: not implemented */; }

// static
bool PlatformThread::CreateNonJoinable(size_t stack_size, Delegate* delegate) { __builtin_trap() /* STUB: not implemented */; }

// static
void PlatformThread::Join(PlatformThreadHandle thread_handle) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
