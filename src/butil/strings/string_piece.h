// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
// Copied from strings/stringpiece.h with modifications
//
// A string-like object that points to a sized piece of memory.
//
// You can use StringPiece as a function or method parameter.  A StringPiece
// parameter can receive a double-quoted string literal argument, a "const
// char*" argument, a string argument, or a StringPiece argument with no data
// copying.  Systematic use of StringPiece for arguments reduces data
// copies and strlen() calls.
//
// Prefer passing StringPieces by value:
//   void MyFunction(StringPiece arg);
// If circumstances require, you may also pass by const reference:
//   void MyFunction(const StringPiece& arg);  // not preferred
// Both of these have the same lifetime semantics.  Passing by value
// generates slightly smaller code.  For more discussion, Googlers can see
// the thread go/stringpiecebyvalue on c-users.
//
// StringPiece16 is similar to StringPiece but for butil::string16 instead of
// std::string. We do not define as large of a subset of the STL functions
// from basic_string as in StringPiece, but this can be changed if these
// functions (find, find_first_of, etc.) are found to be useful in this context.
//

#ifndef BUTIL_STRINGS_STRING_PIECE_H_
#define BUTIL_STRINGS_STRING_PIECE_H_

#include <stddef.h>

#include <iosfwd>
#include <string>
#if __cplusplus >= 201703L
#include <string_view>
#endif // __cplusplus >= 201703L

#include "butil/base_export.h"
#include "butil/basictypes.h"
#include "butil/containers/hash_tables.h"
#include "butil/strings/string16.h"

namespace butil {

// RVV-accelerated byte comparison and search (implemented in string_compare_rvv.cc)
#if defined(__riscv) && defined(__riscv_vector)
BUTIL_EXPORT int rvv_memcmp(const void* p1, const void* p2, size_t n);
BUTIL_EXPORT const void* rvv_memchr(const void* s, int c, size_t n);
#endif

template <typename STRING_TYPE> class BasicStringPiece;
typedef BasicStringPiece<std::string> StringPiece;
typedef BasicStringPiece<string16> StringPiece16;

// internal --------------------------------------------------------------------

// Many of the StringPiece functions use different implementations for the
// 8-bit and 16-bit versions, and we don't want lots of template expansions in
// this (very common) header that will slow down compilation.
//
// So here we define overloaded functions called by the StringPiece template.
// For those that share an implementation, the two versions will expand to a
// template internal to the .cc file.
namespace internal {

BUTIL_EXPORT void CopyToString(const StringPiece& self, std::string* target);
BUTIL_EXPORT void CopyToString(const StringPiece16& self, string16* target);

BUTIL_EXPORT void AppendToString(const StringPiece& self, std::string* target);
BUTIL_EXPORT void AppendToString(const StringPiece16& self, string16* target);

BUTIL_EXPORT size_t copy(const StringPiece& self,
                        char* buf,
                        size_t n,
                        size_t pos);
BUTIL_EXPORT size_t copy(const StringPiece16& self,
                        char16* buf,
                        size_t n,
                        size_t pos);

BUTIL_EXPORT size_t find(const StringPiece& self,
                        const StringPiece& s,
                        size_t pos);
BUTIL_EXPORT size_t find(const StringPiece16& self,
                        const StringPiece16& s,
                        size_t pos);
BUTIL_EXPORT size_t find(const StringPiece& self,
                        char c,
                        size_t pos);
BUTIL_EXPORT size_t find(const StringPiece16& self,
                        char16 c,
                        size_t pos);

BUTIL_EXPORT size_t rfind(const StringPiece& self,
                         const StringPiece& s,
                         size_t pos);
BUTIL_EXPORT size_t rfind(const StringPiece16& self,
                         const StringPiece16& s,
                         size_t pos);
BUTIL_EXPORT size_t rfind(const StringPiece& self,
                         char c,
                         size_t pos);
BUTIL_EXPORT size_t rfind(const StringPiece16& self,
                         char16 c,
                         size_t pos);

BUTIL_EXPORT size_t find_first_of(const StringPiece& self,
                                 const StringPiece& s,
                                 size_t pos);
BUTIL_EXPORT size_t find_first_of(const StringPiece16& self,
                                 const StringPiece16& s,
                                 size_t pos);

BUTIL_EXPORT size_t find_first_not_of(const StringPiece& self,
                                     const StringPiece& s,
                                     size_t pos);
BUTIL_EXPORT size_t find_first_not_of(const StringPiece16& self,
                                     const StringPiece16& s,
                                     size_t pos);
BUTIL_EXPORT size_t find_first_not_of(const StringPiece& self,
                                     char c,
                                     size_t pos);
BUTIL_EXPORT size_t find_first_not_of(const StringPiece16& self,
                                     char16 c,
                                     size_t pos);

BUTIL_EXPORT size_t find_last_of(const StringPiece& self,
                                const StringPiece& s,
                                size_t pos);
BUTIL_EXPORT size_t find_last_of(const StringPiece16& self,
                                const StringPiece16& s,
                                size_t pos);
BUTIL_EXPORT size_t find_last_of(const StringPiece& self,
                                char c,
                                size_t pos);
BUTIL_EXPORT size_t find_last_of(const StringPiece16& self,
                                char16 c,
                                size_t pos);

BUTIL_EXPORT size_t find_last_not_of(const StringPiece& self,
                                    const StringPiece& s,
                                    size_t pos);
BUTIL_EXPORT size_t find_last_not_of(const StringPiece16& self,
                                    const StringPiece16& s,
                                    size_t pos);
BUTIL_EXPORT size_t find_last_not_of(const StringPiece16& self,
                                    char16 c,
                                    size_t pos);
BUTIL_EXPORT size_t find_last_not_of(const StringPiece& self,
                                    char c,
                                    size_t pos);

BUTIL_EXPORT StringPiece substr(const StringPiece& self,
                               size_t pos,
                               size_t n);
BUTIL_EXPORT StringPiece16 substr(const StringPiece16& self,
                                 size_t pos,
                                 size_t n);

}  // namespace internal

// BasicStringPiece ------------------------------------------------------------

// Defines the types, methods, operators, and data members common to both
// StringPiece and StringPiece16. Do not refer to this class directly, but
// rather to StringPiece, or StringPiece16.
//
// This is templatized by string class type rather than character type, so
// BasicStringPiece<std::string> or BasicStringPiece<butil::string16>.
template <typename STRING_TYPE> class BasicStringPiece {
 public:
  // Standard STL container boilerplate.
  typedef size_t size_type;
  typedef typename STRING_TYPE::value_type value_type;
  typedef const value_type* pointer;
  typedef const value_type* const_pointer;
  typedef const value_type& reference;
  typedef const value_type& const_reference;
  typedef ptrdiff_t difference_type;
  typedef const value_type* const_iterator;
  typedef std::reverse_iterator<const_iterator> const_reverse_iterator;

  static const size_type npos;

 public:
  // We provide non-explicit singleton constructors so users can pass
  // in a "const char*" or a "string" wherever a "StringPiece" is
  // expected (likewise for char16, string16, StringPiece16).
  BasicStringPiece() : ptr_(NULL), length_(0) { __builtin_trap() /* STUB: not implemented */; }
  BasicStringPiece(const value_type* str)
      : ptr_(str),
        length_((str == NULL) ? 0 : STRING_TYPE::traits_type::length(str)) { __builtin_trap() /* STUB: not implemented */; }
#if __cplusplus >= 201703L
  BasicStringPiece(
    const std::basic_string_view<value_type, typename STRING_TYPE::traits_type>& str)
      : ptr_(str.data()), length_(str.size()) { __builtin_trap() /* STUB: not implemented */; }
#endif // __cplusplus >= 201703L
  BasicStringPiece(const STRING_TYPE& str)
      : ptr_(str.data()), length_(str.size()) { __builtin_trap() /* STUB: not implemented */; }
  BasicStringPiece(const value_type* offset, size_type len)
      : ptr_(offset), length_(len) { __builtin_trap() /* STUB: not implemented */; }
  BasicStringPiece(const BasicStringPiece& str, size_type pos, size_type len = npos)
      : ptr_(str.data() + pos), length_(std::min(len, str.length() - pos)) { __builtin_trap() /* STUB: not implemented */; }
  BasicStringPiece(const typename STRING_TYPE::const_iterator& begin,
                    const typename STRING_TYPE::const_iterator& end)
      : ptr_((end > begin) ? &(*begin) : NULL),
        length_((end > begin) ? (size_type)(end - begin) : 0) { __builtin_trap() /* STUB: not implemented */; }

  // data() may return a pointer to a buffer with embedded NULs, and the
  // returned buffer may or may not be null terminated.  Therefore it is
  // typically a mistake to pass data() to a routine that expects a NUL
  // terminated string.
  const value_type* data() const { __builtin_trap() /* STUB: not implemented */; }
  size_type size() const { __builtin_trap() /* STUB: not implemented */; }
  size_type length() const { __builtin_trap() /* STUB: not implemented */; }
  bool empty() const { __builtin_trap() /* STUB: not implemented */; }

  void clear() { __builtin_trap() /* STUB: not implemented */; }
  BasicStringPiece& assign(const BasicStringPiece& str, size_type pos, size_type len = npos) { __builtin_trap() /* STUB: not implemented */; }
  void set(const value_type* data, size_type len) { __builtin_trap() /* STUB: not implemented */; }
  void set(const value_type* str) { __builtin_trap() /* STUB: not implemented */; }

  value_type operator[](size_type i) const { __builtin_trap() /* STUB: not implemented */; }

  void remove_prefix(size_type n) { __builtin_trap() /* STUB: not implemented */; }

  void remove_suffix(size_type n) { __builtin_trap() /* STUB: not implemented */; }

  // Remove heading and trailing spaces.
  void trim_spaces() { __builtin_trap() /* STUB: not implemented */; }       

  int compare(const BasicStringPiece<STRING_TYPE>& x) const { __builtin_trap() /* STUB: not implemented */; }

  STRING_TYPE as_string() const { __builtin_trap() /* STUB: not implemented */; }

  // Return the first/last character, UNDEFINED when StringPiece is empty.
  char front() const { __builtin_trap() /* STUB: not implemented */; }
  char back() const { __builtin_trap() /* STUB: not implemented */; }
  // Return the first/last character, 0 when StringPiece is empty.
  char front_or_0() const { __builtin_trap() /* STUB: not implemented */; }
  char back_or_0() const { __builtin_trap() /* STUB: not implemented */; }

  const_iterator begin() const { __builtin_trap() /* STUB: not implemented */; }
  const_iterator end() const { __builtin_trap() /* STUB: not implemented */; }
  const_reverse_iterator rbegin() const { __builtin_trap() /* STUB: not implemented */; }
  const_reverse_iterator rend() const { __builtin_trap() /* STUB: not implemented */; }

  size_type max_size() const { __builtin_trap() /* STUB: not implemented */; }
  size_type capacity() const { __builtin_trap() /* STUB: not implemented */; }

  static int wordmemcmp(const value_type* p,
                        const value_type* p2,
                        size_type N) { __builtin_trap() /* STUB: not implemented */; }

  // Sets the value of the given string target type to be the current string.
  // This saves a temporary over doing |a = b.as_string()|
  void CopyToString(STRING_TYPE* target) const { __builtin_trap() /* STUB: not implemented */; }

  void AppendToString(STRING_TYPE* target) const { __builtin_trap() /* STUB: not implemented */; }

  size_type copy(value_type* buf, size_type n, size_type pos = 0) const { __builtin_trap() /* STUB: not implemented */; }

  // Does "this" start with "x"
  bool starts_with(const BasicStringPiece& x) const { __builtin_trap() /* STUB: not implemented */; }

  // Does "this" end with "x"
  bool ends_with(const BasicStringPiece& x) const { __builtin_trap() /* STUB: not implemented */; }

  // find: Search for a character or substring at a given offset.
  size_type find(const BasicStringPiece<STRING_TYPE>& s,
                 size_type pos = 0) const { __builtin_trap() /* STUB: not implemented */; }
  size_type find(value_type c, size_type pos = 0) const { __builtin_trap() /* STUB: not implemented */; }

  // rfind: Reverse find.
  size_type rfind(const BasicStringPiece& s,
                  size_type pos = BasicStringPiece::npos) const { __builtin_trap() /* STUB: not implemented */; }
  size_type rfind(value_type c, size_type pos = BasicStringPiece::npos) const { __builtin_trap() /* STUB: not implemented */; }

  // find_first_of: Find the first occurence of one of a set of characters.
  size_type find_first_of(const BasicStringPiece& s,
                          size_type pos = 0) const { __builtin_trap() /* STUB: not implemented */; }
  size_type find_first_of(value_type c, size_type pos = 0) const { __builtin_trap() /* STUB: not implemented */; }

  // find_first_not_of: Find the first occurence not of a set of characters.
  size_type find_first_not_of(const BasicStringPiece& s,
                              size_type pos = 0) const { __builtin_trap() /* STUB: not implemented */; }
  size_type find_first_not_of(value_type c, size_type pos = 0) const { __builtin_trap() /* STUB: not implemented */; }

  // find_last_of: Find the last occurence of one of a set of characters.
  size_type find_last_of(const BasicStringPiece& s,
                         size_type pos = BasicStringPiece::npos) const { __builtin_trap() /* STUB: not implemented */; }
  size_type find_last_of(value_type c,
                         size_type pos = BasicStringPiece::npos) const { __builtin_trap() /* STUB: not implemented */; }

  // find_last_not_of: Find the last occurence not of a set of characters.
  size_type find_last_not_of(const BasicStringPiece& s,
                             size_type pos = BasicStringPiece::npos) const { __builtin_trap() /* STUB: not implemented */; }
  size_type find_last_not_of(value_type c,
                             size_type pos = BasicStringPiece::npos) const { __builtin_trap() /* STUB: not implemented */; }

  // substr.
  BasicStringPiece substr(size_type pos,
                          size_type n = BasicStringPiece::npos) const { __builtin_trap() /* STUB: not implemented */; }

  // Converts to `std::basic_string`.
  explicit operator STRING_TYPE() const { __builtin_trap() /* STUB: not implemented */; }

 protected:
  const value_type* ptr_;
  size_type     length_;
};

template <typename STRING_TYPE>
const typename BasicStringPiece<STRING_TYPE>::size_type
BasicStringPiece<STRING_TYPE>::npos =
    typename BasicStringPiece<STRING_TYPE>::size_type(-1);

// MSVC doesn't like complex extern templates and DLLs.
#if !defined(COMPILER_MSVC)
extern template class BUTIL_EXPORT BasicStringPiece<std::string>;
extern template class BUTIL_EXPORT BasicStringPiece<string16>;
#endif

// StringPiece operators --------------------------------------------------------

BUTIL_EXPORT bool operator==(const StringPiece& x, const StringPiece& y);

inline bool operator!=(const StringPiece& x, const StringPiece& y) { __builtin_trap() /* STUB: not implemented */; }

inline bool operator<(const StringPiece& x, const StringPiece& y) { __builtin_trap() /* STUB: not implemented */; }

inline bool operator>(const StringPiece& x, const StringPiece& y) { __builtin_trap() /* STUB: not implemented */; }

inline bool operator<=(const StringPiece& x, const StringPiece& y) { __builtin_trap() /* STUB: not implemented */; }

inline bool operator>=(const StringPiece& x, const StringPiece& y) { __builtin_trap() /* STUB: not implemented */; }

// StringPiece16 operators -----------------------------------------------------

inline bool operator==(const StringPiece16& x, const StringPiece16& y) { __builtin_trap() /* STUB: not implemented */; }

inline bool operator!=(const StringPiece16& x, const StringPiece16& y) { __builtin_trap() /* STUB: not implemented */; }

inline bool operator<(const StringPiece16& x, const StringPiece16& y) { __builtin_trap() /* STUB: not implemented */; }

inline bool operator>(const StringPiece16& x, const StringPiece16& y) { __builtin_trap() /* STUB: not implemented */; }

inline bool operator<=(const StringPiece16& x, const StringPiece16& y) { __builtin_trap() /* STUB: not implemented */; }

inline bool operator>=(const StringPiece16& x, const StringPiece16& y) { __builtin_trap() /* STUB: not implemented */; }

BUTIL_EXPORT std::ostream& operator<<(std::ostream& o,
                                     const StringPiece& piece);

// [ Ease getting first/last character of std::string before C++11 ]
// return the first/last character, UNDEFINED when the string is empty.
inline char front_char(const std::string& s) { __builtin_trap() /* STUB: not implemented */; }
inline char back_char(const std::string& s) { __builtin_trap() /* STUB: not implemented */; }
// return the first/last character, 0 when the string is empty.
inline char front_char_or_0(const std::string& s) { __builtin_trap() /* STUB: not implemented */; }
inline char back_char_or_0(const std::string& s) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil

// Hashing ---------------------------------------------------------------------

// We provide appropriate hash functions so StringPiece and StringPiece16 can
// be used as keys in hash sets and maps.

// This hash function is copied from butil/containers/hash_tables.h. We don't
// use the ones already defined for string and string16 directly because it
// would require the string constructors to be called, which we don't want.
#define HASH_STRING_PIECE(StringPieceType, string_piece)                \
  std::size_t result = 0;                                               \
  for (StringPieceType::const_iterator i = string_piece.begin();        \
       i != string_piece.end(); ++i)                                    \
    result = (result * 131) + *i;                                       \
  return result;                                                        \

namespace BUTIL_HASH_NAMESPACE {
#if defined(COMPILER_GCC)

template<>
struct hash<butil::StringPiece> {
  std::size_t operator()(const butil::StringPiece& sp) const { __builtin_trap() /* STUB: not implemented */; }
};
template<>
struct hash<butil::StringPiece16> {
  std::size_t operator()(const butil::StringPiece16& sp16) const { __builtin_trap() /* STUB: not implemented */; }
};

#elif defined(COMPILER_MSVC)

inline size_t hash_value(const butil::StringPiece& sp) { __builtin_trap() /* STUB: not implemented */; }
inline size_t hash_value(const butil::StringPiece16& sp16) { __builtin_trap() /* STUB: not implemented */; }

#endif  // COMPILER

}  // namespace BUTIL_HASH_NAMESPACE

#endif  // BUTIL_STRINGS_STRING_PIECE_H_
