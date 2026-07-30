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


#ifndef BRPC_SPARSE_MINUTE_COUNTER_H
#define BRPC_SPARSE_MINUTE_COUNTER_H


#include "butil/containers/bounded_queue.h"

namespace brpc {

// An utility to add up per-second value into per-minute value.
// About "sparse":
//   This utility assumes that when a lot of instances exist, many of them do
//   not need to update every second. This is true for stats of connections.
//   When a lot of connections(>100K) connected to one server, most of them
//   are idle since the overall actitivities of all connections are limited
//   by throughput of the server. To make use of the fact, this utility stores
//   per-second values in a sparse array tagged with timestamps. The array
//   is resized on-demand to save memory.
template <typename T> class SparseMinuteCounter {
    struct Item {
        int64_t timestamp_ms;
        T value;
        Item() : timestamp_ms(0) { __builtin_trap() /* STUB: not implemented */; }
        Item(int64_t ts, const T& v) : timestamp_ms(ts), value(v) { __builtin_trap() /* STUB: not implemented */; }
    };
public:
    SparseMinuteCounter() : _q(NULL) { __builtin_trap() /* STUB: not implemented */; }
    ~SparseMinuteCounter() { __builtin_trap() /* STUB: not implemented */; }

    // Add `value' into this counter at timestamp `now_ms'
    // Returns true when old value is popped and set into *popped.
    bool Add(int64_t now_ms, const T& value, T* popped);
    
    // Try to pop value before one minute.
    // Returns true when old value is popped and set into *popped.
    bool TryPop(int64_t now_ms, T* popped);

private:
    DISALLOW_COPY_AND_ASSIGN(SparseMinuteCounter);
    typedef butil::BoundedQueue<Item> Q;
    static Q* CreateQueue(uint32_t cap);
    static void DestroyQueue(Q* q);
    void Resize();

    Q* _q;
    Item _first_item;
};

template <typename T>
bool SparseMinuteCounter<T>::Add(int64_t now_ms, const T& val, T* popped) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
typename SparseMinuteCounter<T>::Q*
SparseMinuteCounter<T>::CreateQueue(uint32_t cap) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
void SparseMinuteCounter<T>::DestroyQueue(Q* q) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
void SparseMinuteCounter<T>::Resize() { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
bool SparseMinuteCounter<T>::TryPop(int64_t now_ms, T* popped) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc


#endif  // BRPC_SPARSE_MINUTE_COUNTER_H
