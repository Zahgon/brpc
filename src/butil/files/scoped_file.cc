// Copyright 2014 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/files/scoped_file.h"

#include "butil/logging.h"

#if defined(OS_POSIX)
#include <unistd.h>

#include "butil/posix/eintr_wrapper.h"
#endif

namespace butil {
namespace internal {

#if defined(OS_POSIX)

// static
void ScopedFDCloseTraits::Free(int fd) { __builtin_trap() /* STUB: not implemented */; }

#endif  // OS_POSIX

}  // namespace internal
}  // namespace butil
