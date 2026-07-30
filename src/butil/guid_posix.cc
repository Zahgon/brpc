// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/guid.h"

#include "butil/rand_util.h"
#include "butil/strings/stringprintf.h"

namespace butil {

std::string GenerateGUID() { __builtin_trap() /* STUB: not implemented */; }

// TODO(cmasone): Once we're comfortable this works, migrate Windows code to
// use this as well.
std::string RandomDataToGUIDString(const uint64_t bytes[2]) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace guid
