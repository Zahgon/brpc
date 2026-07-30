// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
#include "butil/mac/scoped_mach_port.h"
#include "butil/logging.h"

namespace butil {
namespace mac {
namespace internal {

// static
void SendRightTraits::Free(mach_port_t port) { __builtin_trap() /* STUB: not implemented */; }

// static
void ReceiveRightTraits::Free(mach_port_t port) { __builtin_trap() /* STUB: not implemented */; }

// static
void PortSetTraits::Free(mach_port_t port) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace internal
}  // namespace mac
}  // namespace butil
