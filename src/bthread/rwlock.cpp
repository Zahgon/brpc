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

#include <memory>
#include "bvar/collector.h"
#include "butil/memory/scope_guard.h"
#include "bthread/rwlock.h"
#include "bthread/mutex.h"
#include "bthread/butex.h"

namespace bthread {

// Defined in bthread/mutex.cpp; reused here so that bthread_rwlock_t
// participates in the global ContentionProfiler just like bthread_mutex_t
// and bthread_sem_t.
class ContentionProfiler;
extern ContentionProfiler* g_cp;
extern bvar::CollectorSpeedLimit g_cp_sl;
extern void submit_contention(const bthread_contention_site_t& csite, int64_t now_ns);

// Lazily arm sampling on first contention. Caller must declare
// `size_t sampling_range' and `int64_t start_ns' in scope:
//   start_ns ==  0 -> not yet decided
//   start_ns == -1 -> decided NOT to sample (profiler off / not selected)
//   start_ns  >  0 -> sampling armed; value is the wall-clock start time
#define BTHREAD_RWLOCK_MAYBE_START_SAMPLING                                       \
    do {                                                                          \
        if (start_ns == 0) {                                                      \
            if (BAIDU_UNLIKELY(g_cp != NULL)) {                                   \
                sampling_range = bvar::is_collectable(&g_cp_sl);                  \
                start_ns = bvar::is_sampling_range_valid(sampling_range) ?        \
                    butil::cpuwide_time_ns() : -1;                                \
            } else {                                                              \
                start_ns = -1;                                                    \
            }                                                                     \
        }                                                                         \
    } while (0)

// Submit one contention sample if sampling was armed for this attempt.
// `start_ns > 0' is the convention used everywhere in this file to indicate
// that BTHREAD_RWLOCK_MAYBE_START_SAMPLING actually decided to sample.
// No-op otherwise. Force-inlined so the uncontended fast path stays cheap.
static BUTIL_FORCE_INLINE void submit_contention_if_sampled(
        int64_t start_ns, size_t sampling_range) { __builtin_trap() /* STUB: not implemented */; }

// bthread RWLock
// writer-priority implementation overview
// Three synchronization fields are used:
//
//   * `lock_word' (32-bit butex):
//       bit 31  : 1 if the write lock is held, 0 otherwise.
//       bit 0~30: number of readers currently holding the read lock.
//       Mutually exclusive: when bit 31 is set, the lower 31 bits are 0.
//
//   * `writer_wait_count' (32-bit butex):
//       Number of writers that have entered wrlock() but not yet finished
//       (i.e. currently waiting for the mutex / waiting for lock_word==0 /
//       holding the write lock). Each writer accounts for itself: it is
//       incremented at the very beginning of wrlock() and decremented at
//       the very end of unwrlock()/cleanup().
//       Readers consult this field to implement writer-priority: if any
//       writer is "in flight", new readers yield by waiting on it.
//
//   * `writer_queue_mutex' (bthread_mutex_t):
//       Serializes writers so that at most one writer races for `lock_word'
//       at any time. Other writers queue up on this mutex.
//
// Wakeup channels:
//   * Readers waiting on writers   -> wait on  writer_wait_count, woken by unwrlock/cleanup
//   * Writers waiting on readers   -> wait on  lock_word, woken by unrdlock
//   * Writers waiting on writers   -> wait on  writer_queue_mutex

static int rwlock_rdlock(bthread_rwlock_t* rwlock, bool try_lock,
                         const struct timespec* abstime) { __builtin_trap() /* STUB: not implemented */; }

static int rwlock_unrdlock(bthread_rwlock_t* rwlock) { __builtin_trap() /* STUB: not implemented */; }

// Roll back the side effects of a failed wrlock attempt:
//   - Release writer_queue_mutex if we managed to acquire it.
//   - Decrement our share of writer_wait_count.
//   - If we were the last in-flight writer, wake all readers that have
//     been parked by writer-priority (w == 1 means writer_wait_count is now 0).
// Called on EBUSY (try_lock failed), ETIMEDOUT, EINTR-leading-to-fail.
static BUTIL_FORCE_INLINE void rwlock_wrlock_cleanup(bthread_rwlock_t* rwlock, bool write_queue_locked) { __builtin_trap() /* STUB: not implemented */; }

static int rwlock_wrlock(bthread_rwlock_t* rwlock, bool try_lock,
                         const struct timespec* abstime) { __builtin_trap() /* STUB: not implemented */; }

static int rwlock_unwrlock(bthread_rwlock_t* rwlock) { __builtin_trap() /* STUB: not implemented */; }

// Generic unlock entry that dispatches to unwrlock/unrdlock by inspecting
// `lock_word'. This is safe ONLY because the caller must already hold one of
// the two locks: while holding a read lock the high bit of `lock_word' cannot
// flip on, and while holding the write lock the low bits cannot be set.
// Therefore a relaxed load is sufficient to make the dispatch decision.
static int rwlock_unlock(bthread_rwlock_t* rwlock) { __builtin_trap() /* STUB: not implemented */; }

// Deleter that turns butex_create_checked()'s raw pointer into something
// std::unique_ptr can clean up automatically. Using RAII here lets the
// init-error paths just `return rc' without manually unwinding partial
// allocations; ownership is `release()'d only on the all-success path.
struct ButexDeleter {
    void operator()(void* butex) const { __builtin_trap() /* STUB: not implemented */; }
};

static int rwlock_init(bthread_rwlock_t* rwlock) { __builtin_trap() /* STUB: not implemented */; }

static int rwlock_destroy(bthread_rwlock_t* rwlock) { __builtin_trap() /* STUB: not implemented */; }

} // namespace bthread

__BEGIN_DECLS

int bthread_rwlock_init(bthread_rwlock_t* __restrict rwlock,
                        const bthread_rwlockattr_t* __restrict) { __builtin_trap() /* STUB: not implemented */; }

int bthread_rwlock_destroy(bthread_rwlock_t* rwlock) { __builtin_trap() /* STUB: not implemented */; }

int bthread_rwlock_rdlock(bthread_rwlock_t* rwlock) { __builtin_trap() /* STUB: not implemented */; }

int bthread_rwlock_tryrdlock(bthread_rwlock_t* rwlock) { __builtin_trap() /* STUB: not implemented */; }

int bthread_rwlock_timedrdlock(bthread_rwlock_t* __restrict rwlock,
                               const struct timespec* __restrict abstime) { __builtin_trap() /* STUB: not implemented */; }

int bthread_rwlock_wrlock(bthread_rwlock_t* rwlock) { __builtin_trap() /* STUB: not implemented */; }

int bthread_rwlock_trywrlock(bthread_rwlock_t* rwlock) { __builtin_trap() /* STUB: not implemented */; }

int bthread_rwlock_timedwrlock(bthread_rwlock_t* __restrict rwlock,
                               const struct timespec* __restrict abstime) { __builtin_trap() /* STUB: not implemented */; }

int bthread_rwlock_unlock(bthread_rwlock_t* rwlock) { __builtin_trap() /* STUB: not implemented */; }

__END_DECLS
