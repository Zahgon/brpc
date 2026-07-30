// Copyright 2024 The Apache Software Foundation. All rights reserved.
// Use of this source code is governed by the Apache License, Version 2.0
// that can be found in the LICENSE file.

// This file is an internal atomic implementation, use butil/atomicops.h instead.
// RISC-V architecture specific atomic operations implementation using GCC intrinsics.

#ifndef BUTIL_ATOMICOPS_INTERNALS_RISCV_GCC_H_
#define BUTIL_ATOMICOPS_INTERNALS_RISCV_GCC_H_

namespace butil {
namespace subtle {

inline void MemoryBarrier() { __builtin_trap() /* STUB: not implemented */; }

// RISC-V atomic operations using GCC built-in functions
// These are implemented using the standard GCC atomic built-ins which
// are supported on RISC-V since GCC 7.1+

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

#endif  // BUTIL_ATOMICOPS_INTERNALS_RISCV_GCC_H_
