// Copyright 2013 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/debug/dump_without_crashing.h"

#include "butil/logging.h"

namespace {

// Pointer to the function that's called by DumpWithoutCrashing() to dump the
// process's memory.
void (CDECL *dump_without_crashing_function_)() = NULL;

}  // namespace

namespace butil {

namespace debug {

void DumpWithoutCrashing() { __builtin_trap() /* STUB: not implemented */; }

void SetDumpWithoutCrashingFunction(void (CDECL *function)()) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace debug

}  // namespace butil
