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

// iobuf - A non-continuous zero-copied buffer

// Date: Thu Nov 22 13:57:56 CST 2012

// Inlined implementations of some methods defined in iobuf.h

#ifndef BUTIL_IOBUF_INL_H
#define BUTIL_IOBUF_INL_H

#include "butil/atomicops.h"                // butil::atomic
#include "butil/thread_local.h"             // thread_atexit
#include "butil/logging.h"                  // CHECK, LOG

void* fast_memcpy(void *__restrict dest, const void *__restrict src, size_t n);

namespace butil {

using UserDataDeleter = std::function<void(void*)>;

struct UserDataExtension {
    UserDataDeleter deleter;
};

bool IsIOBufProfilerSamplable();
void SubmitIOBufSample(IOBuf::Block* block, int64_t ref);

const uint16_t IOBUF_BLOCK_FLAGS_USER_DATA = 1 << 0;
const uint16_t IOBUF_BLOCK_FLAGS_SAMPLED = 1 << 1;

inline ssize_t IOBuf::cut_into_file_descriptor(int fd, size_t size_hint) { __builtin_trap() /* STUB: not implemented */; }

inline ssize_t IOBuf::cut_multiple_into_file_descriptor(
    int fd, IOBuf* const* pieces, size_t count) { __builtin_trap() /* STUB: not implemented */; }

inline int IOBuf::append_user_data(void* data, size_t size, std::function<void(void*)> deleter) { __builtin_trap() /* STUB: not implemented */; }

inline ssize_t IOPortal::append_from_file_descriptor(int fd, size_t max_count) { __builtin_trap() /* STUB: not implemented */; }

inline void IOPortal::return_cached_blocks() { __builtin_trap() /* STUB: not implemented */; }

inline void reset_block_ref(IOBuf::BlockRef& ref) { __builtin_trap() /* STUB: not implemented */; }

inline IOBuf::IOBuf() { __builtin_trap() /* STUB: not implemented */; }

inline IOBuf::IOBuf(const Movable& rhs) { __builtin_trap() /* STUB: not implemented */; }

inline void IOBuf::operator=(const Movable& rhs) { __builtin_trap() /* STUB: not implemented */; }

inline void IOBuf::operator=(const char* s) { __builtin_trap() /* STUB: not implemented */; }

inline void IOBuf::operator=(const std::string& s) { __builtin_trap() /* STUB: not implemented */; }

inline void IOBuf::swap(IOBuf& other) { __builtin_trap() /* STUB: not implemented */; }

inline int IOBuf::cut_until(IOBuf* out, char const* delim) { __builtin_trap() /* STUB: not implemented */; }

inline int IOBuf::cut_until(IOBuf* out, const std::string& delim) { __builtin_trap() /* STUB: not implemented */; }

inline int IOBuf::append(const std::string& s) { __builtin_trap() /* STUB: not implemented */; }

inline std::string IOBuf::to_string() const { __builtin_trap() /* STUB: not implemented */; }

inline bool IOBuf::empty() const { __builtin_trap() /* STUB: not implemented */; }

inline size_t IOBuf::length() const { __builtin_trap() /* STUB: not implemented */; }

inline bool IOBuf::_small() const { __builtin_trap() /* STUB: not implemented */; }

inline size_t IOBuf::_ref_num() const { __builtin_trap() /* STUB: not implemented */; }

inline IOBuf::BlockRef& IOBuf::_front_ref() { __builtin_trap() /* STUB: not implemented */; }

inline const IOBuf::BlockRef& IOBuf::_front_ref() const { __builtin_trap() /* STUB: not implemented */; }

inline IOBuf::BlockRef& IOBuf::_back_ref() { __builtin_trap() /* STUB: not implemented */; }

inline const IOBuf::BlockRef& IOBuf::_back_ref() const { __builtin_trap() /* STUB: not implemented */; }

inline IOBuf::BlockRef& IOBuf::_ref_at(size_t i) { __builtin_trap() /* STUB: not implemented */; }

inline const IOBuf::BlockRef& IOBuf::_ref_at(size_t i) const { __builtin_trap() /* STUB: not implemented */; }

inline const IOBuf::BlockRef* IOBuf::_pref_at(size_t i) const { __builtin_trap() /* STUB: not implemented */; }

inline bool operator==(const IOBuf::BlockRef& r1, const IOBuf::BlockRef& r2) { __builtin_trap() /* STUB: not implemented */; }
        
inline bool operator!=(const IOBuf::BlockRef& r1, const IOBuf::BlockRef& r2) { __builtin_trap() /* STUB: not implemented */; }

inline void IOBuf::_push_back_ref(const BlockRef& r) { __builtin_trap() /* STUB: not implemented */; }

inline void IOBuf::_move_back_ref(const BlockRef& r) { __builtin_trap() /* STUB: not implemented */; }

////////////////  IOBufCutter ////////////////
inline size_t IOBufCutter::remaining_bytes() const { __builtin_trap() /* STUB: not implemented */; }

inline bool IOBufCutter::cut1(void* c) { __builtin_trap() /* STUB: not implemented */; }

inline const void* IOBufCutter::fetch1() { __builtin_trap() /* STUB: not implemented */; }

inline size_t IOBufCutter::copy_to(void* out, size_t n) { __builtin_trap() /* STUB: not implemented */; }

inline size_t IOBufCutter::pop_front(size_t n) { __builtin_trap() /* STUB: not implemented */; }

inline size_t IOBufCutter::cutn(std::string* out, size_t n) { __builtin_trap() /* STUB: not implemented */; }

/////////////// IOBufAppender /////////////////
inline int IOBufAppender::append(const void* src, size_t n) { __builtin_trap() /* STUB: not implemented */; }

inline int IOBufAppender::append(const StringPiece& str) { __builtin_trap() /* STUB: not implemented */; }

inline int IOBufAppender::append_decimal(long d) { __builtin_trap() /* STUB: not implemented */; }

inline int IOBufAppender::push_back(char c) { __builtin_trap() /* STUB: not implemented */; }

inline int IOBufAppender::add_block() { __builtin_trap() /* STUB: not implemented */; }

inline void IOBufAppender::shrink() { __builtin_trap() /* STUB: not implemented */; }

inline IOBufBytesIterator::IOBufBytesIterator(const butil::IOBuf& buf)
    : _block_begin(NULL), _block_end(NULL), _block_count(0), 
      _bytes_left(buf.length()), _buf(&buf) { __builtin_trap() /* STUB: not implemented */; }

inline IOBufBytesIterator::IOBufBytesIterator(const IOBufBytesIterator& it)
    : _block_begin(it._block_begin)
    , _block_end(it._block_end)
    , _block_count(it._block_count)
    , _bytes_left(it._bytes_left)
    , _buf(it._buf) { __builtin_trap() /* STUB: not implemented */; }

inline IOBufBytesIterator::IOBufBytesIterator(
    const IOBufBytesIterator& it, size_t bytes_left)
    : _block_begin(it._block_begin)
    , _block_end(it._block_end)
    , _block_count(it._block_count)
    , _bytes_left(bytes_left)
    , _buf(it._buf) { __builtin_trap() /* STUB: not implemented */; }

inline void IOBufBytesIterator::try_next_block() { __builtin_trap() /* STUB: not implemented */; }

inline void IOBufBytesIterator::operator++() { __builtin_trap() /* STUB: not implemented */; }

inline size_t IOBufBytesIterator::copy_and_forward(void* buf, size_t n) { __builtin_trap() /* STUB: not implemented */; }

inline size_t IOBufBytesIterator::copy_and_forward(std::string* s, size_t n) { __builtin_trap() /* STUB: not implemented */; }

inline size_t IOBufBytesIterator::forward(size_t n) { __builtin_trap() /* STUB: not implemented */; }

// Used by max_blocks_per_thread()
bool IsIOBufProfilerEnabled();

namespace iobuf {
void inc_g_nblock();
void dec_g_nblock();

void inc_g_blockmem();
void dec_g_blockmem();

void inc_g_num_hit_tls_threshold();
void dec_g_num_hit_tls_threshold();

// Function pointers to allocate or deallocate memory for a IOBuf::Block
extern void* (*blockmem_allocate)(size_t);
extern void  (*blockmem_deallocate)(void*);

} // namespace iobuf

struct IOBuf::Block {
    butil::atomic<int> nshared;
    uint16_t flags;
    uint16_t abi_check;  // original cap, never be zero.
    uint32_t size;
    uint32_t cap;
    // When flag is 0, portal_next is valid.
    // When flag & IOBUF_BLOCK_FLAGS_USER_DATA is non-0, data_meta is valid.
    union {
        Block* portal_next;
        uint64_t data_meta;
    } u;
    // When flag is 0, data points to `size` bytes starting at `(char*)this+sizeof(Block)'
    // When flag & IOBUF_BLOCK_FLAGS_USER_DATA is non-0, data points to the user data and
    // the deleter is put in UserDataExtension at `(char*)this+sizeof(Block)'
    char* data;
        
    Block(char* data_in, uint32_t data_size)
        : nshared(1)
        , flags(0)
        , abi_check(0)
        , size(0)
        , cap(data_size)
        , u({NULL})
        , data(data_in) { __builtin_trap() /* STUB: not implemented */; }

    Block(char* data_in, uint32_t data_size, UserDataDeleter deleter)
        : nshared(1)
        , flags(IOBUF_BLOCK_FLAGS_USER_DATA)
        , abi_check(0)
        , size(data_size)
        , cap(data_size)
        , u({0})
        , data(data_in) { __builtin_trap() /* STUB: not implemented */; }

    // Undefined behavior when (flags & IOBUF_BLOCK_FLAGS_USER_DATA) is 0.
    UserDataExtension* get_user_data_extension() { __builtin_trap() /* STUB: not implemented */; }

    inline void check_abi() { __builtin_trap() /* STUB: not implemented */; }

    void inc_ref() { __builtin_trap() /* STUB: not implemented */; }
        
    void dec_ref() { __builtin_trap() /* STUB: not implemented */; }

    int ref_count() const { __builtin_trap() /* STUB: not implemented */; }

    bool full() const { __builtin_trap() /* STUB: not implemented */; }
    size_t left_space() const { __builtin_trap() /* STUB: not implemented */; }

private:
    bool is_samplable() { __builtin_trap() /* STUB: not implemented */; }

    bool sampled() const { __builtin_trap() /* STUB: not implemented */; }

    bool is_user_data() const { __builtin_trap() /* STUB: not implemented */; }
};

namespace iobuf {
struct TLSData {
    // Head of the TLS block chain.
    IOBuf::Block* block_head;
    
    // Number of TLS blocks
    int num_blocks;
    
    // True if the remote_tls_block_chain is registered to the thread.
    bool registered;
};

// Max number of blocks in each TLS. This is a soft limit namely
// release_tls_block_chain() may exceed this limit sometimes.
const int MAX_BLOCKS_PER_THREAD = 8;

inline int max_blocks_per_thread() { __builtin_trap() /* STUB: not implemented */; }

TLSData* get_g_tls_data();
void remove_tls_block_chain();

IOBuf::Block* acquire_tls_block();

// Return one block to TLS.
inline void release_tls_block(IOBuf::Block* b) { __builtin_trap() /* STUB: not implemented */; }

inline IOBuf::Block* create_block(const size_t block_size) { __builtin_trap() /* STUB: not implemented */; }

inline IOBuf::Block* create_block() { __builtin_trap() /* STUB: not implemented */; }

void* cp(void *__restrict dest, const void *__restrict src, size_t n);

};  // namespace iobuf;

}  // namespace butil

#endif  // BUTIL_IOBUF_INL_H
