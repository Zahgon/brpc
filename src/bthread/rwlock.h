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

#ifndef  BTHREAD_RWLOCK_H
#define  BTHREAD_RWLOCK_H

#include "bthread/types.h"
#include "bthread/bthread.h"
#include "butil/scoped_lock.h"

namespace bthread {

// The C++ Wrapper of bthread_rwlock

// NOTE: Not aligned to cacheline as the container of RWLock is practically aligned.

class RWLock {
public:
    typedef bthread_rwlock_t* native_handler_type;

    RWLock() { __builtin_trap() /* STUB: not implemented */; }

    ~RWLock() { __builtin_trap() /* STUB: not implemented */; }

    DISALLOW_COPY_AND_ASSIGN(RWLock);

    native_handler_type native_handler() { __builtin_trap() /* STUB: not implemented */; }

    void rdlock() { __builtin_trap() /* STUB: not implemented */; }

    bool try_rdlock() { __builtin_trap() /* STUB: not implemented */; }

    bool timed_rdlock(const struct timespec* abstime) { __builtin_trap() /* STUB: not implemented */; }

    void wrlock() { __builtin_trap() /* STUB: not implemented */; }

    bool try_wrlock() { __builtin_trap() /* STUB: not implemented */; }

    bool timed_wrlock(const struct timespec* abstime) { __builtin_trap() /* STUB: not implemented */; }

    void unlock() { __builtin_trap() /* STUB: not implemented */; }

private:
    bthread_rwlock_t _rwlock{};
};

// Read lock guard of rwlock.
class RWLockRdGuard {
public:
    explicit RWLockRdGuard(bthread_rwlock_t& rwlock)
        : _rwlock(&rwlock) { __builtin_trap() /* STUB: not implemented */; }

    explicit RWLockRdGuard(RWLock& rwlock)
        : RWLockRdGuard(*rwlock.native_handler()) { __builtin_trap() /* STUB: not implemented */; }

    ~RWLockRdGuard() { __builtin_trap() /* STUB: not implemented */; }

    DISALLOW_COPY_AND_ASSIGN(RWLockRdGuard);

private:
    bthread_rwlock_t* _rwlock;
};

// Write lock guard of rwlock.
class RWLockWrGuard {
public:
    explicit RWLockWrGuard(bthread_rwlock_t& rwlock)
        : _rwlock(&rwlock) { __builtin_trap() /* STUB: not implemented */; }

    explicit RWLockWrGuard(RWLock& rwlock)
        : RWLockWrGuard(*rwlock.native_handler()) { __builtin_trap() /* STUB: not implemented */; }

    ~RWLockWrGuard() { __builtin_trap() /* STUB: not implemented */; }

    DISALLOW_COPY_AND_ASSIGN(RWLockWrGuard);

private:
    bthread_rwlock_t* _rwlock;
};

} // namespace bthread

namespace std {

template <>
class lock_guard<bthread_rwlock_t> {
public:
    lock_guard(bthread_rwlock_t& rwlock, bool read)
        :_rwlock(&rwlock), _read(read) { __builtin_trap() /* STUB: not implemented */; }

    ~lock_guard() { __builtin_trap() /* STUB: not implemented */; }

    DISALLOW_COPY_AND_ASSIGN(lock_guard);

private:
    bthread_rwlock_t* _rwlock;
    bool _read;
};

template <>
class lock_guard<bthread::RWLock> {
public:
    lock_guard(bthread::RWLock& rwlock, bool read)
        :_rwlock_guard(*rwlock.native_handler(), read) { __builtin_trap() /* STUB: not implemented */; }

    DISALLOW_COPY_AND_ASSIGN(lock_guard);

private:
    std::lock_guard<bthread_rwlock_t> _rwlock_guard;
};

} // namespace std

#endif  //BTHREAD_RWLOCK_H
