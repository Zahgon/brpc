// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/rand_util.h"

#include <math.h>

#include <algorithm>
#include <limits>

#include "butil/basictypes.h"
#include "butil/logging.h"
#include "butil/strings/string_util.h"

namespace butil {

int RandInt(int min, int max) { __builtin_trap() /* STUB: not implemented */; }

double RandDouble() { __builtin_trap() /* STUB: not implemented */; }

double BitsToOpenEndedUnitInterval(uint64_t bits) { __builtin_trap() /* STUB: not implemented */; }

uint64_t RandGenerator(uint64_t range) { __builtin_trap() /* STUB: not implemented */; }

std::string RandBytesAsString(size_t length) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
