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

// Date: Fri Jun  5 18:25:40 CST 2015

#include <stdlib.h>
#include <algorithm>
#include "butil/arena.h"

namespace butil {

ArenaOptions::ArenaOptions()
    : initial_block_size(64)
    , max_block_size(8192)
{ __builtin_trap() /* STUB: not implemented */; }

Arena::Arena(const ArenaOptions& options)
    : _cur_block(NULL)
    , _isolated_blocks(NULL)
    , _block_size(options.initial_block_size)
    , _options(options) { __builtin_trap() /* STUB: not implemented */; }

Arena::~Arena() { __builtin_trap() /* STUB: not implemented */; }

void Arena::swap(Arena& other) { __builtin_trap() /* STUB: not implemented */; }

void Arena::clear() { __builtin_trap() /* STUB: not implemented */; }

void* Arena::allocate_new_block(size_t n) { __builtin_trap() /* STUB: not implemented */; }

void* Arena::allocate_in_other_blocks(size_t n) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
