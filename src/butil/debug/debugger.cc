// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/debug/debugger.h"
#include "butil/logging.h"
#include "butil/threading/platform_thread.h"

namespace butil {
namespace debug {

static bool is_debug_ui_suppressed = false;

bool WaitForDebugger(int wait_seconds, bool silent) { __builtin_trap() /* STUB: not implemented */; }

void SetSuppressDebugUI(bool suppress) { __builtin_trap() /* STUB: not implemented */; }

bool IsDebugUISuppressed() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace debug
}  // namespace butil
