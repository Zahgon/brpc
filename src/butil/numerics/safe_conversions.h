// Copyright 2014 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef BUTIL_SAFE_CONVERSIONS_H_
#define BUTIL_SAFE_CONVERSIONS_H_

#include <limits>

#include "butil/logging.h"
#include "butil/numerics/safe_conversions_impl.h"

namespace butil {

// Convenience function that returns true if the supplied value is in range
// for the destination type.
template <typename Dst, typename Src>
inline bool IsValueInRangeForNumericType(Src value) { __builtin_trap() /* STUB: not implemented */; }

// checked_cast<> is analogous to static_cast<> for numeric types,
// except that it CHECKs that the specified numeric conversion will not
// overflow or underflow. NaN source will always trigger a CHECK.
template <typename Dst, typename Src>
inline Dst checked_cast(Src value) { __builtin_trap() /* STUB: not implemented */; }

// saturated_cast<> is analogous to static_cast<> for numeric types, except
// that the specified numeric conversion will saturate rather than overflow or
// underflow. NaN assignment to an integral will trigger a CHECK condition.
template <typename Dst, typename Src>
inline Dst saturated_cast(Src value) { __builtin_trap() /* STUB: not implemented */; }

inline uint64_t safe_abs(uint64_t x) { __builtin_trap() /* STUB: not implemented */; }

inline uint64_t safe_abs(int64_t x) { __builtin_trap() /* STUB: not implemented */; }

inline uint32_t safe_abs(uint32_t x) { __builtin_trap() /* STUB: not implemented */; }

inline uint32_t safe_abs(int32_t x) { __builtin_trap() /* STUB: not implemented */; }

#if defined(__APPLE__)
inline unsigned long safe_abs(unsigned long x) { __builtin_trap() /* STUB: not implemented */; }
inline unsigned long safe_abs(long x) { __builtin_trap() /* STUB: not implemented */; }
#endif

}  // namespace butil

#endif  // BUTIL_SAFE_CONVERSIONS_H_
