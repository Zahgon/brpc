// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/synchronization/cancellation_flag.h"

#include "butil/logging.h"

namespace butil {

void CancellationFlag::Set() { __builtin_trap() /* STUB: not implemented */; }

bool CancellationFlag::IsSet() const { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
