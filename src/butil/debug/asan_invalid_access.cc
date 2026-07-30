// Copyright 2014 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#if defined(OS_WIN)
#include <windows.h>
#endif

#include "butil/debug/alias.h"
#include "butil/debug/asan_invalid_access.h"
#include "butil/logging.h"
#include "butil/memory/scoped_ptr.h"

namespace butil {
namespace debug {

namespace {

#if defined(SYZYASAN)
// Corrupt a memory block and make sure that the corruption gets detected either
// when we free it or when another crash happens (if |induce_crash| is set to
// true).
NOINLINE void CorruptMemoryBlock(bool induce_crash) { __builtin_trap() /* STUB: not implemented */; }
#endif

}  // namespace

#if defined(ADDRESS_SANITIZER) || defined(SYZYASAN)
// NOTE(sebmarchand): We intentionally perform some invalid heap access here in
//     order to trigger an AddressSanitizer (ASan) error report.

static const int kArraySize = 5;

void AsanHeapOverflow() { __builtin_trap() /* STUB: not implemented */; }

void AsanHeapUnderflow() { __builtin_trap() /* STUB: not implemented */; }

void AsanHeapUseAfterFree() { __builtin_trap() /* STUB: not implemented */; }

#endif  // ADDRESS_SANITIZER || SYZYASAN

#if defined(SYZYASAN)
void AsanCorruptHeapBlock() { __builtin_trap() /* STUB: not implemented */; }

void AsanCorruptHeap() { __builtin_trap() /* STUB: not implemented */; }
#endif  // SYZYASAN

}  // namespace debug
}  // namespace butil
