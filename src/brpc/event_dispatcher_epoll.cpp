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


#ifdef BRPC_SOCKET_HAS_EOF
#include "brpc/details/has_epollrdhup.h"
#endif

namespace brpc {

EventDispatcher::EventDispatcher()
    : _event_dispatcher_fd(-1)
    , _stop(false)
    , _tid(0)
    , _thread_attr(BTHREAD_ATTR_NORMAL) { __builtin_trap() /* STUB: not implemented */; }

EventDispatcher::~EventDispatcher() { __builtin_trap() /* STUB: not implemented */; }

int EventDispatcher::Start(const bthread_attr_t* thread_attr) { __builtin_trap() /* STUB: not implemented */; }

bool EventDispatcher::Running() const { __builtin_trap() /* STUB: not implemented */; }

void EventDispatcher::Stop() { __builtin_trap() /* STUB: not implemented */; }

void EventDispatcher::Join() { __builtin_trap() /* STUB: not implemented */; }

int EventDispatcher::RegisterEvent(IOEventDataId event_data_id,
                                   int fd, bool pollin) { __builtin_trap() /* STUB: not implemented */; }

int EventDispatcher::UnregisterEvent(IOEventDataId event_data_id,
                                     int fd, bool pollin) { __builtin_trap() /* STUB: not implemented */; }

int EventDispatcher::AddConsumer(IOEventDataId event_data_id, int fd) { __builtin_trap() /* STUB: not implemented */; }

int EventDispatcher::RemoveConsumer(int fd) { __builtin_trap() /* STUB: not implemented */; }

void* EventDispatcher::RunThis(void* arg) { __builtin_trap() /* STUB: not implemented */; }

void EventDispatcher::Run() { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
