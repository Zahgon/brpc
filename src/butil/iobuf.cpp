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

#include "butil/ssl_compat.h"               // BIO_fd_non_fatal_error
#include <openssl/err.h>
#include <openssl/ssl.h>                   // SSL_*
#ifdef USE_MESALINK
#include <mesalink/openssl/ssl.h>
#include <mesalink/openssl/err.h>
#endif
#include <sys/syscall.h>                   // syscall
#include <fcntl.h>                         // O_RDONLY
#include <errno.h>                         // errno
#include <limits.h>                        // CHAR_BIT
#include <algorithm>                       // std::min
#include <limits>                          // std::numeric_limits
#include <stdexcept>                       // std::invalid_argument
#include <gflags/gflags.h>                 // gflags
#include "butil/build_config.h"             // ARCH_CPU_X86_64
#include "butil/atomicops.h"                // butil::atomic
#include "butil/thread_local.h"             // thread_atexit
#include "butil/macros.h"                   // BAIDU_CASSERT
#include "butil/logging.h"                  // CHECK, LOG
#include "butil/fd_guard.h"                 // butil::fd_guard
#include "butil/iobuf.h"
#include "butil/iobuf_profiler.h"

namespace butil {
static size_t default_block_size = 8192;

size_t GetDefaultBlockSize() { __builtin_trap() /* STUB: not implemented */; }

// This is not thread safe
void SetDefaultBlockSize(size_t block_size) { __builtin_trap() /* STUB: not implemented */; }

namespace iobuf {

DEFINE_int32(iobuf_aligned_buf_block_size, 0, "iobuf aligned buf block size");

typedef ssize_t (*iov_function)(int fd, const struct iovec *vector,
                                   int count, off_t offset);

// Userpsace preadv
static ssize_t user_preadv(int fd, const struct iovec *vector, 
                           int count, off_t offset) { __builtin_trap() /* STUB: not implemented */; }

static ssize_t user_pwritev(int fd, const struct iovec* vector,
                            int count, off_t offset) { __builtin_trap() /* STUB: not implemented */; }

#if ARCH_CPU_X86_64

#ifndef SYS_preadv
#define SYS_preadv 295
#endif  // SYS_preadv

#ifndef SYS_pwritev
#define SYS_pwritev 296
#endif // SYS_pwritev

// SYS_preadv/SYS_pwritev is available since Linux 2.6.30
static ssize_t sys_preadv(int fd, const struct iovec *vector, 
                          int count, off_t offset) { __builtin_trap() /* STUB: not implemented */; }

static ssize_t sys_pwritev(int fd, const struct iovec *vector, 
                           int count, off_t offset) { __builtin_trap() /* STUB: not implemented */; }

inline iov_function get_preadv_func() { __builtin_trap() /* STUB: not implemented */; }

inline iov_function get_pwritev_func() { __builtin_trap() /* STUB: not implemented */; }

#else   // ARCH_CPU_X86_64

inline iov_function get_preadv_func() { __builtin_trap() /* STUB: not implemented */; }

inline iov_function get_pwritev_func() { __builtin_trap() /* STUB: not implemented */; }

#endif  // ARCH_CPU_X86_64

#if defined(__riscv) && defined(__riscv_vector) && __has_include(<riscv_vector.h>)
#include <riscv_vector.h>

// RVV-optimized memory copy using VL-agnostic intrinsics.
// Uses largest available LMUL (e8m8) for maximum vector width.
// Falls back to memcpy for small copies (< 64 bytes).
static inline void* cp_rvv(void* __restrict dest, const void* __restrict src,
                           size_t n) { __builtin_trap() /* STUB: not implemented */; }
#define HAS_RVV_CP
#endif

void* cp(void *__restrict dest, const void *__restrict src, size_t n) { __builtin_trap() /* STUB: not implemented */; }

// Function pointers to allocate or deallocate memory for a IOBuf::Block
void* (*blockmem_allocate)(size_t) = ::malloc;
void  (*blockmem_deallocate)(void*) = ::free;

void remove_tls_block_chain();

// Use default function pointers
void reset_blockmem_allocate_and_deallocate() { __builtin_trap() /* STUB: not implemented */; }

butil::static_atomic<size_t> g_nblock = BUTIL_STATIC_ATOMIC_INIT(0);
butil::static_atomic<size_t> g_blockmem = BUTIL_STATIC_ATOMIC_INIT(0);
butil::static_atomic<size_t> g_newbigview = BUTIL_STATIC_ATOMIC_INIT(0);

void inc_g_nblock() { __builtin_trap() /* STUB: not implemented */; }
void dec_g_nblock() { __builtin_trap() /* STUB: not implemented */; }

void inc_g_blockmem() { __builtin_trap() /* STUB: not implemented */; }
void dec_g_blockmem() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace iobuf

size_t IOBuf::block_count() { __builtin_trap() /* STUB: not implemented */; }

size_t IOBuf::block_memory() { __builtin_trap() /* STUB: not implemented */; }

size_t IOBuf::new_bigview_count() { __builtin_trap() /* STUB: not implemented */; }

namespace iobuf {

// for unit test
int block_shared_count(IOBuf::Block const* b) { __builtin_trap() /* STUB: not implemented */; }

IOBuf::Block* get_portal_next(IOBuf::Block const* b) { __builtin_trap() /* STUB: not implemented */; }

uint32_t block_cap(IOBuf::Block const* b) { __builtin_trap() /* STUB: not implemented */; }

uint32_t block_size(IOBuf::Block const* b) { __builtin_trap() /* STUB: not implemented */; }

inline IOBuf::Block* create_block_aligned(size_t block_size, size_t alignment) { __builtin_trap() /* STUB: not implemented */; }

// === Share TLS blocks between appending operations ===

static __thread TLSData g_tls_data = { NULL, 0, false };

// Used in release_tls_block()
TLSData* get_g_tls_data() { __builtin_trap() /* STUB: not implemented */; }
// Used in UT
IOBuf::Block* get_tls_block_head() { __builtin_trap() /* STUB: not implemented */; }
int get_tls_block_count() { __builtin_trap() /* STUB: not implemented */; }

// Number of blocks that can't be returned to TLS which has too many block
// already. This counter should be 0 in most scenarios, otherwise performance
// of appending functions in IOPortal may be lowered.
static butil::static_atomic<size_t> g_num_hit_tls_threshold = BUTIL_STATIC_ATOMIC_INIT(0);

void inc_g_num_hit_tls_threshold() { __builtin_trap() /* STUB: not implemented */; }

void dec_g_num_hit_tls_threshold() { __builtin_trap() /* STUB: not implemented */; }

// Called in UT.
void remove_tls_block_chain() { __builtin_trap() /* STUB: not implemented */; }

// Get a (non-full) block from TLS.
// Notice that the block is not removed from TLS.
IOBuf::Block* share_tls_block() { __builtin_trap() /* STUB: not implemented */; }

// Return chained blocks to TLS.
// NOTE: b MUST be non-NULL and all blocks linked SHOULD not be full.
void release_tls_block_chain(IOBuf::Block* b) { __builtin_trap() /* STUB: not implemented */; }

// Get and remove one (non-full) block from TLS. If TLS is empty, create one.
IOBuf::Block* acquire_tls_block() { __builtin_trap() /* STUB: not implemented */; }

inline IOBuf::BlockRef* acquire_blockref_array(size_t cap) { __builtin_trap() /* STUB: not implemented */; }

inline IOBuf::BlockRef* acquire_blockref_array() { __builtin_trap() /* STUB: not implemented */; }

inline void release_blockref_array(IOBuf::BlockRef* refs, size_t cap) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace iobuf

size_t IOBuf::block_count_hit_tls_threshold() { __builtin_trap() /* STUB: not implemented */; }

BAIDU_CASSERT(sizeof(IOBuf::SmallView) == sizeof(IOBuf::BigView),
              sizeof_small_and_big_view_should_equal);

const IOBuf::Area IOBuf::INVALID_AREA;

IOBuf::IOBuf(const IOBuf& rhs) { __builtin_trap() /* STUB: not implemented */; }

void IOBuf::operator=(const IOBuf& rhs) { __builtin_trap() /* STUB: not implemented */; }

template <bool MOVE>
void IOBuf::_push_or_move_back_ref_to_smallview(const BlockRef& r) { __builtin_trap() /* STUB: not implemented */; }
// Explicitly initialize templates.
template void IOBuf::_push_or_move_back_ref_to_smallview<true>(const BlockRef&);
template void IOBuf::_push_or_move_back_ref_to_smallview<false>(const BlockRef&);

template <bool MOVE>
void IOBuf::_push_or_move_back_ref_to_bigview(const BlockRef& r) { __builtin_trap() /* STUB: not implemented */; }
// Explicitly initialize templates.
template void IOBuf::_push_or_move_back_ref_to_bigview<true>(const BlockRef&);
template void IOBuf::_push_or_move_back_ref_to_bigview<false>(const BlockRef&);

template <bool MOVEOUT>
int IOBuf::_pop_or_moveout_front_ref() { __builtin_trap() /* STUB: not implemented */; }
// Explicitly initialize templates.
template int IOBuf::_pop_or_moveout_front_ref<true>();
template int IOBuf::_pop_or_moveout_front_ref<false>();

int IOBuf::_pop_back_ref() { __builtin_trap() /* STUB: not implemented */; }

void IOBuf::clear() { __builtin_trap() /* STUB: not implemented */; }

size_t IOBuf::pop_front(size_t n) { __builtin_trap() /* STUB: not implemented */; }

bool IOBuf::cut1(void* c) { __builtin_trap() /* STUB: not implemented */; }

size_t IOBuf::pop_back(size_t n) { __builtin_trap() /* STUB: not implemented */; }

size_t IOBuf::cutn(IOBuf* out, size_t n) { __builtin_trap() /* STUB: not implemented */; }

size_t IOBuf::cutn(void* out, size_t n) { __builtin_trap() /* STUB: not implemented */; }

size_t IOBuf::cutn(std::string* out, size_t n) { __builtin_trap() /* STUB: not implemented */; }

int IOBuf::_cut_by_char(IOBuf* out, char d) { __builtin_trap() /* STUB: not implemented */; }

int IOBuf::_cut_by_delim(IOBuf* out, char const* dbegin, size_t ndelim) { __builtin_trap() /* STUB: not implemented */; }

// Since cut_into_file_descriptor() allocates iovec on stack, IOV_MAX=1024
// is too large(in the worst case) for bthreads with small stacks.
static const size_t IOBUF_IOV_MAX = 256;

ssize_t IOBuf::pcut_into_file_descriptor(int fd, off_t offset, size_t size_hint) { __builtin_trap() /* STUB: not implemented */; }

ssize_t IOBuf::cut_into_writer(IWriter* writer, size_t size_hint) { __builtin_trap() /* STUB: not implemented */; }

ssize_t IOBuf::cut_into_SSL_channel(SSL* ssl, int* ssl_error) { __builtin_trap() /* STUB: not implemented */; }

ssize_t IOBuf::cut_multiple_into_SSL_channel(SSL* ssl, IOBuf* const* pieces,
                                             size_t count, int* ssl_error) { __builtin_trap() /* STUB: not implemented */; }

ssize_t IOBuf::pcut_multiple_into_file_descriptor(
    int fd, off_t offset, IOBuf* const* pieces, size_t count) { __builtin_trap() /* STUB: not implemented */; }

ssize_t IOBuf::cut_multiple_into_writer(
        IWriter* writer, IOBuf* const* pieces, size_t count) { __builtin_trap() /* STUB: not implemented */; }


void IOBuf::append(const IOBuf& other) { __builtin_trap() /* STUB: not implemented */; }

void IOBuf::append(const Movable& movable_other) { __builtin_trap() /* STUB: not implemented */; }

int IOBuf::push_back(char c) { __builtin_trap() /* STUB: not implemented */; }

int IOBuf::append(char const* s) { __builtin_trap() /* STUB: not implemented */; }

int IOBuf::append(void const* data, size_t count) { __builtin_trap() /* STUB: not implemented */; }

int IOBuf::appendv(const const_iovec* vec, size_t n) { __builtin_trap() /* STUB: not implemented */; }

int IOBuf::append_user_data_with_meta(void* data,
                                      size_t size,
                                      std::function<void(void*)> deleter,
                                      uint64_t meta) { __builtin_trap() /* STUB: not implemented */; }

uint64_t IOBuf::get_first_data_meta() { __builtin_trap() /* STUB: not implemented */; }

int IOBuf::resize(size_t n, char c) { __builtin_trap() /* STUB: not implemented */; }

// NOTE: We don't use C++ bitwise fields which make copying slower.
static const int REF_INDEX_BITS = 19;
static const int REF_OFFSET_BITS = 15;
static const int AREA_SIZE_BITS = 30;
static const uint32_t MAX_REF_INDEX = (((uint32_t)1) << REF_INDEX_BITS) - 1;
static const uint32_t MAX_REF_OFFSET = (((uint32_t)1) << REF_OFFSET_BITS) - 1;
static const uint32_t MAX_AREA_SIZE = (((uint32_t)1) << AREA_SIZE_BITS) - 1;

inline IOBuf::Area make_area(uint32_t ref_index, uint32_t ref_offset,
                             uint32_t size) { __builtin_trap() /* STUB: not implemented */; }
inline uint32_t get_area_ref_index(IOBuf::Area c) { __builtin_trap() /* STUB: not implemented */; }
inline uint32_t get_area_ref_offset(IOBuf::Area c) { __builtin_trap() /* STUB: not implemented */; }
inline uint32_t get_area_size(IOBuf::Area c) { __builtin_trap() /* STUB: not implemented */; }

IOBuf::Area IOBuf::reserve(size_t count) { __builtin_trap() /* STUB: not implemented */; }

int IOBuf::unsafe_assign(Area area, const void* data) { __builtin_trap() /* STUB: not implemented */; }

size_t IOBuf::append_to(IOBuf* buf, size_t n, size_t pos) const { __builtin_trap() /* STUB: not implemented */; }

size_t IOBuf::copy_to(void* d, size_t n, size_t pos) const { __builtin_trap() /* STUB: not implemented */; }

size_t IOBuf::copy_to(std::string* s, size_t n, size_t pos) const { __builtin_trap() /* STUB: not implemented */; }

size_t IOBuf::append_to(std::string* s, size_t n, size_t pos) const { __builtin_trap() /* STUB: not implemented */; }


size_t IOBuf::copy_to_cstr(char* s, size_t n, size_t pos) const { __builtin_trap() /* STUB: not implemented */; }

void const* IOBuf::fetch(void* d, size_t n) const { __builtin_trap() /* STUB: not implemented */; }

const void* IOBuf::fetch1() const { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const IOBuf& buf) { __builtin_trap() /* STUB: not implemented */; }

bool IOBuf::equals(const butil::StringPiece& s) const { __builtin_trap() /* STUB: not implemented */; }

StringPiece IOBuf::backing_block(size_t i) const { __builtin_trap() /* STUB: not implemented */; }

bool IOBuf::equals(const butil::IOBuf& other) const { __builtin_trap() /* STUB: not implemented */; }

////////////////////////////// IOPortal //////////////////
IOPortal::~IOPortal() { __builtin_trap() /* STUB: not implemented */; }

IOPortal& IOPortal::operator=(const IOPortal& rhs) { __builtin_trap() /* STUB: not implemented */; }

void IOPortal::clear() { __builtin_trap() /* STUB: not implemented */; }

const int MAX_APPEND_IOVEC = 64;

ssize_t IOPortal::pappend_from_file_descriptor(
    int fd, off_t offset, size_t max_count) { __builtin_trap() /* STUB: not implemented */; }

ssize_t IOPortal::append_from_reader(IReader* reader, size_t max_count) { __builtin_trap() /* STUB: not implemented */; }


ssize_t IOPortal::append_from_SSL_channel(
    SSL* ssl, int* ssl_error, size_t max_count) { __builtin_trap() /* STUB: not implemented */; }

void IOPortal::return_cached_blocks_impl(Block* b) { __builtin_trap() /* STUB: not implemented */; }

IOBuf::Area IOReserveAlignedBuf::reserve(size_t count) { __builtin_trap() /* STUB: not implemented */; }

//////////////// IOBufCutter ////////////////

IOBufCutter::IOBufCutter(butil::IOBuf* buf)
    : _data(NULL)
    , _data_end(NULL)
    , _block(NULL)
    , _buf(buf) { __builtin_trap() /* STUB: not implemented */; }

IOBufCutter::~IOBufCutter() { __builtin_trap() /* STUB: not implemented */; }
bool IOBufCutter::load_next_ref() { __builtin_trap() /* STUB: not implemented */; }

size_t IOBufCutter::slower_copy_to(void* dst, size_t n) { __builtin_trap() /* STUB: not implemented */; }

size_t IOBufCutter::cutn(butil::IOBuf* out, size_t n) { __builtin_trap() /* STUB: not implemented */; }

size_t IOBufCutter::cutn(void* out, size_t n) { __builtin_trap() /* STUB: not implemented */; }

IOBufAsZeroCopyInputStream::IOBufAsZeroCopyInputStream(const IOBuf& buf)
    : _ref_index(0)
    , _add_offset(0)
    , _byte_count(0)
    , _buf(&buf) { __builtin_trap() /* STUB: not implemented */; }

bool IOBufAsZeroCopyInputStream::Next(const void** data, int* size) { __builtin_trap() /* STUB: not implemented */; }

void IOBufAsZeroCopyInputStream::BackUp(int count) { __builtin_trap() /* STUB: not implemented */; }

// Skips `count` number of bytes.
// Returns true on success, or false if some input error occurred, or `count`
// exceeds the end of the stream. This function may skip up to `count - 1`
// bytes in case of failure.
//
// Preconditions:
// * `count` is non-negative.
//
bool IOBufAsZeroCopyInputStream::Skip(int count) { __builtin_trap() /* STUB: not implemented */; }

int64_t IOBufAsZeroCopyInputStream::ByteCount() const { __builtin_trap() /* STUB: not implemented */; }

IOBufAsZeroCopyOutputStream::IOBufAsZeroCopyOutputStream(IOBuf* buf)
    : _buf(buf), _block_size(0), _cur_block(NULL), _byte_count(0) { __builtin_trap() /* STUB: not implemented */; }

IOBufAsZeroCopyOutputStream::IOBufAsZeroCopyOutputStream(
    IOBuf *buf, uint32_t block_size)
    : _buf(buf)
    , _block_size(block_size)
    , _cur_block(NULL)
    , _byte_count(0) { __builtin_trap() /* STUB: not implemented */; }

IOBufAsZeroCopyOutputStream::~IOBufAsZeroCopyOutputStream() { __builtin_trap() /* STUB: not implemented */; }

bool IOBufAsZeroCopyOutputStream::Next(void** data, int* size) { __builtin_trap() /* STUB: not implemented */; }

void IOBufAsZeroCopyOutputStream::BackUp(int count) { __builtin_trap() /* STUB: not implemented */; }

int64_t IOBufAsZeroCopyOutputStream::ByteCount() const { __builtin_trap() /* STUB: not implemented */; }

void IOBufAsZeroCopyOutputStream::_release_block() { __builtin_trap() /* STUB: not implemented */; }

std::streambuf::int_type IOBufAsInputStreamBuf::underflow() { __builtin_trap() /* STUB: not implemented */; }

std::streamsize IOBufAsInputStreamBuf::xsgetn(char* s, std::streamsize n) { __builtin_trap() /* STUB: not implemented */; }

std::streamsize IOBufAsInputStreamBuf::showmanyc() { __builtin_trap() /* STUB: not implemented */; }

IOBufAsOutputStreamBuf::~IOBufAsOutputStreamBuf() { __builtin_trap() /* STUB: not implemented */; }

void IOBufAsOutputStreamBuf::shrink() { __builtin_trap() /* STUB: not implemented */; }

std::streambuf::int_type IOBufAsOutputStreamBuf::overflow(int_type ch) { __builtin_trap() /* STUB: not implemented */; }

std::streamsize IOBufAsOutputStreamBuf::xsputn(
        const char* s, std::streamsize n) { __builtin_trap() /* STUB: not implemented */; }

int IOBufAsOutputStreamBuf::sync() { __builtin_trap() /* STUB: not implemented */; }

bool IOBufAsOutputStreamBuf::refresh_put_area() { __builtin_trap() /* STUB: not implemented */; }

IOBufAsSnappySink::IOBufAsSnappySink(butil::IOBuf& buf)
    : _cur_buf(NULL), _cur_len(0), _buf(&buf), _buf_stream(&buf) { __builtin_trap() /* STUB: not implemented */; }

void IOBufAsSnappySink::Append(const char* bytes, size_t n) { __builtin_trap() /* STUB: not implemented */; }

char* IOBufAsSnappySink::GetAppendBuffer(size_t length, char* scratch) { __builtin_trap() /* STUB: not implemented */; }

size_t IOBufAsSnappySource::Available() const { __builtin_trap() /* STUB: not implemented */; }

void IOBufAsSnappySource::Skip(size_t n) { __builtin_trap() /* STUB: not implemented */; }

const char* IOBufAsSnappySource::Peek(size_t* len) { __builtin_trap() /* STUB: not implemented */; }

IOBufAppender::IOBufAppender()
    : _data(NULL)
    , _data_end(NULL)
    , _zc_stream(&_buf) { __builtin_trap() /* STUB: not implemented */; }

size_t IOBufBytesIterator::append_and_forward(butil::IOBuf* buf, size_t n) { __builtin_trap() /* STUB: not implemented */; }

bool IOBufBytesIterator::forward_one_block(const void** data, size_t* size) { __builtin_trap() /* STUB: not implemented */; }

} // namespace butil

void* fast_memcpy(void *__restrict dest, const void *__restrict src, size_t n) { __builtin_trap() /* STUB: not implemented */; } // namespace butil
