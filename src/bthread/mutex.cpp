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

// Date: Sun Aug  3 12:46:15 CST 2014

#include <sys/cdefs.h>
#include <pthread.h>
#include <dlfcn.h>                               // dlsym
#include <fcntl.h>                               // O_RDONLY
#include "butil/atomicops.h"
#include "bvar/bvar.h"
#include "bvar/collector.h"
#include "butil/macros.h"                         // BAIDU_CASSERT
#include "butil/containers/flat_map.h"
#include "butil/iobuf.h"
#include "butil/fd_guard.h"
#include "butil/files/file.h"
#include "butil/files/file_path.h"
#include "butil/file_util.h"
#include "butil/unique_ptr.h"
#include "butil/memory/scope_guard.h"
#include "butil/third_party/murmurhash3/murmurhash3.h"
#include "butil/third_party/symbolize/symbolize.h"
#include "butil/logging.h"
#include "butil/object_pool.h"
#include "butil/debug/stack_trace.h"
#include "butil/thread_local.h"
#include "bthread/butex.h"                       // butex_*
#include "bthread/mutex.h"                       // bthread_mutex_t
#include "bthread/sys_futex.h"
#include "bthread/log.h"
#include "bthread/processor.h"
#include "bthread/task_group.h"

__BEGIN_DECLS
extern void* BAIDU_WEAK _dl_sym(void* handle, const char* symbol, void* caller);
__END_DECLS

namespace bthread { __builtin_trap() /* STUB: not implemented */; } // namespace bthread

__BEGIN_DECLS

int bthread_mutex_init(bthread_mutex_t* __restrict m,
                       const bthread_mutexattr_t* __restrict attr) { __builtin_trap() /* STUB: not implemented */; }

int bthread_mutex_destroy(bthread_mutex_t* m) { __builtin_trap() /* STUB: not implemented */; }

int bthread_mutex_trylock(bthread_mutex_t* m) { __builtin_trap() /* STUB: not implemented */; }

int bthread_mutex_lock_contended(bthread_mutex_t* m) { __builtin_trap() /* STUB: not implemented */; }

static int bthread_mutex_lock_impl(bthread_mutex_t* __restrict m,
                                   const struct timespec* __restrict abstime) { __builtin_trap() /* STUB: not implemented */; }

int bthread_mutex_lock(bthread_mutex_t* m) { __builtin_trap() /* STUB: not implemented */; }

int bthread_mutex_timedlock(bthread_mutex_t* __restrict m,
                            const struct timespec* __restrict abstime) { __builtin_trap() /* STUB: not implemented */; }

int bthread_mutex_unlock(bthread_mutex_t* m) { __builtin_trap() /* STUB: not implemented */; }

int bthread_mutexattr_init(bthread_mutexattr_t* attr) { __builtin_trap() /* STUB: not implemented */; }

int bthread_mutexattr_disable_csite(bthread_mutexattr_t* attr) { __builtin_trap() /* STUB: not implemented */; }

int bthread_mutexattr_destroy(bthread_mutexattr_t* attr) { __builtin_trap() /* STUB: not implemented */; }

#ifndef NO_PTHREAD_MUTEX_HOOK

int pthread_mutex_init(pthread_mutex_t * __restrict mutex,
                       const pthread_mutexattr_t* __restrict mutexattr) { __builtin_trap() /* STUB: not implemented */; }

int pthread_mutex_destroy(pthread_mutex_t* mutex) { __builtin_trap() /* STUB: not implemented */; }

int pthread_mutex_lock(pthread_mutex_t* mutex) { __builtin_trap() /* STUB: not implemented */; }

#if defined(OS_LINUX) && defined(OS_POSIX) && defined(__USE_XOPEN2K)
int pthread_mutex_timedlock(pthread_mutex_t *__restrict __mutex,
				            const struct timespec *__restrict __abstime) { __builtin_trap() /* STUB: not implemented */; }
#endif // OS_POSIX __USE_XOPEN2K

int pthread_mutex_trylock(pthread_mutex_t* mutex) { __builtin_trap() /* STUB: not implemented */; }

int pthread_mutex_unlock(pthread_mutex_t* mutex) { __builtin_trap() /* STUB: not implemented */; }
#endif // NO_PTHREAD_MUTEX_HOOK


__END_DECLS
