// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/memory/ref_counted.h"
#include "butil/threading/thread_collision_warner.h"

namespace butil {

namespace subtle {

bool RefCountedThreadSafeBase::HasOneRef() const { __builtin_trap() /* STUB: not implemented */; }

RefCountedThreadSafeBase::RefCountedThreadSafeBase() : ref_count_(0) { __builtin_trap() /* STUB: not implemented */; }

RefCountedThreadSafeBase::~RefCountedThreadSafeBase() { __builtin_trap() /* STUB: not implemented */; }

void RefCountedThreadSafeBase::AddRef() const { __builtin_trap() /* STUB: not implemented */; }

bool RefCountedThreadSafeBase::Release() const { __builtin_trap() /* STUB: not implemented */; }

}  // namespace subtle

}  // namespace butil
