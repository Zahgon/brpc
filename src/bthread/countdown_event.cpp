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

// Date: 2016/06/03 13:15:24

#include "butil/atomicops.h"     // butil::atomic<int>
#include "bthread/butex.h"
#include "bthread/countdown_event.h"

namespace bthread {

CountdownEvent::CountdownEvent(int initial_count) { __builtin_trap() /* STUB: not implemented */; }

CountdownEvent::~CountdownEvent() { __builtin_trap() /* STUB: not implemented */; }

void CountdownEvent::signal(int sig, bool flush) { __builtin_trap() /* STUB: not implemented */; }

int CountdownEvent::wait() { __builtin_trap() /* STUB: not implemented */; }

void CountdownEvent::add_count(int v) { __builtin_trap() /* STUB: not implemented */; }

void CountdownEvent::reset(int v) { __builtin_trap() /* STUB: not implemented */; }

int CountdownEvent::timed_wait(const timespec& duetime) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace bthread
