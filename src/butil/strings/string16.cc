// Copyright 2013 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/strings/string16.h"

#if defined(WCHAR_T_IS_UTF16)

#error This file should not be used on 2-byte wchar_t systems
// If this winds up being needed on 2-byte wchar_t systems, either the
// definitions below can be used, or the host system's wide character
// functions like wmemcmp can be wrapped.

#elif defined(WCHAR_T_IS_UTF32)

#include <ostream>

#include "butil/strings/utf_string_conversions.h"

namespace butil {

int c16memcmp(const char16* s1, const char16* s2, size_t n) { __builtin_trap() /* STUB: not implemented */; }

size_t c16len(const char16* s) { __builtin_trap() /* STUB: not implemented */; }

const char16* c16memchr(const char16* s, char16 c, size_t n) { __builtin_trap() /* STUB: not implemented */; }

char16* c16memmove(char16* s1, const char16* s2, size_t n) { __builtin_trap() /* STUB: not implemented */; }

char16* c16memcpy(char16* s1, const char16* s2, size_t n) { __builtin_trap() /* STUB: not implemented */; }

char16* c16memset(char16* s, char16 c, size_t n) { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& out, const string16& str) { __builtin_trap() /* STUB: not implemented */; }

void PrintTo(const string16& str, std::ostream* out) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil

template class std::basic_string<butil::char16, butil::string16_char_traits>;

#endif  // WCHAR_T_IS_UTF32
