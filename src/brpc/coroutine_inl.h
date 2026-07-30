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

#ifndef BRPC_COROUTINE_INL_H
#define BRPC_COROUTINE_INL_H

#include "bthread/unstable.h"   // bthread_timer_add
#include "bthread/butex.h"      // butex_wake/butex_wait

namespace brpc {
namespace experimental {

namespace detail {

class AwaitablePromiseBase {
public:
    AwaitablePromiseBase() { __builtin_trap() /* STUB: not implemented */; }

    virtual ~AwaitablePromiseBase() { __builtin_trap() /* STUB: not implemented */; }

    virtual void resume() = 0;
    virtual void destroy() = 0;

    bool needs_suspend() { __builtin_trap() /* STUB: not implemented */; }

    void set_needs_suspend() { __builtin_trap() /* STUB: not implemented */; }

    // For a Coroutine's leaf function
    // Its caller will be suspended, waiting for its done.
    // But the suspend and done are always in different threads.
    // It may suspend before done, or done before suspend.
    // So we use an atomic<bool>, after first suspend_or_done() it will become true.
    // Then the second suspend_or_done(), exchange(true) will returns true.
    // Then we can safely delete this.
    void suspend_or_done() { __builtin_trap() /* STUB: not implemented */; }

    void on_suspend() { __builtin_trap() /* STUB: not implemented */; }
    void on_done() { __builtin_trap() /* STUB: not implemented */; }

    void set_callback(std::function<void()> cb) { __builtin_trap() /* STUB: not implemented */; }

    void set_caller(AwaitablePromiseBase* caller) { __builtin_trap() /* STUB: not implemented */; }

    // When the coroutine function begins, initial_suspend() will be called
    auto initial_suspend() { __builtin_trap() /* STUB: not implemented */; }

    // When the coroutine function throws unhandled exception, unhandled_exception() will be called
    void unhandled_exception() { __builtin_trap() /* STUB: not implemented */; }

    // When the coroutine function ends, final_suspend() will be called
    auto final_suspend() noexcept { __builtin_trap() /* STUB: not implemented */; }

private:
    // For a Coroutine's root function, it needs a callback to notify its waiter
    std::function<void()> _callback;
    // For a Coroutine's leaf function, it is always resumed from another thread.
    // It needs an atomic variable to keep thread safety.
    // Non-leaf function does't need this, so we defined it as an optional pointer.
    std::atomic<bool>* _suspended_or_done{nullptr};
    // For a Coroutine's non-root function, it needs to resume its caller when it finished.
    AwaitablePromiseBase* _caller{nullptr};
};

template <typename T>
class AwaitablePromise : public AwaitablePromiseBase {
public:
    T value() { __builtin_trap() /* STUB: not implemented */; }

    void set_value(T value) { __builtin_trap() /* STUB: not implemented */; }

    void resume() override { __builtin_trap() /* STUB: not implemented */; }

    void destroy() override { __builtin_trap() /* STUB: not implemented */; }

    // When we call a coroutine function, an AwaitablePromise<T> will be created.
    // Then call its get_return_object() to return an Awaitable<T>.
    auto get_return_object() { __builtin_trap() /* STUB: not implemented */; }

    // When we call co_return in a function, return_value() will be called.
    auto return_value(T v) { __builtin_trap() /* STUB: not implemented */; }

private:
    T _value;
    std::coroutine_handle<AwaitablePromise> _coro;
};

template <>
class AwaitablePromise<void> : public AwaitablePromiseBase {
public:
    void resume() override { __builtin_trap() /* STUB: not implemented */; }

    void destroy() override { __builtin_trap() /* STUB: not implemented */; }

    // When we call a coroutine function, an AwaitablePromise<void> will be created.
    // Then call its get_return_object() to return an Awaitable<void>.
    auto get_return_object() { __builtin_trap() /* STUB: not implemented */; }

    // When we call return in a coroutine function, return_value() will be called.
    auto return_value() { __builtin_trap() /* STUB: not implemented */; }

private:
    std::coroutine_handle<AwaitablePromise> _coro;
};

} // namespace detail

// When co_await an Awaitable<T>, await_ready() will be called automatically.
template <typename T>
inline bool Awaitable<T>::await_ready() { __builtin_trap() /* STUB: not implemented */; }

// If await_ready returns false, await_suspend() will be called automatically.
template <typename T>
template <typename U>
inline void Awaitable<T>::await_suspend(std::coroutine_handle<detail::AwaitablePromise<U> > awaiting) { __builtin_trap() /* STUB: not implemented */; }

// When the caller resumes from co_await, await_resume() will be called to get return value
template <typename T>
inline T Awaitable<T>::await_resume() { __builtin_trap() /* STUB: not implemented */; }

inline AwaitableDone::AwaitableDone()
    : _awaitable(new detail::AwaitablePromise<void>) { __builtin_trap() /* STUB: not implemented */; }
    
inline void AwaitableDone::Run() { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline Coroutine::Coroutine(Awaitable<T>&& aw, bool detach) { __builtin_trap() /* STUB: not implemented */; }

inline Coroutine::~Coroutine() { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline T Coroutine::join() { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline Awaitable<T> Coroutine::awaitable() { __builtin_trap() /* STUB: not implemented */; }

// NOTE: the caller will be resumed on bthread timer thread,
// bthread only have one timer thread, this may be performance bottle-neck
inline Awaitable<int> Coroutine::usleep(int sleep_us) { __builtin_trap() /* STUB: not implemented */; }

} // namespace experimental
} // namespace brpc

#endif // BRPC_COROUTINE_INL_H