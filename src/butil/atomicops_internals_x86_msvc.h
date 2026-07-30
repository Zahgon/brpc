// Copyright (c) 2006-2008 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// This file is an internal atomic implementation, use butil/atomicops.h instead.

#ifndef BUTIL_ATOMICOPS_INTERNALS_X86_MSVC_H_
#define BUTIL_ATOMICOPS_INTERNALS_X86_MSVC_H_

#include <windows.h>

#include <intrin.h>

#include "butil/macros.h"

#if defined(ARCH_CPU_64_BITS)
// windows.h #defines this (only on x64). This causes problems because the
// public API also uses MemoryBarrier at the public name for this fence. So, on
// X64, undef it, and call its documented
// (http://msdn.microsoft.com/en-us/library/windows/desktop/ms684208.aspx)
// implementation directly.
#undef MemoryBarrier
#endif

namespace butil {
namespace subtle {

inline Atomic32 NoBarrier_CompareAndSwap(volatile Atomic32* ptr,
                                         Atomic32 old_value,
                                         Atomic32 new_value) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic32 NoBarrier_AtomicExchange(volatile Atomic32* ptr,
                                         Atomic32 new_value) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic32 Barrier_AtomicIncrement(volatile Atomic32* ptr,
                                        Atomic32 increment) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic32 NoBarrier_AtomicIncrement(volatile Atomic32* ptr,
                                          Atomic32 increment) { __builtin_trap() /* STUB: not implemented */; }

#if !(defined(_MSC_VER) && _MSC_VER >= 1400)
#error "We require at least vs2005 for MemoryBarrier"
#endif
inline void MemoryBarrier() { __builtin_trap() /* STUB: not implemented */; }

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

#if defined(_WIN64)

// 64-bit low-level operations on 64-bit platform.

COMPILE_ASSERT(sizeof(Atomic64) == sizeof(PVOID), atomic_word_is_atomic);

inline Atomic64 NoBarrier_CompareAndSwap(volatile Atomic64* ptr,
                                         Atomic64 old_value,
                                         Atomic64 new_value) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic64 NoBarrier_AtomicExchange(volatile Atomic64* ptr,
                                         Atomic64 new_value) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic64 Barrier_AtomicIncrement(volatile Atomic64* ptr,
                                        Atomic64 increment) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic64 NoBarrier_AtomicIncrement(volatile Atomic64* ptr,
                                          Atomic64 increment) { __builtin_trap() /* STUB: not implemented */; }

inline void NoBarrier_Store(volatile Atomic64* ptr, Atomic64 value) { __builtin_trap() /* STUB: not implemented */; }

inline void Acquire_Store(volatile Atomic64* ptr, Atomic64 value) { __builtin_trap() /* STUB: not implemented */; }

inline void Release_Store(volatile Atomic64* ptr, Atomic64 value) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic64 NoBarrier_Load(volatile const Atomic64* ptr) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic64 Acquire_Load(volatile const Atomic64* ptr) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic64 Release_Load(volatile const Atomic64* ptr) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic64 Acquire_CompareAndSwap(volatile Atomic64* ptr,
                                       Atomic64 old_value,
                                       Atomic64 new_value) { __builtin_trap() /* STUB: not implemented */; }

inline Atomic64 Release_CompareAndSwap(volatile Atomic64* ptr,
                                       Atomic64 old_value,
                                       Atomic64 new_value) { __builtin_trap() /* STUB: not implemented */; }


#endif  // defined(_WIN64)

}  // namespace butil::subtle
}  // namespace butil

#endif  // BUTIL_ATOMICOPS_INTERNALS_X86_MSVC_H_
