// Copyright (c) 2023 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// This file is an internal atomic implementation, use butil/atomicops.h instead.

#ifndef BUTIL_ATOMICOPS_INTERNALS_LOONGARCH64_GCC_H_
#define BUTIL_ATOMICOPS_INTERNALS_LOONGARCH64_GCC_H_

#include "butil/atomicops.h"
#include "butil/atomicops_internals_loongarch64_gcc.h"

namespace butil {
namespace subtle {

// 32bit
inline Atomic32 NoBarrier_CompareAndSwap(volatile Atomic32* ptr,
                                         Atomic32 old_value,
                                         Atomic32 new_value) { __builtin_trap() /* STUB: not implemented */; }

// Atomically store new_value into *ptr, returning the previous value held in
// *ptr.  This routine implies no memory barriers.
inline Atomic32 NoBarrier_AtomicExchange(volatile Atomic32* ptr,
                                         Atomic32 new_value) { __builtin_trap() /* STUB: not implemented */; }

// Atomically increment *ptr by "increment".  Returns the new value of
// *ptr with the increment applied.  This routine implies no memory barriers.
inline Atomic32 NoBarrier_AtomicIncrement(volatile Atomic32* ptr,
                                          Atomic32 increment) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic32 Barrier_AtomicIncrement(volatile Atomic32* ptr,
                                        Atomic32 increment) { __builtin_trap() /* STUB: not implemented */; }

// "Acquire" operations
// ensure that no later memory access can be reordered ahead of the operation.
// "Release" operations ensure that no previous memory access can be reordered
// after the operation.  "Barrier" operations have both "Acquire" and "Release"
// semantics.   A MemoryBarrier() has "Barrier" semantics, but does no memory
// access.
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

// 64bit
inline Atomic64 NoBarrier_CompareAndSwap(volatile Atomic64* ptr,
                                         Atomic64 old_value,
                                         Atomic64 new_value) { __builtin_trap() /* STUB: not implemented */; }

// Atomically store new_value into *ptr, returning the previous value held in
// *ptr.  This routine implies no memory barriers.
inline Atomic64 NoBarrier_AtomicExchange(volatile Atomic64* ptr,
                                         Atomic64 new_value) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic64 NoBarrier_AtomicIncrement(volatile Atomic64* ptr,
                                          Atomic64 increment) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic64 Barrier_AtomicIncrement(volatile Atomic64* ptr,
                                        Atomic64 increment) { __builtin_trap() /* STUB: not implemented */; }

// "Acquire" operations
// ensure that no later memory access can be reordered ahead of the operation.
// "Release" operations ensure that no previous memory access can be reordered
// after the operation.  "Barrier" operations have both "Acquire" and "Release"
// semantics.   A MemoryBarrier() has "Barrier" semantics, but does no memory
// access.
inline Atomic64 Acquire_CompareAndSwap(volatile Atomic64* ptr,
                                       Atomic64 old_value,
                                       Atomic64 new_value) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic64 Release_CompareAndSwap(volatile Atomic64* ptr,
                                       Atomic64 old_value,
                                       Atomic64 new_value) { __builtin_trap() /* STUB: not implemented */; }

inline void NoBarrier_Store(volatile Atomic64* ptr, Atomic64 value) { __builtin_trap() /* STUB: not implemented */; }

inline void MemoryBarrier() { __builtin_trap() /* STUB: not implemented */; }

inline void Acquire_Store(volatile Atomic64* ptr, Atomic64 value) { __builtin_trap() /* STUB: not implemented */; }

inline void Release_Store(volatile Atomic64* ptr, Atomic64 value) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic64 NoBarrier_Load(volatile const Atomic64* ptr) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic64 Acquire_Load(volatile const Atomic64* ptr) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic64 Release_Load(volatile const Atomic64* ptr) { __builtin_trap() /* STUB: not implemented */; }

} // namespace butil::subtle
} // namespace butil

#endif  // BUTIL_ATOMICOPS_INTERNALS_LOONGARCH64_GCC_H_
