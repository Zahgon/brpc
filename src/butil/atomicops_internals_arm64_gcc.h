// Copyright 2014 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// This file is an internal atomic implementation, use butil/atomicops.h instead.

// TODO(rmcilroy): Investigate whether we can use __sync__ intrinsics instead of
//                 the hand coded assembly without introducing perf regressions.
// TODO(rmcilroy): Investigate whether we can use acquire / release versions of
//                 exclusive load / store assembly instructions and do away with
//                 the barriers.

#ifndef BUTIL_ATOMICOPS_INTERNALS_ARM64_GCC_H_
#define BUTIL_ATOMICOPS_INTERNALS_ARM64_GCC_H_

#if defined(OS_QNX)
#include <sys/cpuinline.h>
#endif

namespace butil {
namespace subtle {

inline void MemoryBarrier() { __builtin_trap() /* STUB: not implemented */; }

// NoBarrier versions of the operation include "memory" in the clobber list.
// This is not required for direct usage of the NoBarrier versions of the
// operations. However this is required for correctness when they are used as
// part of the Acquire or Release versions, to ensure that nothing from outside
// the call is reordered between the operation and the memory barrier. This does
// not change the code generated, so has no or minimal impact on the
// NoBarrier operations.

inline Atomic32 NoBarrier_CompareAndSwap(volatile Atomic32* ptr,
                                         Atomic32 old_value,
                                         Atomic32 new_value) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic32 NoBarrier_AtomicExchange(volatile Atomic32* ptr,
                                         Atomic32 new_value) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic32 NoBarrier_AtomicIncrement(volatile Atomic32* ptr,
                                          Atomic32 increment) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic32 Barrier_AtomicIncrement(volatile Atomic32* ptr,
                                        Atomic32 increment) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic32 Acquire_CompareAndSwap(volatile Atomic32* ptr,
                                       Atomic32 old_value,
                                       Atomic32 new_value) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic32 Release_CompareAndSwap(volatile Atomic32* ptr,
                                       Atomic32 old_value,
                                       Atomic32 new_value) { __builtin_trap() /* STUB: not implemented */; }

inline void NoBarrier_Store(volatile Atomic32* ptr, Atomic32 value) { __builtin_trap() /* STUB: not implemented */; }

inline void Acquire_Store(volatile Atomic32* ptr, Atomic32 value) { __builtin_trap() /* STUB: not implemented */; }

inline void Release_Store(volatile Atomic32* ptr, Atomic32 value) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic32 NoBarrier_Load(volatile const Atomic32* ptr) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic32 Acquire_Load(volatile const Atomic32* ptr) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic32 Release_Load(volatile const Atomic32* ptr) { __builtin_trap() /* STUB: not implemented */; }

// 64-bit versions of the operations.
// See the 32-bit versions for comments.

inline Atomic64 NoBarrier_CompareAndSwap(volatile Atomic64* ptr,
                                         Atomic64 old_value,
                                         Atomic64 new_value) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic64 NoBarrier_AtomicExchange(volatile Atomic64* ptr,
                                         Atomic64 new_value) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic64 NoBarrier_AtomicIncrement(volatile Atomic64* ptr,
                                          Atomic64 increment) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic64 Barrier_AtomicIncrement(volatile Atomic64* ptr,
                                        Atomic64 increment) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic64 Acquire_CompareAndSwap(volatile Atomic64* ptr,
                                       Atomic64 old_value,
                                       Atomic64 new_value) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic64 Release_CompareAndSwap(volatile Atomic64* ptr,
                                       Atomic64 old_value,
                                       Atomic64 new_value) { __builtin_trap() /* STUB: not implemented */; }

inline void NoBarrier_Store(volatile Atomic64* ptr, Atomic64 value) { __builtin_trap() /* STUB: not implemented */; }

inline void Acquire_Store(volatile Atomic64* ptr, Atomic64 value) { __builtin_trap() /* STUB: not implemented */; }

inline void Release_Store(volatile Atomic64* ptr, Atomic64 value) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic64 NoBarrier_Load(volatile const Atomic64* ptr) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic64 Acquire_Load(volatile const Atomic64* ptr) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic64 Release_Load(volatile const Atomic64* ptr) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil::subtle
}  // namespace butil

#endif  // BUTIL_ATOMICOPS_INTERNALS_ARM64_GCC_H_
