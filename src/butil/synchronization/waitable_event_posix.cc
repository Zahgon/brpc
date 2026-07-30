// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <algorithm>
#include <vector>

#include "butil/logging.h"
#include "butil/synchronization/waitable_event.h"
#include "butil/synchronization/condition_variable.h"
#include "butil/synchronization/lock.h"
#include "butil/threading/thread_restrictions.h"
#include "butil/time/time.h"

// -----------------------------------------------------------------------------
// A WaitableEvent on POSIX is implemented as a wait-list. Currently we don't
// support cross-process events (where one process can signal an event which
// others are waiting on). Because of this, we can avoid having one thread per
// listener in several cases.
//
// The WaitableEvent maintains a list of waiters, protected by a lock. Each
// waiter is either an async wait, in which case we have a Task and the
// MessageLoop to run it on, or a blocking wait, in which case we have the
// condition variable to signal.
//
// Waiting involves grabbing the lock and adding oneself to the wait list. Async
// waits can be canceled, which means grabbing the lock and removing oneself
// from the list.
//
// Waiting on multiple events is handled by adding a single, synchronous wait to
// the wait-list of many events. An event passes a pointer to itself when
// firing a waiter and so we can store that pointer to find out which event
// triggered.
// -----------------------------------------------------------------------------

namespace butil {

// -----------------------------------------------------------------------------
// This is just an abstract base class for waking the two types of waiters
// -----------------------------------------------------------------------------
WaitableEvent::WaitableEvent(bool manual_reset, bool initially_signaled)
    : kernel_(new WaitableEventKernel(manual_reset, initially_signaled)) { __builtin_trap() /* STUB: not implemented */; }

WaitableEvent::~WaitableEvent() { __builtin_trap() /* STUB: not implemented */; }

void WaitableEvent::Reset() { __builtin_trap() /* STUB: not implemented */; }

void WaitableEvent::Signal() { __builtin_trap() /* STUB: not implemented */; }

bool WaitableEvent::IsSignaled() { __builtin_trap() /* STUB: not implemented */; }

// -----------------------------------------------------------------------------
// Synchronous waits

// -----------------------------------------------------------------------------
// This is a synchronous waiter. The thread is waiting on the given condition
// variable and the fired flag in this object.
// -----------------------------------------------------------------------------
class SyncWaiter : public WaitableEvent::Waiter {
 public:
  SyncWaiter()
      : fired_(false),
        signaling_event_(NULL),
        lock_(),
        cv_(&lock_) { __builtin_trap() /* STUB: not implemented */; }

  virtual bool Fire(WaitableEvent* signaling_event) OVERRIDE { __builtin_trap() /* STUB: not implemented */; }

  WaitableEvent* signaling_event() const { __builtin_trap() /* STUB: not implemented */; }

  // ---------------------------------------------------------------------------
  // These waiters are always stack allocated and don't delete themselves. Thus
  // there's no problem and the ABA tag is the same as the object pointer.
  // ---------------------------------------------------------------------------
  virtual bool Compare(void* tag) OVERRIDE { __builtin_trap() /* STUB: not implemented */; }

  // ---------------------------------------------------------------------------
  // Called with lock held.
  // ---------------------------------------------------------------------------
  bool fired() const { __builtin_trap() /* STUB: not implemented */; }

  // ---------------------------------------------------------------------------
  // During a TimedWait, we need a way to make sure that an auto-reset
  // WaitableEvent doesn't think that this event has been signaled between
  // unlocking it and removing it from the wait-list. Called with lock held.
  // ---------------------------------------------------------------------------
  void Disable() { __builtin_trap() /* STUB: not implemented */; }

  butil::Lock* lock() { __builtin_trap() /* STUB: not implemented */; }

  butil::ConditionVariable* cv() { __builtin_trap() /* STUB: not implemented */; }

 private:
  bool fired_;
  WaitableEvent* signaling_event_;  // The WaitableEvent which woke us
  butil::Lock lock_;
  butil::ConditionVariable cv_;
};

void WaitableEvent::Wait() { __builtin_trap() /* STUB: not implemented */; }

bool WaitableEvent::TimedWait(const TimeDelta& max_time) { __builtin_trap() /* STUB: not implemented */; }

// -----------------------------------------------------------------------------
// Synchronous waiting on multiple objects.

static bool  // StrictWeakOrdering
cmp_fst_addr(const std::pair<WaitableEvent*, unsigned> &a,
             const std::pair<WaitableEvent*, unsigned> &b) { __builtin_trap() /* STUB: not implemented */; }

// static
size_t WaitableEvent::WaitMany(WaitableEvent** raw_waitables,
                               size_t count) { __builtin_trap() /* STUB: not implemented */; }

// -----------------------------------------------------------------------------
// If return value == 0:
//   The locks of the WaitableEvents have been taken in order and the Waiter has
//   been enqueued in the wait-list of each. None of the WaitableEvents are
//   currently signaled
// else:
//   None of the WaitableEvent locks are held. The Waiter has not been enqueued
//   in any of them and the return value is the index of the first WaitableEvent
//   which was signaled, from the end of the array.
// -----------------------------------------------------------------------------
// static
size_t WaitableEvent::EnqueueMany
    (std::pair<WaitableEvent*, size_t>* waitables,
     size_t count, Waiter* waiter) { __builtin_trap() /* STUB: not implemented */; }

// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
// Private functions...

WaitableEvent::WaitableEventKernel::WaitableEventKernel(bool manual_reset,
                                                        bool initially_signaled)
    : manual_reset_(manual_reset),
      signaled_(initially_signaled) { __builtin_trap() /* STUB: not implemented */; }

WaitableEvent::WaitableEventKernel::~WaitableEventKernel() { __builtin_trap() /* STUB: not implemented */; }

// -----------------------------------------------------------------------------
// Wake all waiting waiters. Called with lock held.
// -----------------------------------------------------------------------------
bool WaitableEvent::SignalAll() { __builtin_trap() /* STUB: not implemented */; }

// ---------------------------------------------------------------------------
// Try to wake a single waiter. Return true if one was woken. Called with lock
// held.
// ---------------------------------------------------------------------------
bool WaitableEvent::SignalOne() { __builtin_trap() /* STUB: not implemented */; }

// -----------------------------------------------------------------------------
// Add a waiter to the list of those waiting. Called with lock held.
// -----------------------------------------------------------------------------
void WaitableEvent::Enqueue(Waiter* waiter) { __builtin_trap() /* STUB: not implemented */; }

// -----------------------------------------------------------------------------
// Remove a waiter from the list of those waiting. Return true if the waiter was
// actually removed. Called with lock held.
// -----------------------------------------------------------------------------
bool WaitableEvent::WaitableEventKernel::Dequeue(Waiter* waiter, void* tag) { __builtin_trap() /* STUB: not implemented */; }

// -----------------------------------------------------------------------------

}  // namespace butil
