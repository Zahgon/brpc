// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// This header defines cross-platform ByteSwap() implementations for 16, 32 and
// 64-bit values, and NetToHostXX() / HostToNextXX() functions equivalent to
// the traditional ntohX() and htonX() functions.
// Use the functions defined here rather than using the platform-specific
// functions directly.

#ifndef BUTIL_SYS_BYTEORDER_H_
#define BUTIL_SYS_BYTEORDER_H_

#include "butil/basictypes.h"
#include "butil/build_config.h"

#if defined(OS_WIN)
#include <winsock2.h>
#else
#include <arpa/inet.h>
#endif

#if defined(COMPILER_MSVC)
#include <stdlib.h> // for _byteswap_*
#elif defined(OS_MACOSX)
// Mac OS X / Darwin features
#include <libkern/OSByteOrder.h> // for OSSwapInt*
#elif defined(OS_LINUX)
#include <byteswap.h> // for bswap_*
#endif

namespace butil {

#if defined(COMPILER_MSVC)
inline uint16_t ByteSwap(uint16_t x) { __builtin_trap() /* STUB: not implemented */; }
inline uint32_t ByteSwap(uint32_t x) { __builtin_trap() /* STUB: not implemented */; }
inline uint64_t ByteSwap(uint64_t x) { __builtin_trap() /* STUB: not implemented */; }

#elif defined(OS_MACOSX)
inline uint16_t ByteSwap(uint16_t x) { __builtin_trap() /* STUB: not implemented */; }
inline uint32_t ByteSwap(uint32_t x) { __builtin_trap() /* STUB: not implemented */; }
inline uint64_t ByteSwap(uint64_t x) { __builtin_trap() /* STUB: not implemented */; }

#elif defined(OS_LINUX)
inline uint16_t ByteSwap(uint16_t x) { __builtin_trap() /* STUB: not implemented */; }
inline uint32_t ByteSwap(uint32_t x) { __builtin_trap() /* STUB: not implemented */; }
inline uint64_t ByteSwap(uint64_t x) { __builtin_trap() /* STUB: not implemented */; }

#else
// Returns a value with all bytes in |x| swapped, i.e. reverses the endianness.
inline uint16_t ByteSwap(uint16_t x) { __builtin_trap() /* STUB: not implemented */; }

inline uint32_t ByteSwap(uint32_t x) { __builtin_trap() /* STUB: not implemented */; }

inline uint64_t ByteSwap(uint64_t x) { __builtin_trap() /* STUB: not implemented */; }
#endif

// Converts the bytes in |x| from host order (endianness) to little endian, and
// returns the result.
inline uint16_t ByteSwapToLE16(uint16_t x) { __builtin_trap() /* STUB: not implemented */; }
inline uint32_t ByteSwapToLE32(uint32_t x) { __builtin_trap() /* STUB: not implemented */; }
inline uint64_t ByteSwapToLE64(uint64_t x) { __builtin_trap() /* STUB: not implemented */; }

// Converts the bytes in |x| from network to host order (endianness), and
// returns the result.
inline uint16_t NetToHost16(uint16_t x) { __builtin_trap() /* STUB: not implemented */; }
inline uint32_t NetToHost32(uint32_t x) { __builtin_trap() /* STUB: not implemented */; }
inline uint64_t NetToHost64(uint64_t x) { __builtin_trap() /* STUB: not implemented */; }

// Converts the bytes in |x| from host to network order (endianness), and
// returns the result.
inline uint16_t HostToNet16(uint16_t x) { __builtin_trap() /* STUB: not implemented */; }
inline uint32_t HostToNet32(uint32_t x) { __builtin_trap() /* STUB: not implemented */; }
inline uint64_t HostToNet64(uint64_t x) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil

#endif  // BUTIL_SYS_BYTEORDER_H_
