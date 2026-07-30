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

// bthread - An M:N threading library to make applications more concurrent.

// Date: Tue Jul 10 17:40:58 CST 2012

#include <sys/types.h>
#include <stddef.h>                         // size_t
#include <gflags/gflags.h>
#include "butil/compat.h"                   // OS_MACOSX
#include "butil/macros.h"                   // ARRAY_SIZE
#include "butil/scoped_lock.h"              // BAIDU_SCOPED_LOCK
#include "butil/fast_rand.h"
#include "butil/unique_ptr.h"
#include "butil/third_party/murmurhash3/murmurhash3.h" // fmix64
#include "butil/reloadable_flags.h"
#include "bthread/errno.h"                  // ESTOP
#include "bthread/butex.h"                  // butex_*
#include "bthread/sys_futex.h"              // futex_wake_private
#include "bthread/processor.h"              // cpu_relax
#include "bthread/task_control.h"
#include "bthread/task_group.h"
#include "bthread/timer_thread.h"
#include "bthread/bthread.h"

#ifdef __x86_64__
#include <x86intrin.h>
#endif // __x86_64__

#ifdef __ARM_NEON
#include <arm_neon.h>
#endif // __ARM_NEON

namespace bthread {

// Global span function pointers for bthread lifecycle tracing.
// These are set by brpc layer via bthread_set_span_funcs().
void* (*g_create_bthread_span)() = NULL;
void (*g_rpcz_parent_span_dtor)(void*) = NULL;
void (*g_end_bthread_span)() = NULL;

static const bthread_attr_t BTHREAD_ATTR_TASKGROUP = {
    BTHREAD_STACKTYPE_UNKNOWN, 0, NULL, BTHREAD_TAG_INVALID, {0} };

DEFINE_bool(show_bthread_creation_in_vars, false, "When this flags is on, The time "
            "from bthread creation to first run will be recorded and shown in /vars");
BUTIL_VALIDATE_GFLAG(show_bthread_creation_in_vars, butil::PassValidate);

DEFINE_bool(show_per_worker_usage_in_vars, false,
            "Show per-worker usage in /vars/bthread_per_worker_usage_<tid>");
BUTIL_VALIDATE_GFLAG(show_per_worker_usage_in_vars, butil::PassValidate);

DEFINE_bool(bthread_enable_cpu_clock_stat, false,
            "Enable CPU clock statistics for bthread");
BUTIL_VALIDATE_GFLAG(bthread_enable_cpu_clock_stat, butil::PassValidate);

BAIDU_VOLATILE_THREAD_LOCAL(TaskGroup*, tls_task_group, NULL);
// Sync with TaskMeta::local_storage when a bthread is created or destroyed.
// During running, the two fields may be inconsistent, use tls_bls as the
// groundtruth.
BAIDU_VOLATILE_THREAD_LOCAL(LocalStorage, tls_bls, BTHREAD_LOCAL_STORAGE_INITIALIZER);

// defined in bthread/key.cpp
extern void return_keytable(bthread_keytable_pool_t*, KeyTable*);

// [Hacky] This is a special TLS set by bthread-rpc privately... to save
// overhead of creation keytable, may be removed later.
BAIDU_VOLATILE_THREAD_LOCAL(void*, tls_unique_user_ptr, NULL);

const TaskStatistics EMPTY_STAT = { 0, 0, 0 };

AtomicInteger128::Value AtomicInteger128::load() const { __builtin_trap() /* STUB: not implemented */; }

void AtomicInteger128::store(Value value) { __builtin_trap() /* STUB: not implemented */; }


int TaskGroup::get_attr(bthread_t tid, bthread_attr_t* out) { __builtin_trap() /* STUB: not implemented */; }

void TaskGroup::set_stopped(bthread_t tid) { __builtin_trap() /* STUB: not implemented */; }

bool TaskGroup::is_stopped(bthread_t tid) { __builtin_trap() /* STUB: not implemented */; }

bool TaskGroup::wait_task(bthread_t* tid) { __builtin_trap() /* STUB: not implemented */; }

static double get_cumulated_cputime_from_this(void* arg) { __builtin_trap() /* STUB: not implemented */; }

int64_t TaskGroup::cumulated_cputime_ns() const { __builtin_trap() /* STUB: not implemented */; }

void TaskGroup::run_main_task() { __builtin_trap() /* STUB: not implemented */; }

TaskGroup::TaskGroup(TaskControl* c)
    :  _control(c) { __builtin_trap() /* STUB: not implemented */; }

TaskGroup::~TaskGroup() { __builtin_trap() /* STUB: not implemented */; }

#ifdef BUTIL_USE_ASAN
// Returns the **highest** address of the calling pthread's stack and its
// total size, matching brpc's `StackStorage::bottom` convention (see comment
// in bthread/stack.h: "Assume stack grows upwards"). Note that on Linux
// `pthread_attr_getstack(3)` returns the lowest address of the region, so
// we have to translate it; on macOS `pthread_get_stackaddr_np(3)` already
// returns the stack base (highest address), so we use it as-is.
int PthreadAttrGetStack(void*& stack_addr, size_t& stack_size) { __builtin_trap() /* STUB: not implemented */; }
#endif // BUTIL_USE_ASAN

int TaskGroup::init(size_t runqueue_capacity) { __builtin_trap() /* STUB: not implemented */; }

#ifdef BUTIL_USE_ASAN
void TaskGroup::asan_task_runner(intptr_t) { __builtin_trap() /* STUB: not implemented */; }
#endif // BUTIL_USE_ASAN

void TaskGroup::task_runner(intptr_t skip_remained) { __builtin_trap() /* STUB: not implemented */; }

void TaskGroup::_release_last_context(void* arg) { __builtin_trap() /* STUB: not implemented */; }

int TaskGroup::start_foreground(TaskGroup** pg,
                                bthread_t* __restrict th,
                                const bthread_attr_t* __restrict attr,
                                void * (*fn)(void*),
                                void* __restrict arg) { __builtin_trap() /* STUB: not implemented */; }

template <bool REMOTE>
int TaskGroup::start_background(bthread_t* __restrict th,
                                const bthread_attr_t* __restrict attr,
                                void * (*fn)(void*),
                                void* __restrict arg) { __builtin_trap() /* STUB: not implemented */; }

// Explicit instantiations.
template int
TaskGroup::start_background<true>(bthread_t* __restrict th,
                                  const bthread_attr_t* __restrict attr,
                                  void * (*fn)(void*),
                                  void* __restrict arg);
template int
TaskGroup::start_background<false>(bthread_t* __restrict th,
                                   const bthread_attr_t* __restrict attr,
                                   void * (*fn)(void*),
                                   void* __restrict arg);

int TaskGroup::join(bthread_t tid, void** return_value) { __builtin_trap() /* STUB: not implemented */; }

bool TaskGroup::exists(bthread_t tid) { __builtin_trap() /* STUB: not implemented */; }

TaskStatistics TaskGroup::main_stat() const { __builtin_trap() /* STUB: not implemented */; }

void TaskGroup::ending_sched(TaskGroup** pg) { __builtin_trap() /* STUB: not implemented */; }

void TaskGroup::sched(TaskGroup** pg) { __builtin_trap() /* STUB: not implemented */; }

extern void CheckBthreadScheSafety();

void TaskGroup::sched_to(TaskGroup** pg, TaskMeta* next_meta) { __builtin_trap() /* STUB: not implemented */; }

void TaskGroup::destroy_self() { __builtin_trap() /* STUB: not implemented */; }


void TaskGroup::ready_to_run(TaskMeta* meta, bool nosignal) { __builtin_trap() /* STUB: not implemented */; }

void TaskGroup::flush_nosignal_tasks() { __builtin_trap() /* STUB: not implemented */; }

void TaskGroup::ready_to_run_remote(TaskMeta* meta, bool nosignal) { __builtin_trap() /* STUB: not implemented */; }

void TaskGroup::flush_nosignal_tasks_remote_locked(butil::Mutex& locked_mutex) { __builtin_trap() /* STUB: not implemented */; }

void TaskGroup::ready_to_run_general(TaskMeta* meta, bool nosignal) { __builtin_trap() /* STUB: not implemented */; }

void TaskGroup::flush_nosignal_tasks_general() { __builtin_trap() /* STUB: not implemented */; }

void TaskGroup::ready_to_run_in_worker(void* args_in) { __builtin_trap() /* STUB: not implemented */; }

void TaskGroup::ready_to_run_in_worker_ignoresignal(void* args_in) { __builtin_trap() /* STUB: not implemented */; }

void TaskGroup::priority_to_run(void* args_in) { __builtin_trap() /* STUB: not implemented */; }

struct SleepArgs {
    uint64_t timeout_us;
    bthread_t tid;
    TaskMeta* meta;
    TaskGroup* group;
};

static void ready_to_run_from_timer_thread(void* arg) { __builtin_trap() /* STUB: not implemented */; }

void TaskGroup::_add_sleep_event(void* void_args) { __builtin_trap() /* STUB: not implemented */; }

// To be consistent with sys_usleep, set errno and return -1 on error.
int TaskGroup::usleep(TaskGroup** pg, uint64_t timeout_us) { __builtin_trap() /* STUB: not implemented */; }

// Defined in butex.cpp
bool erase_from_butex_because_of_interruption(ButexWaiter* bw);

static int interrupt_and_consume_waiters(
    bthread_t tid, ButexWaiter** pw, uint64_t* sleep_id) { __builtin_trap() /* STUB: not implemented */; }

static int set_butex_waiter(bthread_t tid, ButexWaiter* w) { __builtin_trap() /* STUB: not implemented */; }

// The interruption is "persistent" compared to the ones caused by signals,
// namely if a bthread is interrupted when it's not blocked, the interruption
// is still remembered and will be checked at next blocking. This designing
// choice simplifies the implementation and reduces notification loss caused
// by race conditions.
// TODO: bthreads created by BTHREAD_ATTR_PTHREAD blocking on bthread_usleep()
// can't be interrupted.
int TaskGroup::interrupt(bthread_t tid, TaskControl* c) { __builtin_trap() /* STUB: not implemented */; }

void TaskGroup::yield(TaskGroup** pg) { __builtin_trap() /* STUB: not implemented */; }

void print_task(std::ostream& os, bthread_t tid, bool enable_trace,
                bool ignore_not_matched = false) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace bthread
