// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/memory/singleton.h"
#include "butil/threading/platform_thread.h"

namespace butil {
namespace internal {

subtle::AtomicWord WaitForInstance(subtle::AtomicWord* instance) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace internal
}  // namespace butil
