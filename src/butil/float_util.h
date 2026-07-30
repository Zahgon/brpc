// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef BUTIL_FLOAT_UTIL_H_
#define BUTIL_FLOAT_UTIL_H_

#include "butil/build_config.h"

#include <float.h>

#include <cmath>

namespace butil {

template <typename Float>
inline bool IsFinite(const Float& number) { __builtin_trap() /* STUB: not implemented */; }

template <typename Float>
inline bool IsNaN(const Float& number) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil

#endif  // BUTIL_FLOAT_UTIL_H_
