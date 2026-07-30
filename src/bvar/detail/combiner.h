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

// Date 2014/09/22 11:57:43

#ifndef  BVAR_COMBINER_H
#define  BVAR_COMBINER_H

#include <string>                       // std::string
#include <vector>                       // std::vector
#include <memory>
#include "butil/atomicops.h"             // butil::atomic
#include "butil/scoped_lock.h"           // BAIDU_SCOPED_LOCK
#include "butil/type_traits.h"           // butil::add_cr_non_integral
#include "butil/synchronization/lock.h"  // butil::Lock
#include "butil/containers/linked_list.h"// LinkNode
#include "bvar/detail/agent_group.h"    // detail::AgentGroup
#include "bvar/detail/is_atomical.h"
#include "bvar/detail/call_op_returning_void.h"

namespace bvar {
namespace detail {

// Parameter to merge_global.
template <typename Combiner>
class GlobalValue {
public:
    typedef typename Combiner::result_type result_type;
    typedef typename Combiner::Agent agent_type;

    GlobalValue(agent_type* a, Combiner* c) : _a(a), _c(c) { __builtin_trap() /* STUB: not implemented */; }

    // Call this method to unlock tls element and lock the combiner.
    // Unlocking tls element avoids potential deadlock with
    // AgentCombiner::reset(), which also means that tls element may be
    // changed during calling of this method. BE AWARE OF THIS!
    // After this method is called (and before unlock), tls element and
    // global_result will not be changed provided this method is called
    // from the thread owning the agent.
    result_type* lock() { __builtin_trap() /* STUB: not implemented */; }

    // Call this method to unlock the combiner and lock tls element again.
    void unlock() { __builtin_trap() /* STUB: not implemented */; }

private:
    agent_type* _a;
    Combiner* _c;
};

// Abstraction of tls element whose operations are all atomic.
template <typename T, typename Enabler = void>
class ElementContainer {
template <typename> friend class GlobalValue;
public:
    void load(T* out) { __builtin_trap() /* STUB: not implemented */; }

    void store(const T& new_value) { __builtin_trap() /* STUB: not implemented */; }

    void exchange(T* prev, const T& new_value) { __builtin_trap() /* STUB: not implemented */; }

    template <typename Op, typename T1>
    void modify(const Op &op, const T1 &value2) { __builtin_trap() /* STUB: not implemented */; }

    // [Unique]
    template <typename Op, typename GlobalValue>
    void merge_global(const Op &op, GlobalValue & global_value) { __builtin_trap() /* STUB: not implemented */; }

private:
    T _value;
    butil::Lock _lock;
};

template <typename T>
class ElementContainer<
    T, typename butil::enable_if<is_atomical<T>::value>::type> {
public:
    // We don't need any memory fencing here, every op is relaxed.
    
    inline void load(T* out) { __builtin_trap() /* STUB: not implemented */; }

    inline void store(T new_value) { __builtin_trap() /* STUB: not implemented */; }

    inline void exchange(T* prev, T new_value) { __builtin_trap() /* STUB: not implemented */; }

    // [Unique]
    inline bool compare_exchange_weak(T& expected, T new_value) { __builtin_trap() /* STUB: not implemented */; }

    template <typename Op, typename T1>
    void modify(const Op &op, const T1 &value2) { __builtin_trap() /* STUB: not implemented */; }

private:
    butil::atomic<T> _value;
};

template <typename ResultTp, typename ElementTp, typename BinaryOp>
class AgentCombiner
    : public std::enable_shared_from_this<AgentCombiner<ResultTp, ElementTp, BinaryOp>> {

public:
    typedef ResultTp result_type;
    typedef ElementTp element_type;
    typedef AgentCombiner<ResultTp, ElementTp, BinaryOp> self_type;
    typedef std::shared_ptr<self_type> self_shared_type;
    typedef std::weak_ptr<self_type> self_weak_type;
friend class GlobalValue<self_type>;

    struct Agent : public butil::LinkNode<Agent> {
        ~Agent() { __builtin_trap() /* STUB: not implemented */; }
        
        void reset(const ElementTp& val, const self_shared_type& c) { __builtin_trap() /* STUB: not implemented */; }

        // Call op(GlobalValue<Combiner> &, ElementTp &) to merge tls element
        // into global_result. The common impl. is:
        //   struct XXX {
        //       void operator()(GlobalValue<Combiner> & global_value,
        //                       ElementTp & local_value) const {
        //           if (test_for_merging(local_value)) {
        // 
        //               // Unlock tls element and lock combiner. Obviously
        //               // tls element can be changed during lock().
        //               ResultTp* g = global_value.lock();
        // 
        //               // *g and local_value are not changed provided
        //               // merge_global is called from the thread owning
        //               // the agent.
        //               merge(*g, local_value);
        //
        //               // unlock combiner and lock tls element again.
        //               global_value.unlock();
        //           }
        //
        //           // safe to modify local_value because it's already locked
        //           // or locked again after merging.
        //           ...
        //       }
        //   };
        // 
        // NOTE: Only available to non-atomic types.
        template <typename Op>
        void merge_global(const Op &op, self_shared_type& c) { __builtin_trap() /* STUB: not implemented */; }

        ElementContainer<ElementTp> element;
    private:
    friend class AgentCombiner<ResultTp, ElementTp, BinaryOp>;
        self_weak_type combiner;
    };

    typedef detail::AgentGroup<Agent> AgentGroup;

    explicit AgentCombiner(const ResultTp result_identity = ResultTp(),
                           const ElementTp element_identity = ElementTp(),
                           const BinaryOp& op = BinaryOp())
        : _id(AgentGroup::create_new_agent())
        , _op(op)
        , _global_result(result_identity)
        , _result_identity(result_identity)
        , _element_identity(element_identity) { __builtin_trap() /* STUB: not implemented */; }

    ~AgentCombiner() { __builtin_trap() /* STUB: not implemented */; }
    
    // [Threadsafe] May be called from anywhere
    ResultTp combine_agents() const { __builtin_trap() /* STUB: not implemented */; }

    typename butil::add_cr_non_integral<ElementTp>::type
    element_identity() const { __builtin_trap() /* STUB: not implemented */; }
    typename butil::add_cr_non_integral<ResultTp>::type
    result_identity() const { __builtin_trap() /* STUB: not implemented */; }

    // [Threadsafe] May be called from anywhere.
    ResultTp reset_all_agents() { __builtin_trap() /* STUB: not implemented */; }

    // Always called from the thread owning the agent.
    void commit_and_erase(Agent* agent) { __builtin_trap() /* STUB: not implemented */; }

    // Always called from the thread owning the agent
    void commit_and_clear(Agent* agent) { __builtin_trap() /* STUB: not implemented */; }

    // We need this function to be as fast as possible.
    Agent* get_or_create_tls_agent() { __builtin_trap() /* STUB: not implemented */; }

    // NOTE: `clear_all_agents()` is intentionally kept but no longer called
    // from `~AgentCombiner` (see the long comment in `~AgentCombiner`).
    //
    // Calling it from the destructor is unsafe: by the time the destructor
    // runs, agent weak_ptrs have already expired and `~Agent` will skip
    // `commit_and_erase`; a concurrent thread-exit can therefore free the
    // `ThreadBlock` (and the agents inside it) while we are still walking
    // `_agents` here, which is a heap-use-after-free.
    //
    // The body is left around (commented out) for reference / future use --
    // do NOT re-enable it from `~AgentCombiner`.
    //
    // void clear_all_agents() {
    //     butil::AutoLock guard(_lock);
    //     // Resetting agents is a must because the agent object may be
    //     // reused. Set element to be default-constructed so that if it's
    //     // non-pod, internal allocations should be released.
    //     for (butil::LinkNode<Agent>* node = _agents.head();
    //          node != _agents.end();) {
    //         node->value()->reset(ElementTp(), nullptr);
    //         butil::LinkNode<Agent>* const saved_next = node->next();
    //         node->RemoveFromList();
    //         node = saved_next;
    //     }
    // }

    const BinaryOp& op() const { __builtin_trap() /* STUB: not implemented */; }

    bool valid() const { __builtin_trap() /* STUB: not implemented */; }

private:
    AgentId                                     _id;
    BinaryOp                                    _op;
    mutable butil::Lock                          _lock;
    ResultTp                                    _global_result;
    ResultTp                                    _result_identity;
    ElementTp                                   _element_identity;
    butil::LinkedList<Agent>                     _agents;
};

}  // namespace detail
}  // namespace bvar

#endif  // BVAR_COMBINER_H
