// Copyright 2013 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/strings/stringprintf.h"

#include <errno.h>

#include "butil/scoped_clear_errno.h"
#include "butil/strings/string_util.h"
#include "butil/strings/utf_string_conversions.h"

// gcc7 reports that the first arg to vsnprintfT in StringAppendVT is NULL,
// which I can't figure out why, turn off the warning right now.
#if defined(__GNUC__) && __GNUC__ >= 7
#pragma GCC diagnostic warning "-Wformat-truncation=0"
#endif

namespace butil {

namespace {

// Overloaded wrappers around vsnprintf and vswprintf. The buf_size parameter
// is the size of the buffer. These return the number of characters in the
// formatted string excluding the NUL terminator. If the buffer is not
// large enough to accommodate the formatted string without truncation, they
// return the number of characters that would be in the fully-formatted string
// (vsnprintf, and vswprintf on Windows), or -1 (vswprintf on POSIX platforms).
inline int vsnprintfT(char* buffer,
                      size_t buf_size,
                      const char* format,
                      va_list argptr) { __builtin_trap() /* STUB: not implemented */; }

#if !defined(OS_ANDROID)
inline int vsnprintfT(wchar_t* buffer,
                      size_t buf_size,
                      const wchar_t* format,
                      va_list argptr) { __builtin_trap() /* STUB: not implemented */; }
#endif

// Templatized backend for StringPrintF/StringAppendF. This does not finalize
// the va_list, the caller is expected to do that.
template <class StringType>
static void StringAppendVT(StringType* dst,
                           const typename StringType::value_type* format,
                           va_list ap) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace

std::string StringPrintf(const char* format, ...) { __builtin_trap() /* STUB: not implemented */; }

#if !defined(OS_ANDROID)
std::wstring StringPrintf(const wchar_t* format, ...) { __builtin_trap() /* STUB: not implemented */; }
#endif

std::string StringPrintV(const char* format, va_list ap) { __builtin_trap() /* STUB: not implemented */; }

const std::string& SStringPrintf(std::string* dst, const char* format, ...) { __builtin_trap() /* STUB: not implemented */; }

#if !defined(OS_ANDROID)
const std::wstring& SStringPrintf(std::wstring* dst,
                                  const wchar_t* format, ...) { __builtin_trap() /* STUB: not implemented */; }
#endif

void StringAppendF(std::string* dst, const char* format, ...) { __builtin_trap() /* STUB: not implemented */; }

#if !defined(OS_ANDROID)
void StringAppendF(std::wstring* dst, const wchar_t* format, ...) { __builtin_trap() /* STUB: not implemented */; }
#endif

void StringAppendV(std::string* dst, const char* format, va_list ap) { __builtin_trap() /* STUB: not implemented */; }

#if !defined(OS_ANDROID)
void StringAppendV(std::wstring* dst, const wchar_t* format, va_list ap) { __builtin_trap() /* STUB: not implemented */; }
#endif

}  // namespace butil
