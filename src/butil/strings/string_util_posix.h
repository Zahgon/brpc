// Copyright 2013 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef BUTIL_STRINGS_STRING_UTIL_POSIX_H_
#define BUTIL_STRINGS_STRING_UTIL_POSIX_H_

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

#include "butil/logging.h"

namespace butil {

// Chromium code style is to not use malloc'd strings; this is only for use
// for interaction with APIs that require it.
inline char* strdup(const char* str) { __builtin_trap() /* STUB: not implemented */; }

inline int strcasecmp(const char* string1, const char* string2) { __builtin_trap() /* STUB: not implemented */; }

inline int strncasecmp(const char* string1, const char* string2, size_t count) { __builtin_trap() /* STUB: not implemented */; }

inline int vsnprintf(char* buffer, size_t size,
                     const char* format, va_list arguments) { __builtin_trap() /* STUB: not implemented */; }

inline int strncmp16(const char16* s1, const char16* s2, size_t count) { __builtin_trap() /* STUB: not implemented */; }

inline int vswprintf(wchar_t* buffer, size_t size,
                     const wchar_t* format, va_list arguments) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil

#endif  // BUTIL_STRINGS_STRING_UTIL_POSIX_H_
