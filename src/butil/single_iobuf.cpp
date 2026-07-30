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

// SingleIOBuf - A continuous zero-copied buffer

#include "butil/logging.h"                  // CHECK, LOG
#include "butil/iobuf.h"
#include "butil/iobuf_inl.h"
#include "butil/single_iobuf.h"

namespace butil {

SingleIOBuf::SingleIOBuf()
    : _cur_block(NULL)
    , _block_size(0) { __builtin_trap() /* STUB: not implemented */; }

SingleIOBuf::SingleIOBuf(const IOBuf::BlockRef& ref) { __builtin_trap() /* STUB: not implemented */; }

SingleIOBuf::SingleIOBuf(const SingleIOBuf& other) { __builtin_trap() /* STUB: not implemented */; }

SingleIOBuf::~SingleIOBuf() { __builtin_trap() /* STUB: not implemented */; }

SingleIOBuf& SingleIOBuf::operator=(const SingleIOBuf& rhs) { __builtin_trap() /* STUB: not implemented */; }

void SingleIOBuf::swap(SingleIOBuf& other) { __builtin_trap() /* STUB: not implemented */; }

void* SingleIOBuf::allocate(uint32_t size) { __builtin_trap() /* STUB: not implemented */; }

void SingleIOBuf::deallocate(void* p) { __builtin_trap() /* STUB: not implemented */; }

IOBuf::Block* SingleIOBuf::alloc_block_by_size(uint32_t data_size) { __builtin_trap() /* STUB: not implemented */; }

void SingleIOBuf::memcpy_downward(void* old_p, uint32_t old_size,
                    void* new_p, uint32_t new_size,
                    uint32_t in_use_back, uint32_t in_use_front) { __builtin_trap() /* STUB: not implemented */; }

void* SingleIOBuf::reallocate_downward(uint32_t new_size, uint32_t in_use_back,
                                        uint32_t in_use_front) { __builtin_trap() /* STUB: not implemented */; }

const void* SingleIOBuf::get_begin() const { __builtin_trap() /* STUB: not implemented */; }

uint32_t SingleIOBuf::get_length() const { __builtin_trap() /* STUB: not implemented */; }

void SingleIOBuf::reset() { __builtin_trap() /* STUB: not implemented */; }

bool SingleIOBuf::assign(const IOBuf& buf, uint32_t msg_size) { __builtin_trap() /* STUB: not implemented */; }

void SingleIOBuf::append_to(IOBuf* buf) const { __builtin_trap() /* STUB: not implemented */; }

int SingleIOBuf::assign_user_data(void* data, size_t size, std::function<void(void*)> deleter) { __builtin_trap() /* STUB: not implemented */; }

void SingleIOBuf::target_block_inc_ref(void* b) { __builtin_trap() /* STUB: not implemented */; }

void SingleIOBuf::target_block_dec_ref(void* b) { __builtin_trap() /* STUB: not implemented */; }

} // namespace butil
