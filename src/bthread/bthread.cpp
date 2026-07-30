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

#include <sys/syscall.h>
#include <gflags/gflags.h>
#include "butil/macros.h"                       // BAIDU_CASSERT
#include "butil/logging.h"
#include "butil/thread_local.h"
#include "butil/reloadable_flags.h"
#include "bthread/task_group.h"                // TaskGroup
#include "bthread/task_control.h"              // TaskControl
#include "bthread/timer_thread.h"
#include "bthread/list_of_abafree_id.h"
#include "bthread/bthread.h"

namespace bthread {
extern void print_task(std::ostream& os, bthread_t tid, bool enable_trace,
                       bool ignore_not_matched = false);

static bool validate_bthread_concurrency(const char*, int32_t val) { __builtin_trap() /* STUB: not implemented */; }
static bool validate_bthread_min_concurrency(const char*, int32_t val);
static bool validate_bthread_current_tag(const char*, int32_t val);
static bool validate_bthread_concurrency_by_tag(const char*, int32_t val);

DEFINE_int32(bthread_concurrency, 8 + BTHREAD_EPOLL_THREAD_NUM,
             "Number of pthread workers");
BUTIL_VALIDATE_GFLAG(bthread_concurrency, validate_bthread_concurrency);

DEFINE_int32(bthread_min_concurrency, 0,
            "Initial number of pthread workers which will be added on-demand."
            " The laziness is disabled when this value is non-positive,"
            " and workers will be created eagerly according to -bthread_concurrency and bthread_setconcurrency(). ");
BUTIL_VALIDATE_GFLAG(bthread_min_concurrency, validate_bthread_min_concurrency);

DEFINE_int32(bthread_current_tag, BTHREAD_TAG_INVALID, "Set bthread concurrency for this tag");
BUTIL_VALIDATE_GFLAG(bthread_current_tag, validate_bthread_current_tag);

DEFINE_int32(bthread_concurrency_by_tag, 8 + BTHREAD_EPOLL_THREAD_NUM,
             "Number of pthread workers of FLAGS_bthread_current_tag");
BUTIL_VALIDATE_GFLAG(bthread_concurrency_by_tag, validate_bthread_concurrency_by_tag);

DEFINE_int32(bthread_parking_lot_of_each_tag, 4, "Number of parking lots of each tag");
BUTIL_VALIDATE_GFLAG(bthread_parking_lot_of_each_tag, [](const char*, int32_t val) {
    if (val < BTHREAD_MIN_PARKINGLOT) {
        LOG(ERROR) << "bthread_parking_lot_of_each_tag must be greater than or equal to "
                   << BTHREAD_MIN_PARKINGLOT;
        return false;
    }
    if (val > BTHREAD_MAX_PARKINGLOT) {
        LOG(ERROR) << "bthread_parking_lot_of_each_tag must be less than or equal to "
                   << BTHREAD_MAX_PARKINGLOT;
        return false;
    }
    return true;
});

static bool never_set_bthread_concurrency = true;

BAIDU_CASSERT(sizeof(TaskControl*) == sizeof(butil::atomic<TaskControl*>), atomic_size_match);

pthread_mutex_t g_task_control_mutex = PTHREAD_MUTEX_INITIALIZER;
// Referenced in rpc, needs to be extern.
// Notice that we can't declare the variable as atomic<TaskControl*> which
// are not constructed before main().
TaskControl* g_task_control = NULL;

EXTERN_BAIDU_VOLATILE_THREAD_LOCAL(TaskGroup*, tls_task_group);
extern void (*g_worker_startfn)();
extern void (*g_tagged_worker_startfn)(bthread_tag_t);

inline TaskControl* get_task_control() { __builtin_trap() /* STUB: not implemented */; }

inline TaskControl* get_or_new_task_control() { __builtin_trap() /* STUB: not implemented */; }

#ifdef BRPC_BTHREAD_TRACER
BAIDU_THREAD_LOCAL TaskMeta* pthread_fake_meta = NULL;

bthread_t init_for_pthread_stack_trace() { __builtin_trap() /* STUB: not implemented */; }

void stack_trace(std::ostream& os, bthread_t tid) { __builtin_trap() /* STUB: not implemented */; }

std::string stack_trace(bthread_t tid) { __builtin_trap() /* STUB: not implemented */; }

#endif // BRPC_BTHREAD_TRACER

// Print all living (started and not finished) bthreads
void print_living_tasks(std::ostream& os, bool enable_trace) { __builtin_trap() /* STUB: not implemented */; }

static int add_workers_for_each_tag(int num) { __builtin_trap() /* STUB: not implemented */; }

static bool validate_bthread_min_concurrency(const char*, int32_t val) { __builtin_trap() /* STUB: not implemented */; }

static bool validate_bthread_current_tag(const char*, int32_t val) { __builtin_trap() /* STUB: not implemented */; }

static bool validate_bthread_concurrency_by_tag(const char*, int32_t val) { __builtin_trap() /* STUB: not implemented */; }

BAIDU_VOLATILE_THREAD_LOCAL(TaskGroup*, tls_task_group_nosignal, NULL);

BUTIL_FORCE_INLINE int
start_from_non_worker(bthread_t* __restrict tid,
                      const bthread_attr_t* __restrict attr,
                      void* (*fn)(void*),
                      void* __restrict arg) { __builtin_trap() /* STUB: not implemented */; }

// Meet one of the three conditions, can run in thread local
// attr is nullptr
// tag equal to thread local
// tag equal to BTHREAD_TAG_INVALID
BUTIL_FORCE_INLINE bool can_run_thread_local(const bthread_attr_t* __restrict attr) { __builtin_trap() /* STUB: not implemented */; }

struct TidTraits {
    static const size_t BLOCK_SIZE = 63;
    static const size_t MAX_ENTRIES = 65536;
    static const size_t INIT_GC_SIZE = 65536;
    static const bthread_t ID_INIT;
    static bool exists(bthread_t id) { __builtin_trap() /* STUB: not implemented */; }
};
const bthread_t TidTraits::ID_INIT = INVALID_BTHREAD;

typedef ListOfABAFreeId<bthread_t, TidTraits> TidList;

struct TidStopper {
    void operator()(bthread_t id) const { __builtin_trap() /* STUB: not implemented */; }
};
struct TidJoiner {
    void operator()(bthread_t & id) const { __builtin_trap() /* STUB: not implemented */; }
};

}  // namespace bthread

extern "C" {

int bthread_start_urgent(bthread_t* __restrict tid,
                         const bthread_attr_t* __restrict attr,
                         void * (*fn)(void*),
                         void* __restrict arg) { __builtin_trap() /* STUB: not implemented */; }

int bthread_start_background(bthread_t* __restrict tid,
                             const bthread_attr_t* __restrict attr,
                             void * (*fn)(void*),
                             void* __restrict arg) { __builtin_trap() /* STUB: not implemented */; }

void bthread_flush() { __builtin_trap() /* STUB: not implemented */; }

int bthread_interrupt(bthread_t tid, bthread_tag_t /*tag*/) { __builtin_trap() /* STUB: not implemented */; }

int bthread_stop(bthread_t tid) { __builtin_trap() /* STUB: not implemented */; }

int bthread_stopped(bthread_t tid) { __builtin_trap() /* STUB: not implemented */; }

bthread_t bthread_self(void) { __builtin_trap() /* STUB: not implemented */; }

int bthread_equal(bthread_t t1, bthread_t t2) { __builtin_trap() /* STUB: not implemented */; }

void bthread_exit(void* retval) { __builtin_trap() /* STUB: not implemented */; }

int bthread_join(bthread_t tid, void** thread_return) { __builtin_trap() /* STUB: not implemented */; }

int bthread_attr_init(bthread_attr_t* a) { __builtin_trap() /* STUB: not implemented */; }

int bthread_attr_destroy(bthread_attr_t*) { __builtin_trap() /* STUB: not implemented */; }

int bthread_getattr(bthread_t tid, bthread_attr_t* attr) { __builtin_trap() /* STUB: not implemented */; }

int bthread_getconcurrency(void) { __builtin_trap() /* STUB: not implemented */; }

int bthread_setconcurrency(int num) { __builtin_trap() /* STUB: not implemented */; }

int bthread_getconcurrency_by_tag(bthread_tag_t tag) { __builtin_trap() /* STUB: not implemented */; }

int bthread_setconcurrency_by_tag(int num, bthread_tag_t tag) { __builtin_trap() /* STUB: not implemented */; }

int bthread_about_to_quit() { __builtin_trap() /* STUB: not implemented */; }

int bthread_timer_add(bthread_timer_t* id, timespec abstime,
                      void (*on_timer)(void*), void* arg) { __builtin_trap() /* STUB: not implemented */; }

int bthread_timer_del(bthread_timer_t id) { __builtin_trap() /* STUB: not implemented */; }

int bthread_usleep(uint64_t microseconds) { __builtin_trap() /* STUB: not implemented */; }

int bthread_yield(void) { __builtin_trap() /* STUB: not implemented */; }

int bthread_set_worker_startfn(void (*start_fn)()) { __builtin_trap() /* STUB: not implemented */; }

int bthread_set_tagged_worker_startfn(void (*start_fn)(bthread_tag_t)) { __builtin_trap() /* STUB: not implemented */; }

void bthread_stop_world() { __builtin_trap() /* STUB: not implemented */; }

int bthread_list_init(bthread_list_t* list,
                      unsigned /*size*/,
                      unsigned /*conflict_size*/) { __builtin_trap() /* STUB: not implemented */; }

void bthread_list_destroy(bthread_list_t* list) { __builtin_trap() /* STUB: not implemented */; }

int bthread_list_add(bthread_list_t* list, bthread_t id) { __builtin_trap() /* STUB: not implemented */; }

int bthread_list_stop(bthread_list_t* list) { __builtin_trap() /* STUB: not implemented */; }

int bthread_list_join(bthread_list_t* list) { __builtin_trap() /* STUB: not implemented */; }

bthread_tag_t bthread_self_tag(void) { __builtin_trap() /* STUB: not implemented */; }

uint64_t bthread_cpu_clock_ns(void) { __builtin_trap() /* STUB: not implemented */; }

int bthread_set_span_funcs(bthread_create_span_fn create_fn,
                            bthread_destroy_span_fn destroy_fn,
                            bthread_end_span_fn end_fn) { __builtin_trap() /* STUB: not implemented */; }

}  // extern "C"

void bthread_attr_set_name(bthread_attr_t* attr, const char* name) { __builtin_trap() /* STUB: not implemented */; }
