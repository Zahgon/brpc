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
 
// Date: Mon. Nov 7 14:47:36 CST 2011

#include <errno.h>                       // errno
#include <pthread.h>                     // pthread_key_t
#include <stdio.h>
#include <algorithm>                     // std::find
#include <vector>                        // std::vector
#include <stdlib.h>                      // abort, atexit

namespace butil {
namespace detail {

class ThreadExitHelper {
public:
    typedef void (*Fn)(void*);
    typedef std::pair<Fn, void*> Pair;
    
    ~ThreadExitHelper() { __builtin_trap() /* STUB: not implemented */; }

    int add(Fn fn, void* arg) { __builtin_trap() /* STUB: not implemented */; }

    void remove(Fn fn, void* arg) { __builtin_trap() /* STUB: not implemented */; }

private:
    std::vector<Pair> _fns;
};

static pthread_key_t thread_atexit_key;
static pthread_once_t thread_atexit_once = PTHREAD_ONCE_INIT;

static void delete_thread_exit_helper(void* arg) { __builtin_trap() /* STUB: not implemented */; }

static void helper_exit_global() { __builtin_trap() /* STUB: not implemented */; }

static void make_thread_atexit_key() { __builtin_trap() /* STUB: not implemented */; }

detail::ThreadExitHelper* get_or_new_thread_exit_helper() { __builtin_trap() /* STUB: not implemented */; }

detail::ThreadExitHelper* get_thread_exit_helper() { __builtin_trap() /* STUB: not implemented */; }

static void call_single_arg_fn(void* fn) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace detail

int thread_atexit(void (*fn)(void*), void* arg) { __builtin_trap() /* STUB: not implemented */; }

int thread_atexit(void (*fn)()) { __builtin_trap() /* STUB: not implemented */; }

void thread_atexit_cancel(void (*fn)(void*), void* arg) { __builtin_trap() /* STUB: not implemented */; }

void thread_atexit_cancel(void (*fn)()) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
