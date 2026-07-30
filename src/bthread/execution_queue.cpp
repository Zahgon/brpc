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

// Date: 2016/04/16 18:43:24

#include "bthread/execution_queue.h"

#include "butil/memory/singleton_on_pthread_once.h"
#include "butil/resource_pool.h"         // butil::get_resource
#include "butil/threading/platform_thread.h"

namespace bthread {

//May be false on different platforms
//BAIDU_CASSERT(sizeof(TaskNode) == 128, sizeof_TaskNode_must_be_128);
//BAIDU_CASSERT(offsetof(TaskNode, static_task_mem) + sizeof(TaskNode().static_task_mem) == 128, sizeof_TaskNode_must_be_128);
BAIDU_CASSERT(sizeof(ExecutionQueue<int>) == sizeof(ExecutionQueueBase),
              sizeof_ExecutionQueue_must_be_the_same_with_ExecutionQueueBase);
BAIDU_CASSERT(sizeof(TaskIterator<int>) == sizeof(TaskIteratorBase),
              sizeof_TaskIterator_must_be_the_same_with_TaskIteratorBase);
namespace /*anonymous*/ {
typedef butil::ResourceId<ExecutionQueueBase> slot_id_t;

inline slot_id_t WARN_UNUSED_RESULT slot_of_id(uint64_t id) { __builtin_trap() /* STUB: not implemented */; }

inline uint64_t make_id(uint32_t version, slot_id_t slot) { __builtin_trap() /* STUB: not implemented */; }
}  // namespace anonymous

struct ExecutionQueueVars {
    bvar::Adder<int64_t> running_task_count;
    bvar::Adder<int64_t> execq_count;
    bvar::Adder<int64_t> execq_active_count;
    
    ExecutionQueueVars();
};

ExecutionQueueVars::ExecutionQueueVars()
    : running_task_count("bthread_execq_running_task_count")
    , execq_count("bthread_execq_count")
    , execq_active_count("bthread_execq_active_count") { __builtin_trap() /* STUB: not implemented */; }

inline ExecutionQueueVars* get_execq_vars() { __builtin_trap() /* STUB: not implemented */; }

void ExecutionQueueBase::start_execute(TaskNode* node) { __builtin_trap() /* STUB: not implemented */; }

void* ExecutionQueueBase::_execute_tasks(void* arg) { __builtin_trap() /* STUB: not implemented */; }

void* ExecutionQueueBase::_execute_tasks_pthread(void* arg) { __builtin_trap() /* STUB: not implemented */; }

void ExecutionQueueBase::return_task_node(TaskNode* node) { __builtin_trap() /* STUB: not implemented */; }

void ExecutionQueueBase::_on_recycle() { __builtin_trap() /* STUB: not implemented */; }

int ExecutionQueueBase::join(uint64_t id) { __builtin_trap() /* STUB: not implemented */; }

int ExecutionQueueBase::stop() { __builtin_trap() /* STUB: not implemented */; }

int ExecutionQueueBase::_execute(TaskNode* head, bool high_priority, int* niterated) { __builtin_trap() /* STUB: not implemented */; }

TaskNode* ExecutionQueueBase::allocate_node() { __builtin_trap() /* STUB: not implemented */; }

TaskNode* const TaskNode::UNCONNECTED = (TaskNode*)-1L;

ExecutionQueueBase::scoped_ptr_t ExecutionQueueBase::address(uint64_t id) { __builtin_trap() /* STUB: not implemented */; }

int ExecutionQueueBase::create(uint64_t* id, const ExecutionQueueOptions* options,
                               execute_func_t execute_func,
                               clear_task_mem clear_func,
                               void* meta, void* type_specific_function) { __builtin_trap() /* STUB: not implemented */; }

inline bool TaskIteratorBase::should_break_for_high_priority_tasks() { __builtin_trap() /* STUB: not implemented */; }

void TaskIteratorBase::operator++() { __builtin_trap() /* STUB: not implemented */; }

TaskIteratorBase::~TaskIteratorBase() { __builtin_trap() /* STUB: not implemented */; }

} // namespace bthread
