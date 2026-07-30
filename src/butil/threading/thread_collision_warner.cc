// Copyright (c) 2010 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/threading/thread_collision_warner.h"

#include "butil/logging.h"
#include "butil/threading/platform_thread.h"

namespace butil {

void DCheckAsserter::warn() { __builtin_trap() /* STUB: not implemented */; }

static subtle::Atomic32 CurrentThread() { __builtin_trap() /* STUB: not implemented */; }

void ThreadCollisionWarner::EnterSelf() { __builtin_trap() /* STUB: not implemented */; }

void ThreadCollisionWarner::Enter() { __builtin_trap() /* STUB: not implemented */; }

void ThreadCollisionWarner::Leave() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
