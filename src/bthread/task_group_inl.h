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

// Date: Tue Jul 10 17:40:58 CST 2012

#ifndef BTHREAD_TASK_GROUP_INL_H
#define BTHREAD_TASK_GROUP_INL_H

namespace bthread {

// Utilities to manipulate bthread_t
inline bthread_t make_tid(uint32_t version, butil::ResourceId<TaskMeta> slot) { __builtin_trap() /* STUB: not implemented */; }

inline butil::ResourceId<TaskMeta> get_slot(bthread_t tid) { __builtin_trap() /* STUB: not implemented */; }
inline uint32_t get_version(bthread_t tid) { __builtin_trap() /* STUB: not implemented */; }

inline TaskMeta* TaskGroup::address_meta(bthread_t tid) { __builtin_trap() /* STUB: not implemented */; }

inline void TaskGroup::exchange(TaskGroup** pg, TaskMeta* next_meta) { __builtin_trap() /* STUB: not implemented */; }

inline void TaskGroup::sched_to(TaskGroup** pg, bthread_t next_tid) { __builtin_trap() /* STUB: not implemented */; }

inline void TaskGroup::push_rq(bthread_t tid) { __builtin_trap() /* STUB: not implemented */; }

inline void TaskGroup::flush_nosignal_tasks_remote() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace bthread

#endif  // BTHREAD_TASK_GROUP_INL_H
