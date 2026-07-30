// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/threading/thread_local.h"

#include <pthread.h>

#include "butil/logging.h"

#if !defined(OS_ANDROID)

namespace butil {
namespace internal {

// static
void ThreadLocalPlatform::AllocateSlot(SlotType* slot) { __builtin_trap() /* STUB: not implemented */; }

// static
void ThreadLocalPlatform::FreeSlot(SlotType slot) { __builtin_trap() /* STUB: not implemented */; }

// static
void* ThreadLocalPlatform::GetValueFromSlot(SlotType slot) { __builtin_trap() /* STUB: not implemented */; }

// static
void ThreadLocalPlatform::SetValueInSlot(SlotType slot, void* value) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace internal
}  // namespace butil

#endif  // !defined(OS_ANDROID)
