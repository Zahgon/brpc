// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/time/default_tick_clock.h"

namespace butil {

DefaultTickClock::~DefaultTickClock() { __builtin_trap() /* STUB: not implemented */; }

TimeTicks DefaultTickClock::NowTicks() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
