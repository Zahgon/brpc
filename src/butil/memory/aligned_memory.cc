// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/memory/aligned_memory.h"

#include "butil/logging.h"

#if defined(OS_ANDROID)
#include <malloc.h>
#endif

namespace butil {

void* AlignedAlloc(size_t size, size_t alignment) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
