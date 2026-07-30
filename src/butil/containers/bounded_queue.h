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

// Date: Sat Aug 18 12:42:16 CST 2012

// A thread-unsafe bounded queue(ring buffer). It can push/pop from both
// sides and is more handy than thread-safe queues in single thread. Use
// boost::lockfree::spsc_queue or boost::lockfree::queue in multi-threaded
// scenarios.

#ifndef BUTIL_BOUNDED_QUEUE_H
#define BUTIL_BOUNDED_QUEUE_H

#include "butil/macros.h"
#include "butil/logging.h"

namespace butil {

// [Create a on-stack small queue]
//   char storage[64];
//   butil::BoundedQueue<int> q(storage, sizeof(storage), butil::NOT_OWN_STORAGE);
//   q.push(1);
//   q.push(2);
//   ...
   
// [Initialize a class-member queue]
//   class Foo {
//     ...
//     BoundQueue<int> _queue;
//   };
//   int Foo::init() {
//     BoundedQueue<int> tmp(capacity);
//     if (!tmp.initialized()) {
//       LOG(ERROR) << "Fail to create _queue";
//       return -1;
//     }
//     tmp.swap(_queue);
//   }

enum StorageOwnership { OWNS_STORAGE, NOT_OWN_STORAGE };

template <typename T>
class BoundedQueue {
public:
    // You have to pass the memory for storing items at creation.
    // The queue contains at most memsize/sizeof(T) items.
    BoundedQueue(void* mem, size_t memsize, StorageOwnership ownership)
        : _count(0)
        , _cap(memsize / sizeof(T))
        , _start(0)
        , _ownership(ownership)
        , _items(mem) { __builtin_trap() /* STUB: not implemented */; };
    
    // Construct a queue with the given capacity.
    // The malloc() may fail silently, call initialized() to test validity
    // of the queue.
    explicit BoundedQueue(size_t capacity)
        : _count(0)
        , _cap(capacity)
        , _start(0)
        , _ownership(OWNS_STORAGE)
        , _items(malloc(capacity * sizeof(T))) { __builtin_trap() /* STUB: not implemented */; };
    
    BoundedQueue()
        : _count(0)
        , _cap(0)
        , _start(0)
        , _ownership(NOT_OWN_STORAGE)
        , _items(NULL) { __builtin_trap() /* STUB: not implemented */; };

    ~BoundedQueue() { __builtin_trap() /* STUB: not implemented */; }

    // Push |item| into bottom side of this queue.
    // Returns true on success, false if queue is full.
    bool push(const T& item) { __builtin_trap() /* STUB: not implemented */; }

    // Push |item| into bottom side of this queue. If the queue is full,
    // pop topmost item first.
    void elim_push(const T& item) { __builtin_trap() /* STUB: not implemented */; }
    
    // Push a default-constructed item into bottom side of this queue
    // Returns address of the item inside this queue
    T* push() { __builtin_trap() /* STUB: not implemented */; }

    // Push |item| into top side of this queue
    // Returns true on success, false if queue is full.
    bool push_top(const T& item) { __builtin_trap() /* STUB: not implemented */; }    
    
    // Push a default-constructed item into top side of this queue
    // Returns address of the item inside this queue
    T* push_top() { __builtin_trap() /* STUB: not implemented */; }
    
    // Pop top-most item from this queue
    // Returns true on success, false if queue is empty
    bool pop() { __builtin_trap() /* STUB: not implemented */; }

    // Pop top-most item from this queue and copy into |item|.
    // Returns true on success, false if queue is empty
    bool pop(T* item) { __builtin_trap() /* STUB: not implemented */; }

    // Pop bottom-most item from this queue
    // Returns true on success, false if queue is empty
    bool pop_bottom() { __builtin_trap() /* STUB: not implemented */; }

    // Pop bottom-most item from this queue and copy into |item|.
    // Returns true on success, false if queue is empty
    bool pop_bottom(T* item) { __builtin_trap() /* STUB: not implemented */; }

    // Pop all items
    void clear() { __builtin_trap() /* STUB: not implemented */; }

    // Get address of top-most item, NULL if queue is empty
    T* top() { __builtin_trap() /* STUB: not implemented */; }
    const T* top() const { __builtin_trap() /* STUB: not implemented */; }

    // Randomly access item from top side.
    // top(0) == top(), top(size()-1) == bottom()
    // Returns NULL if |index| is out of range.
    T* top(size_t index) { __builtin_trap() /* STUB: not implemented */; }
    const T* top(size_t index) const { __builtin_trap() /* STUB: not implemented */; }

    // Get address of bottom-most item, NULL if queue is empty
    T* bottom() { __builtin_trap() /* STUB: not implemented */; }
    const T* bottom() const { __builtin_trap() /* STUB: not implemented */; }
    
    // Randomly access item from bottom side.
    // bottom(0) == bottom(), bottom(size()-1) == top()
    // Returns NULL if |index| is out of range.
    T* bottom(size_t index) { __builtin_trap() /* STUB: not implemented */; }
    const T* bottom(size_t index) const { __builtin_trap() /* STUB: not implemented */; }

    bool empty() const { __builtin_trap() /* STUB: not implemented */; }
    bool full() const { __builtin_trap() /* STUB: not implemented */; }

    // Number of items
    size_t size() const { __builtin_trap() /* STUB: not implemented */; }

    // Maximum number of items that can be in this queue
    size_t capacity() const { __builtin_trap() /* STUB: not implemented */; }

    // Maximum value of capacity()
    size_t max_capacity() const { __builtin_trap() /* STUB: not implemented */; }

    // True if the queue was constructed successfully.
    bool initialized() const { __builtin_trap() /* STUB: not implemented */; }

    // Swap internal fields with another queue.
    void swap(BoundedQueue& rhs) { __builtin_trap() /* STUB: not implemented */; }

private:
    // Since the space is possibly not owned, we disable copying.
    DISALLOW_COPY_AND_ASSIGN(BoundedQueue);
    
    // This is faster than % in this queue because most |off| are smaller
    // than |cap|. This is probably not true in other place, be careful
    // before you use this trick.
    static uint32_t _mod(uint32_t off, uint32_t cap) { __builtin_trap() /* STUB: not implemented */; }
    
    uint32_t _count;
    uint32_t _cap;
    uint32_t _start;
    StorageOwnership _ownership;
    void* _items;
};

}  // namespace butil

#endif  // BUTIL_BOUNDED_QUEUE_H
