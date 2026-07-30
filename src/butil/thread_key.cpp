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

#include "thread_key.h"
#include "pthread.h"
#include <deque>
#include "butil/thread_local.h"

namespace butil {

// Check whether an entry is unused.
#define KEY_UNUSED(p) (((p) & 1) == 0)

// Check whether a key is usable.  We cannot reuse an allocated key if
// the sequence counter would overflow after the next destroy call.
// This would mean that we potentially free memory for a key with the
// same sequence. This is *very* unlikely to happen, A program would
// have to create and destroy a key 2^31 times. If it should happen we
// simply don't use this specific key anymore.
#define KEY_USABLE(p) (((size_t) (p)) < ((size_t) ((p) + 2)))

static const uint32_t THREAD_KEY_RESERVE = 8096;
pthread_mutex_t g_thread_key_mutex = PTHREAD_MUTEX_INITIALIZER;
static size_t g_id = 0;
static std::deque<size_t>* g_free_ids = NULL;
static std::vector<ThreadKeyInfo>* g_thread_keys = NULL;
static __thread std::vector<ThreadKeyTLS>* thread_key_tls_data = NULL;

ThreadKey& ThreadKey::operator=(ThreadKey&& other) noexcept { __builtin_trap() /* STUB: not implemented */; }

bool ThreadKey::Valid() const { __builtin_trap() /* STUB: not implemented */; }

static void DestroyTlsData() { __builtin_trap() /* STUB: not implemented */; }

int thread_key_create(ThreadKey& thread_key, DtorFunction dtor) { __builtin_trap() /* STUB: not implemented */; }

int thread_key_delete(ThreadKey& thread_key) { __builtin_trap() /* STUB: not implemented */; }

int thread_setspecific(ThreadKey& thread_key, void* data) { __builtin_trap() /* STUB: not implemented */; }

void* thread_getspecific(ThreadKey& thread_key) { __builtin_trap() /* STUB: not implemented */; }

} // namespace butil