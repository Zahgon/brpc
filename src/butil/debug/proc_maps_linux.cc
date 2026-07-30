// Copyright (c) 2013 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/debug/proc_maps_linux.h"

#include <fcntl.h>

#if defined(OS_LINUX) || defined(OS_ANDROID)
#include <inttypes.h>
#endif

#include "butil/file_util.h"
#include "butil/files/scoped_file.h"
#include "butil/strings/string_split.h"

#if defined(OS_ANDROID) && !defined(__LP64__)
// In 32-bit mode, Bionic's inttypes.h defines PRI/SCNxPTR as an
// unsigned long int, which is incompatible with Bionic's stdint.h
// defining uintptr_t as an unsigned int:
// https://code.google.com/p/android/issues/detail?id=57218
#undef SCNxPTR
#define SCNxPTR "x"
#endif

namespace butil {
namespace debug {

// Scans |proc_maps| starting from |pos| returning true if the gate VMA was
// found, otherwise returns false.
static bool ContainsGateVMA(std::string* proc_maps, size_t pos) { __builtin_trap() /* STUB: not implemented */; }

bool ReadProcMaps(std::string* proc_maps) { __builtin_trap() /* STUB: not implemented */; }

bool ParseProcMaps(const std::string& input,
                   std::vector<MappedMemoryRegion>* regions_out) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace debug
}  // namespace butil
