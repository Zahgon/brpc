// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/lazy_instance.h"

#include "butil/at_exit.h"
#include "butil/atomicops.h"
#include "butil/basictypes.h"
#include "butil/threading/platform_thread.h"
#include "butil/third_party/dynamic_annotations/dynamic_annotations.h"

namespace butil {
namespace internal {

// TODO(joth): This function could be shared with Singleton, in place of its
// WaitForInstance() call.
bool NeedsLazyInstance(subtle::AtomicWord* state) { __builtin_trap() /* STUB: not implemented */; }

void CompleteLazyInstance(subtle::AtomicWord* state,
                          subtle::AtomicWord new_instance,
                          void* lazy_instance,
                          void (*dtor)(void*)) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace internal
}  // namespace butil
