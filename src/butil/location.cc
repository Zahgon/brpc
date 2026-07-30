// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/build_config.h"

#if defined(COMPILER_MSVC)
// MSDN says to #include <intrin.h>, but that breaks the VS2005 build.
extern "C" {
  void* _ReturnAddress();
}
#endif

#include "butil/location.h"
#include "butil/strings/string_number_conversions.h"
#include "butil/strings/stringprintf.h"

namespace tracked_objects {

Location::Location(const char* function_name,
                   const char* file_name,
                   int line_number,
                   const void* program_counter)
    : function_name_(function_name),
      file_name_(file_name),
      line_number_(line_number),
      program_counter_(program_counter) { __builtin_trap() /* STUB: not implemented */; }

Location::Location()
    : function_name_("Unknown"),
      file_name_("Unknown"),
      line_number_(-1),
      program_counter_(NULL) { __builtin_trap() /* STUB: not implemented */; }

std::string Location::ToString() const { __builtin_trap() /* STUB: not implemented */; }

void Location::Write(bool display_filename, bool display_function_name,
                     std::string* output) const { __builtin_trap() /* STUB: not implemented */; }

void Location::WriteFunctionName(std::string* output) const { __builtin_trap() /* STUB: not implemented */; }

//------------------------------------------------------------------------------
LocationSnapshot::LocationSnapshot() : line_number(-1) { __builtin_trap() /* STUB: not implemented */; }

LocationSnapshot::LocationSnapshot(
    const tracked_objects::Location& location)
    : file_name(location.file_name()),
      function_name(location.function_name()),
      line_number(location.line_number()) { __builtin_trap() /* STUB: not implemented */; }

LocationSnapshot::~LocationSnapshot() { __builtin_trap() /* STUB: not implemented */; }

//------------------------------------------------------------------------------
#if defined(COMPILER_MSVC)
__declspec(noinline)
#endif
BUTIL_EXPORT const void* GetProgramCounter() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace tracked_objects
