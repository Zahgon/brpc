// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// This file is an internal atomic implementation, use butil/atomicops.h instead.

#ifndef BUTIL_ATOMICOPS_INTERNALS_ATOMICWORD_COMPAT_H_
#define BUTIL_ATOMICOPS_INTERNALS_ATOMICWORD_COMPAT_H_

// AtomicWord is a synonym for intptr_t, and Atomic32 is a synonym for int32_t,
// which in turn means int. On some LP32 platforms, intptr_t is an int, but
// on others, it's a long. When AtomicWord and Atomic32 are based on different
// fundamental types, their pointers are incompatible.
//
// This file defines function overloads to allow both AtomicWord and Atomic32
// data to be used with this interface.
//
// On LP64 platforms, AtomicWord and Atomic64 are both always long,
// so this problem doesn't occur.

#if !defined(ARCH_CPU_64_BITS)

namespace butil {
namespace subtle {

inline AtomicWord NoBarrier_CompareAndSwap(volatile AtomicWord* ptr,
                                           AtomicWord old_value,
                                           AtomicWord new_value) { __builtin_trap() /* STUB: not implemented */; }

inline AtomicWord NoBarrier_AtomicExchange(volatile AtomicWord* ptr,
                                           AtomicWord new_value) { __builtin_trap() /* STUB: not implemented */; }

inline AtomicWord NoBarrier_AtomicIncrement(volatile AtomicWord* ptr,
                                            AtomicWord increment) { __builtin_trap() /* STUB: not implemented */; }

inline AtomicWord Barrier_AtomicIncrement(volatile AtomicWord* ptr,
                                          AtomicWord increment) { __builtin_trap() /* STUB: not implemented */; }

inline AtomicWord Acquire_CompareAndSwap(volatile AtomicWord* ptr,
                                         AtomicWord old_value,
                                         AtomicWord new_value) { __builtin_trap() /* STUB: not implemented */; }

inline AtomicWord Release_CompareAndSwap(volatile AtomicWord* ptr,
                                         AtomicWord old_value,
                                         AtomicWord new_value) { __builtin_trap() /* STUB: not implemented */; }

inline void NoBarrier_Store(volatile AtomicWord *ptr, AtomicWord value) { __builtin_trap() /* STUB: not implemented */; }

inline void Acquire_Store(volatile AtomicWord* ptr, AtomicWord value) { __builtin_trap() /* STUB: not implemented */; }

inline void Release_Store(volatile AtomicWord* ptr, AtomicWord value) { __builtin_trap() /* STUB: not implemented */; }

inline AtomicWord NoBarrier_Load(volatile const AtomicWord *ptr) { __builtin_trap() /* STUB: not implemented */; }

inline AtomicWord Acquire_Load(volatile const AtomicWord* ptr) { __builtin_trap() /* STUB: not implemented */; }

inline AtomicWord Release_Load(volatile const AtomicWord* ptr) { __builtin_trap() /* STUB: not implemented */; }

}   // namespace butil::subtle
}   // namespace butil

#endif  // !defined(ARCH_CPU_64_BITS)

#endif  // BUTIL_ATOMICOPS_INTERNALS_ATOMICWORD_COMPAT_H_
