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

// Date: 2015/10/27 17:39:48

#ifndef  BTHREAD_EXECUTION_QUEUE_INL_H
#define  BTHREAD_EXECUTION_QUEUE_INL_H

#include "butil/atomicops.h"             // butil::atomic
#include "butil/macros.h"                // BAIDU_CACHELINE_ALIGNMENT
#include "butil/memory/scoped_ptr.h"     // butil::scoped_ptr
#include "butil/logging.h"               // LOG
#include "butil/time.h"                  // butil::cpuwide_time_ns
#include "butil/object_pool.h"           // butil::get_object
#include "bvar/bvar.h"                   // bvar::Adder
#include "bthread/butex.h"               // butex_construct
#include "butil/synchronization/condition_variable.h"

namespace bthread {

template <typename T>
struct ExecutionQueueId {
    uint64_t value;
};

struct TaskNode;
class ExecutionQueueBase;
typedef void (*clear_task_mem)(TaskNode*);

struct BAIDU_CACHELINE_ALIGNMENT TaskNode {
    enum TaskStatus {
        UNEXECUTED = 0,
        EXECUTING = 1,
        EXECUTED = 2
    };

    TaskNode()
        : version(0)
        , status(UNEXECUTED)
        , stop_task(false)
        , iterated(false) 
        , high_priority(false)
        , in_place(false) 
        , next(UNCONNECTED)
        , q(NULL)
    {}
    ~TaskNode() {}
    int cancel(int64_t expected_version) {
        BAIDU_SCOPED_LOCK(mutex);
        if (version != expected_version) {
            return -1;
        }
        if (status == UNEXECUTED) {
            status = EXECUTED;
            return 0;
        }
        return status == EXECUTED ? -1 : 1;
    }
    void set_executed() {
        BAIDU_SCOPED_LOCK(mutex);
        status = EXECUTED;
    }
    bool peek_to_execute() {
        BAIDU_SCOPED_LOCK(mutex);
        if (status == UNEXECUTED) {
            status = EXECUTING;
            return true;
        }
        return false;
    }
    butil::Mutex mutex;  // to guard version and status
    int64_t version;
    uint8_t status;
    bool stop_task;
    bool iterated;
    bool high_priority;
    bool in_place;
    TaskNode* next;
    ExecutionQueueBase* q;
    union {
        char static_task_mem[56];  // Make sizeof TaskNode exactly 128 bytes
        char* dynamic_task_mem;
    };

    void clear_before_return(clear_task_mem clear_func) {
        if (!stop_task) {
            clear_func(this);
            CHECK(iterated);
        }
        q = NULL;
        std::unique_lock<butil::Mutex> lck(mutex);
        ++version;
        const int saved_status = status;
        status = UNEXECUTED;
        lck.unlock();
        CHECK_NE(saved_status, UNEXECUTED);
        LOG_IF(WARNING, saved_status == EXECUTING) 
                << "Return a executing node, did you return before "
                   "iterator reached the end?";
    }

    static TaskNode* const UNCONNECTED;
};

// Specialize TaskNodeAllocator for types with different sizes
template <size_t size, bool small_object> struct TaskAllocatorBase {
};

template <size_t size>
struct TaskAllocatorBase<size, true> {
    inline static void* allocate(TaskNode* node)
    { __builtin_trap() /* STUB: not implemented */; }
    inline static void* get_allocated_mem(TaskNode* node)
    { __builtin_trap() /* STUB: not implemented */; }
    inline static void deallocate(TaskNode*) { __builtin_trap() /* STUB: not implemented */; }
};

template<size_t size>
struct TaskAllocatorBase<size, false> {
    inline static void* allocate(TaskNode* node) { __builtin_trap() /* STUB: not implemented */; }

    inline static void* get_allocated_mem(TaskNode* node)
    { __builtin_trap() /* STUB: not implemented */; }

    inline static void deallocate(TaskNode* node) { __builtin_trap() /* STUB: not implemented */; }
};

template <typename T>
struct TaskAllocator : public TaskAllocatorBase<
               sizeof(T), sizeof(T) <= sizeof(TaskNode().static_task_mem)>
{};

class TaskIteratorBase;

class BAIDU_CACHELINE_ALIGNMENT ExecutionQueueBase {
DISALLOW_COPY_AND_ASSIGN(ExecutionQueueBase);
struct Forbidden {};
friend class TaskIteratorBase;
    struct Dereferencer {
        void operator()(ExecutionQueueBase* queue) {
            if (queue != NULL) {
                queue->dereference();
            }
        }
    };
public:
    // User cannot create ExecutionQueue fron construct
    ExecutionQueueBase(Forbidden)
        : _head(NULL)
        , _versioned_ref(0)  // join() depends on even version
        , _high_priority_tasks(0)
        , _pthread_started(false)
        , _cond(&_mutex)
        , _current_head(NULL) {
        _join_butex = butex_create_checked<butil::atomic<int> >();
        _join_butex->store(0, butil::memory_order_relaxed);
    }

    ~ExecutionQueueBase() { __builtin_trap() /* STUB: not implemented */; }

    bool stopped() const { __builtin_trap() /* STUB: not implemented */; }
    int stop();
    static int join(uint64_t id);
protected:
    typedef int (*execute_func_t)(void*, void*, TaskIteratorBase&);
    typedef scoped_ptr<ExecutionQueueBase, Dereferencer>  scoped_ptr_t;
    int dereference();
    static int create(uint64_t* id, const ExecutionQueueOptions* options,
                      execute_func_t execute_func,
                      clear_task_mem clear_func,
                      void* meta, void* type_specific_function);
    static scoped_ptr_t address(uint64_t id) WARN_UNUSED_RESULT;
    void start_execute(TaskNode* node);
    TaskNode* allocate_node();
    void return_task_node(TaskNode* node);

private:

    bool _more_tasks(TaskNode* old_head, TaskNode** new_tail,
                     bool has_uniterated);
    void _release_additional_reference() { __builtin_trap() /* STUB: not implemented */; }
    void _on_recycle();
    int _execute(TaskNode* head, bool high_priority, int* niterated);
    static void* _execute_tasks(void* arg);
    static void* _execute_tasks_pthread(void* arg);

    static inline uint32_t _version_of_id(uint64_t id) WARN_UNUSED_RESULT { __builtin_trap() /* STUB: not implemented */; }

    static inline uint32_t _version_of_vref(int64_t vref) WARN_UNUSED_RESULT { __builtin_trap() /* STUB: not implemented */; }

    static inline uint32_t _ref_of_vref(int64_t vref) WARN_UNUSED_RESULT { __builtin_trap() /* STUB: not implemented */; }

    static inline int64_t _make_vref(uint32_t version, int32_t ref) { __builtin_trap() /* STUB: not implemented */; }

    // Don't change the order of _head, _versioned_ref and _stopped unless you 
    // see improvement of performance in test
    BAIDU_CACHELINE_ALIGNMENT butil::atomic<TaskNode*> _head;
    BAIDU_CACHELINE_ALIGNMENT butil::atomic<uint64_t> _versioned_ref;
    BAIDU_CACHELINE_ALIGNMENT butil::atomic<bool> _stopped;
    butil::atomic<int64_t> _high_priority_tasks;
    uint64_t _this_id;
    void* _meta;
    void* _type_specific_function;
    execute_func_t _execute_func;
    clear_task_mem _clear_func;
    ExecutionQueueOptions _options;
    butil::atomic<int>* _join_butex;

    // For pthread mode.
    pthread_t _pid;
    bool _pthread_started;
    butil::Mutex _mutex;
    butil::ConditionVariable _cond;
    TaskNode* _current_head; // Current task head of each execution.
};

template <typename T>
class ExecutionQueue : public ExecutionQueueBase {
struct Forbidden {};
friend class TaskIterator<T>;
    typedef ExecutionQueueBase                                  Base;
    ExecutionQueue();
public:
    typedef ExecutionQueue<T>                                   self_type;
    struct Dereferencer {
        void operator()(self_type* queue) { __builtin_trap() /* STUB: not implemented */; }
    };
    typedef scoped_ptr<self_type, Dereferencer>                 scoped_ptr_t;
    typedef bthread::ExecutionQueueId<T>                        id_t;
    typedef TaskIterator<T>                                     iterator;
    typedef int (*execute_func_t)(void*, iterator&);
    typedef TaskAllocator<T>                                    allocator;
    BAIDU_CASSERT(sizeof(execute_func_t) == sizeof(void*),
                  sizeof_function_must_be_equal_to_sizeof_voidptr);

    static void clear_task_mem(TaskNode* node) { __builtin_trap() /* STUB: not implemented */; }

    static int execute_task(void* meta, void* specific_function,
                            TaskIteratorBase& it) { __builtin_trap() /* STUB: not implemented */; }

    inline static int create(id_t* id, const ExecutionQueueOptions* options,
                             execute_func_t execute_func, void* meta) { __builtin_trap() /* STUB: not implemented */; }

    inline static scoped_ptr_t address(id_t id) WARN_UNUSED_RESULT { __builtin_trap() /* STUB: not implemented */; }

    int execute(typename butil::add_const_reference<T>::type task) { __builtin_trap() /* STUB: not implemented */; }

    int execute(typename butil::add_const_reference<T>::type task,
                const TaskOptions* options, TaskHandle* handle) { __builtin_trap() /* STUB: not implemented */; }


    int execute(T&& task) { __builtin_trap() /* STUB: not implemented */; }

    int execute(T&& task,
                const TaskOptions* options, TaskHandle* handle) { __builtin_trap() /* STUB: not implemented */; }
};

inline ExecutionQueueOptions::ExecutionQueueOptions()
    : use_pthread(false)
    , bthread_attr(BTHREAD_ATTR_NORMAL)
    , executor(NULL)
{ __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline int execution_queue_start(
        ExecutionQueueId<T>* id,
        const ExecutionQueueOptions* options,
        int (*execute)(void* meta, TaskIterator<T>&),
        void* meta) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
typename ExecutionQueue<T>::scoped_ptr_t 
execution_queue_address(ExecutionQueueId<T> id) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline int execution_queue_execute(ExecutionQueueId<T> id, 
                       typename butil::add_const_reference<T>::type task) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline int execution_queue_execute(ExecutionQueueId<T> id, 
                       typename butil::add_const_reference<T>::type task,
                       const TaskOptions* options) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline int execution_queue_execute(ExecutionQueueId<T> id, 
                       typename butil::add_const_reference<T>::type task,
                       const TaskOptions* options,
                       TaskHandle* handle) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline int execution_queue_execute(ExecutionQueueId<T> id,
                                   T&& task) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline int execution_queue_execute(ExecutionQueueId<T> id,
                                   T&& task,
                                   const TaskOptions* options) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline int execution_queue_execute(ExecutionQueueId<T> id,
                                   T&& task,
                                   const TaskOptions* options,
                                   TaskHandle* handle) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline int execution_queue_stop(ExecutionQueueId<T> id) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline int execution_queue_join(ExecutionQueueId<T> id) { __builtin_trap() /* STUB: not implemented */; }

inline TaskOptions::TaskOptions()
    : high_priority(false)
    , in_place_if_possible(false)
{ __builtin_trap() /* STUB: not implemented */; }

inline TaskOptions::TaskOptions(bool high_priority, bool in_place_if_possible)
    : high_priority(high_priority)
    , in_place_if_possible(in_place_if_possible)
{ __builtin_trap() /* STUB: not implemented */; }

//--------------------- TaskIterator ------------------------

inline TaskIteratorBase::operator bool() const { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline typename TaskIterator<T>::reference
TaskIterator<T>::operator*() const { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
TaskIterator<T>& TaskIterator<T>::operator++() { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
void TaskIterator<T>::operator++(int) { __builtin_trap() /* STUB: not implemented */; }

inline TaskHandle::TaskHandle()
    : node(NULL)
    , version(0)
{ __builtin_trap() /* STUB: not implemented */; }

inline int execution_queue_cancel(const TaskHandle& h) { __builtin_trap() /* STUB: not implemented */; }

// ---------------------ExecutionQueueBase--------------------
inline bool ExecutionQueueBase::_more_tasks(
        TaskNode* old_head, TaskNode** new_tail, 
        bool has_uniterated) { __builtin_trap() /* STUB: not implemented */; }

inline int ExecutionQueueBase::dereference() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace bthread

namespace butil {
// TaskNode::cancel() may access the TaskNode object returned to the ObjectPool<TaskNode>,
// so ObjectPool<TaskNode> can not poison the memory region of TaskNode.
template <>
struct ObjectPoolWithASanPoison<bthread::TaskNode> : false_type {};
} // namespace butil

#endif  //BTHREAD_EXECUTION_QUEUE_INL_H
