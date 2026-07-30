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

#include "bthread/types.h"
#include "bthread/butex.h"

bthread_once_t::bthread_once_t()
    : _butex(bthread::butex_create_checked<butil::atomic<int>>())  { __builtin_trap() /* STUB: not implemented */; }

bthread_once_t::~bthread_once_t() { __builtin_trap() /* STUB: not implemented */; }

namespace bthread {

int bthread_once_impl(bthread_once_t* once_control, void (*init_routine)()) { __builtin_trap() /* STUB: not implemented */; }

} // namespace bthread

__BEGIN_DECLS

int bthread_once(bthread_once_t* once_control, void (*init_routine)()) { __builtin_trap() /* STUB: not implemented */; }

__END_DECLS