// Copyright (c) 2010 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/strings/utf_string_conversions.h"

#include "butil/strings/string_piece.h"
#include "butil/strings/string_util.h"
#include "butil/strings/utf_string_conversion_utils.h"

namespace butil {

namespace {

// Generalized Unicode converter -----------------------------------------------

// Converts the given source Unicode character type to the given destination
// Unicode character type as a STL string. The given input buffer and size
// determine the source, and the given output STL string will be replaced by
// the result.
template<typename SRC_CHAR, typename DEST_STRING>
bool ConvertUnicode(const SRC_CHAR* src,
                    size_t src_len,
                    DEST_STRING* output) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace

// UTF-8 <-> Wide --------------------------------------------------------------

bool WideToUTF8(const wchar_t* src, size_t src_len, std::string* output) { __builtin_trap() /* STUB: not implemented */; }

std::string WideToUTF8(const std::wstring& wide) { __builtin_trap() /* STUB: not implemented */; }

bool UTF8ToWide(const char* src, size_t src_len, std::wstring* output) { __builtin_trap() /* STUB: not implemented */; }

std::wstring UTF8ToWide(const StringPiece& utf8) { __builtin_trap() /* STUB: not implemented */; }

// UTF-16 <-> Wide -------------------------------------------------------------

#if defined(WCHAR_T_IS_UTF16)

// When wide == UTF-16, then conversions are a NOP.
bool WideToUTF16(const wchar_t* src, size_t src_len, string16* output) { __builtin_trap() /* STUB: not implemented */; }

string16 WideToUTF16(const std::wstring& wide) { __builtin_trap() /* STUB: not implemented */; }

bool UTF16ToWide(const char16* src, size_t src_len, std::wstring* output) { __builtin_trap() /* STUB: not implemented */; }

std::wstring UTF16ToWide(const string16& utf16) { __builtin_trap() /* STUB: not implemented */; }

#elif defined(WCHAR_T_IS_UTF32)

bool WideToUTF16(const wchar_t* src, size_t src_len, string16* output) { __builtin_trap() /* STUB: not implemented */; }

string16 WideToUTF16(const std::wstring& wide) { __builtin_trap() /* STUB: not implemented */; }

bool UTF16ToWide(const char16* src, size_t src_len, std::wstring* output) { __builtin_trap() /* STUB: not implemented */; }

std::wstring UTF16ToWide(const string16& utf16) { __builtin_trap() /* STUB: not implemented */; }

#endif  // defined(WCHAR_T_IS_UTF32)

// UTF16 <-> UTF8 --------------------------------------------------------------

#if defined(WCHAR_T_IS_UTF32)

bool UTF8ToUTF16(const char* src, size_t src_len, string16* output) { __builtin_trap() /* STUB: not implemented */; }

string16 UTF8ToUTF16(const StringPiece& utf8) { __builtin_trap() /* STUB: not implemented */; }

bool UTF16ToUTF8(const char16* src, size_t src_len, std::string* output) { __builtin_trap() /* STUB: not implemented */; }

std::string UTF16ToUTF8(const string16& utf16) { __builtin_trap() /* STUB: not implemented */; }

#elif defined(WCHAR_T_IS_UTF16)
// Easy case since we can use the "wide" versions we already wrote above.

bool UTF8ToUTF16(const char* src, size_t src_len, string16* output) { __builtin_trap() /* STUB: not implemented */; }

string16 UTF8ToUTF16(const StringPiece& utf8) { __builtin_trap() /* STUB: not implemented */; }

bool UTF16ToUTF8(const char16* src, size_t src_len, std::string* output) { __builtin_trap() /* STUB: not implemented */; }

std::string UTF16ToUTF8(const string16& utf16) { __builtin_trap() /* STUB: not implemented */; }

#endif

std::wstring ASCIIToWide(const StringPiece& ascii) { __builtin_trap() /* STUB: not implemented */; }

string16 ASCIIToUTF16(const StringPiece& ascii) { __builtin_trap() /* STUB: not implemented */; }

std::string UTF16ToASCII(const string16& utf16) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
