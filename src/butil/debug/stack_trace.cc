// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/debug/stack_trace.h"

#include "butil/basictypes.h"

#include <string.h>

#include <algorithm>
#include <sstream>

namespace butil {
namespace debug {

StackTrace::StackTrace(const void* const* trace, size_t count) { __builtin_trap() /* STUB: not implemented */; }

const void *const *StackTrace::Addresses(size_t* count) const { __builtin_trap() /* STUB: not implemented */; }

size_t StackTrace::CopyAddressTo(void** buffer, size_t max_nframes) const { __builtin_trap() /* STUB: not implemented */; }

std::string StackTrace::ToString() const { __builtin_trap() /* STUB: not implemented */; }

}  // namespace debug
}  // namespace butil
