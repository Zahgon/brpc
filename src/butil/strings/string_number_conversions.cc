// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/strings/string_number_conversions.h"

#include <ctype.h>
#include <errno.h>
#include <stdlib.h>
#include <wctype.h>

#include <limits>

#include "butil/logging.h"
#include "butil/numerics/safe_conversions.h" // safe_abs
#include "butil/scoped_clear_errno.h"
#include "butil/strings/utf_string_conversions.h"
#include "butil/third_party/dmg_fp/dmg_fp.h"

namespace butil {

namespace {

template <typename STR, typename INT, typename UINT, bool NEG>
struct IntToStringT {
  // This set of templates is very similar to the above templates, but
  // for testing whether an integer is negative.
  template <typename INT2, bool NEG2>
  struct TestNegT {};
  template <typename INT2>
  struct TestNegT<INT2, false> {
    static bool TestNeg(INT2 value) { __builtin_trap() /* STUB: not implemented */; }
  };
  template <typename INT2>
  struct TestNegT<INT2, true> {
    static bool TestNeg(INT2 value) { __builtin_trap() /* STUB: not implemented */; }
  };

  static STR IntToString(INT value) { __builtin_trap() /* STUB: not implemented */; }
};

// Utility to convert a character to a digit in a given base
template<typename CHAR, int BASE, bool BASE_LTE_10> class BaseCharToDigit {
};

// Faster specialization for bases <= 10
template<typename CHAR, int BASE> class BaseCharToDigit<CHAR, BASE, true> {
 public:
  static bool Convert(CHAR c, uint8_t* digit) { __builtin_trap() /* STUB: not implemented */; }
};

// Specialization for bases where 10 < base <= 36
template<typename CHAR, int BASE> class BaseCharToDigit<CHAR, BASE, false> {
 public:
  static bool Convert(CHAR c, uint8_t* digit) { __builtin_trap() /* STUB: not implemented */; }
};

template<int BASE, typename CHAR> bool CharToDigit(CHAR c, uint8_t* digit) { __builtin_trap() /* STUB: not implemented */; }

// There is an IsWhitespace for wchars defined in string_util.h, but it is
// locale independent, whereas the functions we are replacing were
// locale-dependent. TBD what is desired, but for the moment let's not introduce
// a change in behaviour.
template<typename CHAR> class WhitespaceHelper {
};

template<> class WhitespaceHelper<char> {
 public:
  static bool Invoke(char c) { __builtin_trap() /* STUB: not implemented */; }
};

template<> class WhitespaceHelper<char16> {
 public:
  static bool Invoke(char16 c) { __builtin_trap() /* STUB: not implemented */; }
};

template<typename CHAR> bool LocalIsWhitespace(CHAR c) { __builtin_trap() /* STUB: not implemented */; }

// IteratorRangeToNumberTraits should provide:
//  - a typedef for iterator_type, the iterator type used as input.
//  - a typedef for value_type, the target numeric type.
//  - static functions min, max (returning the minimum and maximum permitted
//    values)
//  - constant kBase, the base in which to interpret the input
template<typename IteratorRangeToNumberTraits>
class IteratorRangeToNumber {
 public:
  typedef IteratorRangeToNumberTraits traits;
  typedef typename traits::iterator_type const_iterator;
  typedef typename traits::value_type value_type;

  // Generalized iterator-range-to-number conversion.
  //
  static bool Invoke(const_iterator begin,
                     const_iterator end,
                     value_type* output) { __builtin_trap() /* STUB: not implemented */; }

 private:
  // Sign provides:
  //  - a static function, CheckBounds, that determines whether the next digit
  //    causes an overflow/underflow
  //  - a static function, Increment, that appends the next digit appropriately
  //    according to the sign of the number being parsed.
  template<typename Sign>
  class Base {
   public:
    static bool Invoke(const_iterator begin, const_iterator end,
                       typename traits::value_type* output) { __builtin_trap() /* STUB: not implemented */; }
  };

  class Positive : public Base<Positive> {
   public:
    static bool CheckBounds(value_type* output, uint8_t new_digit) { __builtin_trap() /* STUB: not implemented */; }
    static void Increment(uint8_t increment, value_type* output) { __builtin_trap() /* STUB: not implemented */; }
  };

  class Negative : public Base<Negative> {
   public:
    static bool CheckBounds(value_type* output, uint8_t new_digit) { __builtin_trap() /* STUB: not implemented */; }
    static void Increment(uint8_t increment, value_type* output) { __builtin_trap() /* STUB: not implemented */; }
  };
};

template<typename ITERATOR, typename VALUE, int BASE>
class BaseIteratorRangeToNumberTraits {
 public:
  typedef ITERATOR iterator_type;
  typedef VALUE value_type;
  static value_type min() { __builtin_trap() /* STUB: not implemented */; }
  static value_type max() { __builtin_trap() /* STUB: not implemented */; }
  static const int kBase = BASE;
};

template<typename ITERATOR>
class BaseHexIteratorRangeToIntTraits
    : public BaseIteratorRangeToNumberTraits<ITERATOR, int, 16> {
};

template<typename ITERATOR>
class BaseHexIteratorRangeToUIntTraits
    : public BaseIteratorRangeToNumberTraits<ITERATOR, uint32_t, 16> {
};

template<typename ITERATOR>
class BaseHexIteratorRangeToInt64Traits
    : public BaseIteratorRangeToNumberTraits<ITERATOR, int64_t, 16> {
};

template<typename ITERATOR>
class BaseHexIteratorRangeToUInt64Traits
    : public BaseIteratorRangeToNumberTraits<ITERATOR, uint64_t, 16> {
};

typedef BaseHexIteratorRangeToIntTraits<StringPiece::const_iterator>
    HexIteratorRangeToIntTraits;

typedef BaseHexIteratorRangeToUIntTraits<StringPiece::const_iterator>
    HexIteratorRangeToUIntTraits;

typedef BaseHexIteratorRangeToInt64Traits<StringPiece::const_iterator>
    HexIteratorRangeToInt64Traits;

typedef BaseHexIteratorRangeToUInt64Traits<StringPiece::const_iterator>
    HexIteratorRangeToUInt64Traits;

template<typename STR>
bool HexStringToBytesT(const STR& input, std::vector<uint8_t>* output) { __builtin_trap() /* STUB: not implemented */; }

template <typename VALUE, int BASE>
class StringPieceToNumberTraits
    : public BaseIteratorRangeToNumberTraits<StringPiece::const_iterator,
                                             VALUE,
                                             BASE> {
};

template <typename VALUE>
bool StringToIntImpl(const StringPiece& input, VALUE* output) { __builtin_trap() /* STUB: not implemented */; }

template <typename VALUE, int BASE>
class StringPiece16ToNumberTraits
    : public BaseIteratorRangeToNumberTraits<StringPiece16::const_iterator,
                                             VALUE,
                                             BASE> {
};

template <typename VALUE>
bool String16ToIntImpl(const StringPiece16& input, VALUE* output) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace

std::string IntToString(int value) { __builtin_trap() /* STUB: not implemented */; }

string16 IntToString16(int value) { __builtin_trap() /* STUB: not implemented */; }

std::string UintToString(unsigned int value) { __builtin_trap() /* STUB: not implemented */; }

string16 UintToString16(unsigned int value) { __builtin_trap() /* STUB: not implemented */; }

std::string Int64ToString(int64_t value) { __builtin_trap() /* STUB: not implemented */; }

string16 Int64ToString16(int64_t value) { __builtin_trap() /* STUB: not implemented */; }

std::string Uint64ToString(uint64_t value) { __builtin_trap() /* STUB: not implemented */; }

string16 Uint64ToString16(uint64_t value) { __builtin_trap() /* STUB: not implemented */; }

std::string SizeTToString(size_t value) { __builtin_trap() /* STUB: not implemented */; }

string16 SizeTToString16(size_t value) { __builtin_trap() /* STUB: not implemented */; }

std::string DoubleToString(double value) { __builtin_trap() /* STUB: not implemented */; }

bool StringToInt(const StringPiece& input, int* output) { __builtin_trap() /* STUB: not implemented */; }

bool StringToInt(const StringPiece16& input, int* output) { __builtin_trap() /* STUB: not implemented */; }

bool StringToUint(const StringPiece& input, unsigned* output) { __builtin_trap() /* STUB: not implemented */; }

bool StringToUint(const StringPiece16& input, unsigned* output) { __builtin_trap() /* STUB: not implemented */; }

bool StringToInt64(const StringPiece& input, int64_t* output) { __builtin_trap() /* STUB: not implemented */; }

bool StringToInt64(const StringPiece16& input, int64_t* output) { __builtin_trap() /* STUB: not implemented */; }

bool StringToUint64(const StringPiece& input, uint64_t* output) { __builtin_trap() /* STUB: not implemented */; }

bool StringToUint64(const StringPiece16& input, uint64_t* output) { __builtin_trap() /* STUB: not implemented */; }

bool StringToSizeT(const StringPiece& input, size_t* output) { __builtin_trap() /* STUB: not implemented */; }

bool StringToSizeT(const StringPiece16& input, size_t* output) { __builtin_trap() /* STUB: not implemented */; }

bool StringToDouble(const std::string& input, double* output) { __builtin_trap() /* STUB: not implemented */; }

// Note: if you need to add String16ToDouble, first ask yourself if it's
// really necessary. If it is, probably the best implementation here is to
// convert to 8-bit and then use the 8-bit version.

// Note: if you need to add an iterator range version of StringToDouble, first
// ask yourself if it's really necessary. If it is, probably the best
// implementation here is to instantiate a string and use the string version.

std::string HexEncode(const void* bytes, size_t size) { __builtin_trap() /* STUB: not implemented */; }

bool HexStringToInt(const StringPiece& input, int* output) { __builtin_trap() /* STUB: not implemented */; }

bool HexStringToUInt(const StringPiece& input, uint32_t* output) { __builtin_trap() /* STUB: not implemented */; }

bool HexStringToInt64(const StringPiece& input, int64_t* output) { __builtin_trap() /* STUB: not implemented */; }

bool HexStringToUInt64(const StringPiece& input, uint64_t* output) { __builtin_trap() /* STUB: not implemented */; }

bool HexStringToBytes(const std::string& input, std::vector<uint8_t>* output) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
