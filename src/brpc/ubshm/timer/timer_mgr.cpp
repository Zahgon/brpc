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

#define _GNU_SOURCE
#include <pthread.h>
#include <sched.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <atomic>
#include <sys/resource.h>
#include "brpc/ubshm/timer/timer_mgr.h"

namespace brpc {
namespace ubring {

int32_t g_epoll_fd = -1;
std::atomic<uint32_t> g_total_timer_num(0);
TimerFdCtx *g_timer_fd_ctx_map = NULL;
uint32_t g_max_system_fd = 0;
static pthread_t g_epoll_execute_thread = 0;
static int32_t g_timer_module_initialized = 0;

#if defined(OS_MACOSX)
static int timerfd_create_macosx(int clockid, int flags);
static int timerfd_settime_macosx(int fd, int flags,
                                   const itimerspec *new_value,
                                   itimerspec *old_value);
#endif

static RETURN_CODE DeleteTimerInner(uint32_t fd) { __builtin_trap() /* STUB: not implemented */; }

static RETURN_CODE StartTimeEpoll(void) { __builtin_trap() /* STUB: not implemented */; }

static RETURN_CODE TimerSpinLocksInit(void) { __builtin_trap() /* STUB: not implemented */; }

static RETURN_CODE ExecuteCallback(int32_t timer_fd) { __builtin_trap() /* STUB: not implemented */; }

static RETURN_CODE TimerCtxMapCompletion(void) { __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE TimerInit(void) { __builtin_trap() /* STUB: not implemented */; }

void *UnifiedCallback(void *args) { __builtin_trap() /* STUB: not implemented */; }

void *TimerEpoll(void *args) { __builtin_trap() /* STUB: not implemented */; }

void DeleteTimerSafe(uint32_t fd) { __builtin_trap() /* STUB: not implemented */; }

void DeleteTimer(uint32_t fd) { __builtin_trap() /* STUB: not implemented */; }

int32_t TimerStart(const itimerspec *time, void *(*cb)(void *), void *args) { __builtin_trap() /* STUB: not implemented */; }  // namespace ubring
}  // namespace brpc