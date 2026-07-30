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


#include "brpc/simple_data_pool.h"

namespace brpc {

SimpleDataPool::SimpleDataPool(const DataFactory* factory)
    : _capacity(0)
    , _size(0)
    , _ncreated(0)
    , _pool(NULL)
    , _factory(factory) { __builtin_trap() /* STUB: not implemented */; }

SimpleDataPool::~SimpleDataPool() { __builtin_trap() /* STUB: not implemented */; }

void SimpleDataPool::Reset(const DataFactory* factory) { __builtin_trap() /* STUB: not implemented */; }

void SimpleDataPool::Reserve(unsigned n) { __builtin_trap() /* STUB: not implemented */; }

void* SimpleDataPool::Borrow() { __builtin_trap() /* STUB: not implemented */; }

void SimpleDataPool::Return(void* data) { __builtin_trap() /* STUB: not implemented */; }

SimpleDataPool::Stat SimpleDataPool::stat() const { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc

