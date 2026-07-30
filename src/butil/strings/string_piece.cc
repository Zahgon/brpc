// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// Copied from strings/stringpiece.cc with modifications

#include "butil/strings/string_piece.h"

#include <algorithm>
#include <ostream>

namespace butil {
namespace {

// For each character in characters_wanted, sets the index corresponding
// to the ASCII code of that character to 1 in table.  This is used by
// the find_.*_of methods below to tell whether or not a character is in
// the lookup table in constant time.
// The argument `table' must be an array that is large enough to hold all
// the possible values of an unsigned char.  Thus it should be be declared
// as follows:
//   bool table[UCHAR_MAX + 1]
inline void BuildLookupTable(const StringPiece& characters_wanted,
                             bool* table) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace

// MSVC doesn't like complex extern templates and DLLs.
#if !defined(COMPILER_MSVC)
template class BasicStringPiece<std::string>;
template class BasicStringPiece<string16>;
#endif

bool operator==(const StringPiece& x, const StringPiece& y) { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& o, const StringPiece& piece) { __builtin_trap() /* STUB: not implemented */; }

namespace internal {

template<typename STR>
void CopyToStringT(const BasicStringPiece<STR>& self, STR* target) { __builtin_trap() /* STUB: not implemented */; }

void CopyToString(const StringPiece& self, std::string* target) { __builtin_trap() /* STUB: not implemented */; }

void CopyToString(const StringPiece16& self, string16* target) { __builtin_trap() /* STUB: not implemented */; }

template<typename STR>
void AppendToStringT(const BasicStringPiece<STR>& self, STR* target) { __builtin_trap() /* STUB: not implemented */; }

void AppendToString(const StringPiece& self, std::string* target) { __builtin_trap() /* STUB: not implemented */; }

void AppendToString(const StringPiece16& self, string16* target) { __builtin_trap() /* STUB: not implemented */; }

template<typename STR>
size_t copyT(const BasicStringPiece<STR>& self,
             typename STR::value_type* buf,
             size_t n,
             size_t pos) { __builtin_trap() /* STUB: not implemented */; }

size_t copy(const StringPiece& self, char* buf, size_t n, size_t pos) { __builtin_trap() /* STUB: not implemented */; }

size_t copy(const StringPiece16& self, char16* buf, size_t n, size_t pos) { __builtin_trap() /* STUB: not implemented */; }

template<typename STR>
size_t findT(const BasicStringPiece<STR>& self,
             const BasicStringPiece<STR>& s,
             size_t pos) { __builtin_trap() /* STUB: not implemented */; }

size_t find(const StringPiece& self, const StringPiece& s, size_t pos) { __builtin_trap() /* STUB: not implemented */; }

size_t find(const StringPiece16& self, const StringPiece16& s, size_t pos) { __builtin_trap() /* STUB: not implemented */; }

template<typename STR>
size_t findT(const BasicStringPiece<STR>& self,
             typename STR::value_type c,
             size_t pos) { __builtin_trap() /* STUB: not implemented */; }

size_t find(const StringPiece& self, char c, size_t pos) { __builtin_trap() /* STUB: not implemented */; }

size_t find(const StringPiece16& self, char16 c, size_t pos) { __builtin_trap() /* STUB: not implemented */; }

template<typename STR>
size_t rfindT(const BasicStringPiece<STR>& self,
              const BasicStringPiece<STR>& s,
              size_t pos) { __builtin_trap() /* STUB: not implemented */; }

size_t rfind(const StringPiece& self, const StringPiece& s, size_t pos) { __builtin_trap() /* STUB: not implemented */; }

size_t rfind(const StringPiece16& self, const StringPiece16& s, size_t pos) { __builtin_trap() /* STUB: not implemented */; }

template<typename STR>
size_t rfindT(const BasicStringPiece<STR>& self,
              typename STR::value_type c,
              size_t pos) { __builtin_trap() /* STUB: not implemented */; }

size_t rfind(const StringPiece& self, char c, size_t pos) { __builtin_trap() /* STUB: not implemented */; }

size_t rfind(const StringPiece16& self, char16 c, size_t pos) { __builtin_trap() /* STUB: not implemented */; }

// 8-bit version using lookup table.
size_t find_first_of(const StringPiece& self,
                     const StringPiece& s,
                     size_t pos) { __builtin_trap() /* STUB: not implemented */; }

// 16-bit brute force version.
size_t find_first_of(const StringPiece16& self,
                     const StringPiece16& s,
                     size_t pos) { __builtin_trap() /* STUB: not implemented */; }

// 8-bit version using lookup table.
size_t find_first_not_of(const StringPiece& self,
                         const StringPiece& s,
                         size_t pos) { __builtin_trap() /* STUB: not implemented */; }

// 16-bit brute-force version.
BUTIL_EXPORT size_t find_first_not_of(const StringPiece16& self,
                                     const StringPiece16& s,
                                     size_t pos) { __builtin_trap() /* STUB: not implemented */; }

template<typename STR>
size_t find_first_not_ofT(const BasicStringPiece<STR>& self,
                          typename STR::value_type c,
                          size_t pos) { __builtin_trap() /* STUB: not implemented */; }

size_t find_first_not_of(const StringPiece& self,
                         char c,
                         size_t pos) { __builtin_trap() /* STUB: not implemented */; }

size_t find_first_not_of(const StringPiece16& self,
                         char16 c,
                         size_t pos) { __builtin_trap() /* STUB: not implemented */; }

// 8-bit version using lookup table.
size_t find_last_of(const StringPiece& self, const StringPiece& s, size_t pos) { __builtin_trap() /* STUB: not implemented */; }

// 16-bit brute-force version.
size_t find_last_of(const StringPiece16& self,
                    const StringPiece16& s,
                    size_t pos) { __builtin_trap() /* STUB: not implemented */; }

// 8-bit version using lookup table.
size_t find_last_not_of(const StringPiece& self,
                        const StringPiece& s,
                        size_t pos) { __builtin_trap() /* STUB: not implemented */; }

// 16-bit brute-force version.
size_t find_last_not_of(const StringPiece16& self,
                        const StringPiece16& s,
                        size_t pos) { __builtin_trap() /* STUB: not implemented */; }

template<typename STR>
size_t find_last_not_ofT(const BasicStringPiece<STR>& self,
                         typename STR::value_type c,
                         size_t pos) { __builtin_trap() /* STUB: not implemented */; }

size_t find_last_not_of(const StringPiece& self,
                        char c,
                        size_t pos) { __builtin_trap() /* STUB: not implemented */; }

size_t find_last_not_of(const StringPiece16& self,
                        char16 c,
                        size_t pos) { __builtin_trap() /* STUB: not implemented */; }

template<typename STR>
BasicStringPiece<STR> substrT(const BasicStringPiece<STR>& self,
                              size_t pos,
                              size_t n) { __builtin_trap() /* STUB: not implemented */; }

StringPiece substr(const StringPiece& self,
                   size_t pos,
                   size_t n) { __builtin_trap() /* STUB: not implemented */; }

StringPiece16 substr(const StringPiece16& self,
                     size_t pos,
                     size_t n) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace internal
}  // namespace butil
