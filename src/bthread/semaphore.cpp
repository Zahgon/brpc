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

#include "butil/memory/scope_guard.h"
#include "bvar/collector.h"
#include "bthread/bthread.h"
#include "bthread/butex.h"

namespace bthread {

// Define in bthread/mutex.cpp
class ContentionProfiler;
extern ContentionProfiler* g_cp;
extern bvar::CollectorSpeedLimit g_cp_sl;
extern bool is_contention_site_valid(const bthread_contention_site_t& cs);
extern void make_contention_site_invalid(bthread_contention_site_t* cs);
extern void submit_contention(const bthread_contention_site_t& csite, int64_t now_ns);

static inline int bthread_sem_trywait(bthread_sem_t* sema) { __builtin_trap() /* STUB: not implemented */; }

static int bthread_sem_wait_impl(bthread_sem_t* sem, const struct timespec* abstime) { __builtin_trap() /* STUB: not implemented */; }

static inline int bthread_sem_post(bthread_sem_t* sem, size_t num) { __builtin_trap() /* STUB: not implemented */; }

} // namespace bthread

__BEGIN_DECLS

int bthread_sem_init(bthread_sem_t* sem, unsigned value) { __builtin_trap() /* STUB: not implemented */; }

int bthread_sem_disable_csite(bthread_sem_t* sema) { __builtin_trap() /* STUB: not implemented */; }

int bthread_sem_destroy(bthread_sem_t* semaphore) { __builtin_trap() /* STUB: not implemented */; }

int bthread_sem_trywait(bthread_sem_t* sem) { __builtin_trap() /* STUB: not implemented */; }

int bthread_sem_wait(bthread_sem_t* sem) { __builtin_trap() /* STUB: not implemented */; }

int bthread_sem_timedwait(bthread_sem_t* sem, const struct timespec* abstime) { __builtin_trap() /* STUB: not implemented */; }

int bthread_sem_post(bthread_sem_t* sem) { __builtin_trap() /* STUB: not implemented */; }

int bthread_sem_post_n(bthread_sem_t* sem, size_t n) { __builtin_trap() /* STUB: not implemented */; }

__END_DECLS