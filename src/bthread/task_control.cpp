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

#include <pthread.h>
#include <set>
#include <regex>
#include <sys/syscall.h>                   // SYS_gettid
#include "butil/scoped_lock.h"             // BAIDU_SCOPED_LOCK
#include "butil/errno.h"                   // berror
#include "butil/logging.h"
#include "butil/threading/platform_thread.h"
#include "butil/third_party/murmurhash3/murmurhash3.h"
#include "bthread/sys_futex.h"            // futex_wake_private
#include "bthread/interrupt_pthread.h"
#include "bthread/processor.h"            // cpu_relax
#include "bthread/task_group.h"           // TaskGroup
#include "bthread/task_control.h"
#include "bthread/timer_thread.h"         // global_timer_thread
#include <gflags/gflags.h>
#include "bthread/log.h"
#if defined(OS_MACOSX)
#include <mach/mach.h>
#endif

DEFINE_int32(task_group_delete_delay, 1,
             "delay deletion of TaskGroup for so many seconds");
DEFINE_int32(task_group_runqueue_capacity, 4096,
             "capacity of runqueue in each TaskGroup");
DEFINE_int32(task_group_ntags, 1, "TaskGroup will be grouped by number ntags");
DEFINE_bool(task_group_set_worker_name, true,
            "Whether to set the name of the worker thread");
DEFINE_string(cpu_set, "",
              "Set of CPUs to which worker threads are bound. "
              "Two formats are supported:\n"
              "  Legacy (bind all tags to one set): \"0-3,5,7\"\n"
              "  Per-tag: \"0:0-3,5,7;1:6-9,4\" "
              "where the number before ':' is the bthread_tag and the part "
              "after ':' is a CPU list in the same format as the legacy value. "
              "Tags not mentioned get no CPU binding. Default: disable.");

DEFINE_int32(event_dispatcher_num, 1, "Number of event dispatcher");

namespace bthread {

DEFINE_bool(parking_lot_no_signal_when_no_waiter, false,
            "ParkingLot doesn't signal when there is no waiter. "
            "In busy worker scenarios, signal overhead can be reduced.");
DEFINE_bool(enable_bthread_priority_queue, false, "Whether to enable priority queue");

DECLARE_int32(bthread_concurrency);
DECLARE_int32(bthread_min_concurrency);
DECLARE_int32(bthread_parking_lot_of_each_tag);

extern pthread_mutex_t g_task_control_mutex;
EXTERN_BAIDU_VOLATILE_THREAD_LOCAL(TaskGroup*, tls_task_group);
void (*g_worker_startfn)() = NULL;
void (*g_tagged_worker_startfn)(bthread_tag_t) = NULL;

// May be called in other modules to run startfn in non-worker pthreads.
void run_worker_startfn() { __builtin_trap() /* STUB: not implemented */; }

void run_tagged_worker_startfn(bthread_tag_t tag) { __builtin_trap() /* STUB: not implemented */; }

struct WorkerThreadArgs {
    WorkerThreadArgs(TaskControl* _c, bthread_tag_t _t) : c(_c), tag(_t) { __builtin_trap() /* STUB: not implemented */; }
    TaskControl* c;
    bthread_tag_t tag;
};

void* TaskControl::worker_thread(void* arg) { __builtin_trap() /* STUB: not implemented */; }

TaskGroup* TaskControl::create_group(bthread_tag_t tag) { __builtin_trap() /* STUB: not implemented */; }

static void print_rq_sizes_in_the_tc(std::ostream &os, void *arg) { __builtin_trap() /* STUB: not implemented */; }

static double get_cumulated_worker_time_from_this(void *arg) { __builtin_trap() /* STUB: not implemented */; }

struct CumulatedWithTagArgs {
    CumulatedWithTagArgs(TaskControl* _c, bthread_tag_t _t) : c(_c), t(_t) { __builtin_trap() /* STUB: not implemented */; }
    TaskControl* c;
    bthread_tag_t t;
};

static double get_cumulated_worker_time_from_this_with_tag(void* arg) { __builtin_trap() /* STUB: not implemented */; }

static int64_t get_cumulated_switch_count_from_this(void *arg) { __builtin_trap() /* STUB: not implemented */; }

static int64_t get_cumulated_signal_count_from_this(void *arg) { __builtin_trap() /* STUB: not implemented */; }

TaskControl::TaskControl()
    // NOTE: all fileds must be initialized before the vars.
    : _tagged_ngroup(FLAGS_task_group_ntags)
    , _tagged_groups(FLAGS_task_group_ntags)
    , _init(false)
    , _stop(false)
    , _concurrency(0)
    , _nworkers("bthread_worker_count")
    , _pending_time(NULL)
      // Delay exposure of following two vars because they rely on TC which
      // is not initialized yet.
    , _cumulated_worker_time(get_cumulated_worker_time_from_this, this)
    , _worker_usage_second(&_cumulated_worker_time, 1)
    , _cumulated_switch_count(get_cumulated_switch_count_from_this, this)
    , _switch_per_second(&_cumulated_switch_count)
    , _cumulated_signal_count(get_cumulated_signal_count_from_this, this)
    , _signal_per_second(&_cumulated_signal_count)
    , _status(print_rq_sizes_in_the_tc, this)
    , _nbthreads("bthread_count")
    , _enable_priority_queue(FLAGS_enable_bthread_priority_queue)
    , _ed_priority_queue_num_of_each_tag(FLAGS_event_dispatcher_num)
    , _ed_priority_queues(
        FLAGS_task_group_ntags * FLAGS_event_dispatcher_num)
    , _pl_num_of_each_tag(FLAGS_bthread_parking_lot_of_each_tag)
    , _tagged_pl(FLAGS_task_group_ntags)
    , _tag_cpus(FLAGS_task_group_ntags)
    , _tag_next_worker_id(FLAGS_task_group_ntags)
{ __builtin_trap() /* STUB: not implemented */; }

int TaskControl::init_ed_priority_queues() { __builtin_trap() /* STUB: not implemented */; }

int TaskControl::init(int concurrency) { __builtin_trap() /* STUB: not implemented */; }

int TaskControl::add_workers(int num, bthread_tag_t tag) { __builtin_trap() /* STUB: not implemented */; }

TaskGroup* TaskControl::choose_one_group(bthread_tag_t tag) { __builtin_trap() /* STUB: not implemented */; }

// Parse a single cpu-range-list such as "0-3,5,7" into a sorted, deduplicated
// vector of CPU IDs.  Returns 0 on success, -1 on error.
static int parse_one_cpuset(const std::string& value, std::vector<unsigned>& cpus) { __builtin_trap() /* STUB: not implemented */; }

int TaskControl::parse_cpuset(const std::string& value) { __builtin_trap() /* STUB: not implemented */; }

void TaskControl::bind_thread_to_cpu(pthread_t pthread, unsigned cpu_id) { __builtin_trap() /* STUB: not implemented */; }

#ifdef BRPC_BTHREAD_TRACER
void TaskControl::stack_trace(std::ostream& os, bthread_t tid) { __builtin_trap() /* STUB: not implemented */; }

std::string TaskControl::stack_trace(bthread_t tid) { __builtin_trap() /* STUB: not implemented */; }
#endif // BRPC_BTHREAD_TRACER

extern int stop_and_join_epoll_threads();

void TaskControl::stop_and_join() { __builtin_trap() /* STUB: not implemented */; }

TaskControl::~TaskControl() { __builtin_trap() /* STUB: not implemented */; }

int TaskControl::_add_group(TaskGroup* g, bthread_tag_t tag) { __builtin_trap() /* STUB: not implemented */; }

void TaskControl::delete_task_group(void* arg) { __builtin_trap() /* STUB: not implemented */; }

int TaskControl::_destroy_group(TaskGroup* g) { __builtin_trap() /* STUB: not implemented */; }

bool TaskControl::steal_task(bthread_t* tid, size_t* seed, size_t offset) { __builtin_trap() /* STUB: not implemented */; }

void TaskControl::signal_task(int num_task, bthread_tag_t tag) { __builtin_trap() /* STUB: not implemented */; }

void TaskControl::print_rq_sizes(std::ostream& os) { __builtin_trap() /* STUB: not implemented */; }

double TaskControl::get_cumulated_worker_time() {
    int64_t cputime_ns = 0;
    BAIDU_SCOPED_LOCK(_modify_group_mutex);
    for_each_task_group([&](TaskGroup* g) {
        cputime_ns += g->cumulated_cputime_ns();
    });
    return cputime_ns / 1000000000.0;
}

double TaskControl::get_cumulated_worker_time(bthread_tag_t tag) {
    int64_t cputime_ns = 0;
    BAIDU_SCOPED_LOCK(_modify_group_mutex);
    const size_t ngroup = tag_ngroup(tag).load(butil::memory_order_relaxed);
    auto& groups = tag_group(tag);
    for (size_t i = 0; i < ngroup; ++i) {
        cputime_ns += groups[i]->cumulated_cputime_ns();
    }
    return cputime_ns / 1000000000.0;
}

int64_t TaskControl::get_cumulated_switch_count() {
    int64_t c = 0;
    BAIDU_SCOPED_LOCK(_modify_group_mutex);
    for_each_task_group([&](TaskGroup* g) {
        if (g) {
            c += g->_nswitch;
        }
    });
    return c;
}

int64_t TaskControl::get_cumulated_signal_count() {
    int64_t c = 0;
    BAIDU_SCOPED_LOCK(_modify_group_mutex);
    for_each_task_group([&](TaskGroup* g) {
        if (g) {
            c += g->_nsignaled + g->_remote_nsignaled;
        }
    });
    return c;
}

bvar::LatencyRecorder* TaskControl::create_exposed_pending_time() {
    bool is_creator = false;
    _pending_time_mutex.lock();
    bvar::LatencyRecorder* pt = _pending_time.load(butil::memory_order_consume);
    if (!pt) {
        pt = new bvar::LatencyRecorder;
        _pending_time.store(pt, butil::memory_order_release);
        is_creator = true;
    }
    _pending_time_mutex.unlock();
    if (is_creator) {
        pt->expose("bthread_creation");
    }
    return pt;
}

std::vector<bthread_t> TaskControl::get_living_bthreads() {
    std::vector<bthread_t> living_bthread_ids;
    living_bthread_ids.reserve(1024);
    butil::for_each_resource<TaskMeta>([&living_bthread_ids](TaskMeta* m) {
        // filter out those bthreads created by bthread_start* functions,
        // i.e. not those created internally to run main task as they are
        // opaque to user.
        if (m && m->fn) {
            // determine whether the bthread is living by checking version
            const uint32_t given_ver = get_version(m->tid);
            BAIDU_SCOPED_LOCK(m->version_lock);
            if (given_ver == *m->version_butex) {
                living_bthread_ids.push_back(m->tid);
            }
        }
    });
    return living_bthread_ids;
}


}  // namespace bthread
