// Copyright 2013 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/strings/string_util.h"

#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <wchar.h>
#include <wctype.h>

#include <algorithm>
#include <vector>

#include "butil/basictypes.h"
#include "butil/logging.h"
#include "butil/memory/singleton.h"
#include "butil/strings/utf_string_conversion_utils.h"
#include "butil/strings/utf_string_conversions.h"
#include "butil/third_party/icu/icu_utf.h"
#include "butil/build_config.h"

// Remove when this entire file is in namespace butil.
using butil::char16;
using butil::string16;

namespace {

// Force the singleton used by EmptyString[16] to be a unique type. This
// prevents other code that might accidentally use Singleton<string> from
// getting our internal one.
struct EmptyStrings {
  EmptyStrings() { __builtin_trap() /* STUB: not implemented */; }
  const std::string s;
  const string16 s16;

  static EmptyStrings* GetInstance() { __builtin_trap() /* STUB: not implemented */; }
};

// Used by ReplaceStringPlaceholders to track the position in the string of
// replaced parameters.
struct ReplacementOffset {
  ReplacementOffset(uintptr_t parameter, size_t offset)
      : parameter(parameter),
        offset(offset) { __builtin_trap() /* STUB: not implemented */; }

  // Index of the parameter.
  uintptr_t parameter;

  // Starting position in the string.
  size_t offset;
};

static bool CompareParameter(const ReplacementOffset& elem1,
                             const ReplacementOffset& elem2) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace

namespace butil {

bool IsWprintfFormatPortable(const wchar_t* format) { __builtin_trap() /* STUB: not implemented */; }

const std::string& EmptyString() { __builtin_trap() /* STUB: not implemented */; }

const string16& EmptyString16() { __builtin_trap() /* STUB: not implemented */; }

template<typename STR>
bool ReplaceCharsT(const STR& input,
                   const STR& replace_chars,
                   const STR& replace_with,
                   STR* output) { __builtin_trap() /* STUB: not implemented */; }

bool ReplaceChars(const string16& input,
                  const butil::StringPiece16& replace_chars,
                  const string16& replace_with,
                  string16* output) { __builtin_trap() /* STUB: not implemented */; }

bool ReplaceChars(const std::string& input,
                  const butil::StringPiece& replace_chars,
                  const std::string& replace_with,
                  std::string* output) { __builtin_trap() /* STUB: not implemented */; }

bool RemoveChars(const string16& input,
                 const butil::StringPiece16& remove_chars,
                 string16* output) { __builtin_trap() /* STUB: not implemented */; }

bool RemoveChars(const std::string& input,
                 const butil::StringPiece& remove_chars,
                 std::string* output) { __builtin_trap() /* STUB: not implemented */; }

template<typename STR>
TrimPositions TrimStringT(const STR& input,
                          const STR& trim_chars,
                          TrimPositions positions,
                          STR* output) { __builtin_trap() /* STUB: not implemented */; }

bool TrimString(const string16& input,
                const butil::StringPiece16& trim_chars,
                string16* output) { __builtin_trap() /* STUB: not implemented */; }

bool TrimString(const std::string& input,
                const butil::StringPiece& trim_chars,
                std::string* output) { __builtin_trap() /* STUB: not implemented */; }

void TruncateUTF8ToByteSize(const std::string& input,
                            const size_t byte_size,
                            std::string* output) { __builtin_trap() /* STUB: not implemented */; }

TrimPositions TrimWhitespace(const string16& input,
                             TrimPositions positions,
                             string16* output) { __builtin_trap() /* STUB: not implemented */; }

TrimPositions TrimWhitespace(const butil::StringPiece16& input,
                             TrimPositions positions,
                             butil::StringPiece16* output) { __builtin_trap() /* STUB: not implemented */; }

TrimPositions TrimWhitespaceASCII(const std::string& input,
                                  TrimPositions positions,
                                  std::string* output) { __builtin_trap() /* STUB: not implemented */; }

TrimPositions TrimWhitespaceASCII(const butil::StringPiece& input,
                                  TrimPositions positions,
                                  butil::StringPiece* output) { __builtin_trap() /* STUB: not implemented */; }

// This function is only for backward-compatibility.
// To be removed when all callers are updated.
TrimPositions TrimWhitespace(const std::string& input,
                             TrimPositions positions,
                             std::string* output) { __builtin_trap() /* STUB: not implemented */; }

TrimPositions TrimWhitespace(const butil::StringPiece& input,
                             TrimPositions positions,
                             butil::StringPiece* output) { __builtin_trap() /* STUB: not implemented */; }

template<typename STR>
STR CollapseWhitespaceT(const STR& text,
                        bool trim_sequences_with_line_breaks) { __builtin_trap() /* STUB: not implemented */; }

string16 CollapseWhitespace(const string16& text,
                            bool trim_sequences_with_line_breaks) { __builtin_trap() /* STUB: not implemented */; }

std::string CollapseWhitespaceASCII(const std::string& text,
                                    bool trim_sequences_with_line_breaks) { __builtin_trap() /* STUB: not implemented */; }

bool ContainsOnlyChars(const StringPiece& input,
                       const StringPiece& characters) { __builtin_trap() /* STUB: not implemented */; }

bool ContainsOnlyChars(const StringPiece16& input,
                       const StringPiece16& characters) { __builtin_trap() /* STUB: not implemented */; }

template<class STR>
static bool DoIsStringASCII(const STR& str) { __builtin_trap() /* STUB: not implemented */; }

bool IsStringASCII(const StringPiece& str) { __builtin_trap() /* STUB: not implemented */; }

bool IsStringASCII(const string16& str) { __builtin_trap() /* STUB: not implemented */; }

bool IsStringUTF8(const StringPiece& str) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil

template<typename Iter>
static inline bool DoLowerCaseEqualsASCII(Iter a_begin,
                                          Iter a_end,
                                          const char* b) { __builtin_trap() /* STUB: not implemented */; }

// Front-ends for LowerCaseEqualsASCII.
bool LowerCaseEqualsASCII(const std::string& a, const char* b) { __builtin_trap() /* STUB: not implemented */; }

bool LowerCaseEqualsASCII(const string16& a, const char* b) { __builtin_trap() /* STUB: not implemented */; }

bool LowerCaseEqualsASCII(std::string::const_iterator a_begin,
                          std::string::const_iterator a_end,
                          const char* b) { __builtin_trap() /* STUB: not implemented */; }

bool LowerCaseEqualsASCII(string16::const_iterator a_begin,
                          string16::const_iterator a_end,
                          const char* b) { __builtin_trap() /* STUB: not implemented */; }

// TODO(port): Resolve wchar_t/iterator issues that require OS_ANDROID here.
#if !defined(OS_ANDROID)
bool LowerCaseEqualsASCII(const char* a_begin,
                          const char* a_end,
                          const char* b) { __builtin_trap() /* STUB: not implemented */; }

bool LowerCaseEqualsASCII(const char16* a_begin,
                          const char16* a_end,
                          const char* b) { __builtin_trap() /* STUB: not implemented */; }

#endif  // !defined(OS_ANDROID)

bool EqualsASCII(const string16& a, const butil::StringPiece& b) { __builtin_trap() /* STUB: not implemented */; }

bool StartsWithASCII(const std::string& str,
                     const std::string& search,
                     bool case_sensitive) { __builtin_trap() /* STUB: not implemented */; }

template <typename STR>
bool StartsWithT(const STR& str, const STR& search, bool case_sensitive) { __builtin_trap() /* STUB: not implemented */; }

bool StartsWith(const string16& str, const string16& search,
                bool case_sensitive) { __builtin_trap() /* STUB: not implemented */; }

template <typename STR>
bool EndsWithT(const STR& str, const STR& search, bool case_sensitive) { __builtin_trap() /* STUB: not implemented */; }

bool EndsWith(const std::string& str, const std::string& search,
              bool case_sensitive) { __builtin_trap() /* STUB: not implemented */; }

bool EndsWith(const string16& str, const string16& search,
              bool case_sensitive) { __builtin_trap() /* STUB: not implemented */; }

static const char* const kByteStringsUnlocalized[] = {
  " B",
  " kB",
  " MB",
  " GB",
  " TB",
  " PB"
};

string16 FormatBytesUnlocalized(int64_t bytes) { __builtin_trap() /* STUB: not implemented */; }

template<class StringType>
void DoReplaceSubstringsAfterOffset(StringType* str,
                                    size_t start_offset,
                                    const StringType& find_this,
                                    const StringType& replace_with,
                                    bool replace_all) { __builtin_trap() /* STUB: not implemented */; }

void ReplaceFirstSubstringAfterOffset(string16* str,
                                      size_t start_offset,
                                      const string16& find_this,
                                      const string16& replace_with) { __builtin_trap() /* STUB: not implemented */; }

void ReplaceFirstSubstringAfterOffset(std::string* str,
                                      size_t start_offset,
                                      const std::string& find_this,
                                      const std::string& replace_with) { __builtin_trap() /* STUB: not implemented */; }

void ReplaceSubstringsAfterOffset(string16* str,
                                  size_t start_offset,
                                  const string16& find_this,
                                  const string16& replace_with) { __builtin_trap() /* STUB: not implemented */; }

void ReplaceSubstringsAfterOffset(std::string* str,
                                  size_t start_offset,
                                  const std::string& find_this,
                                  const std::string& replace_with) { __builtin_trap() /* STUB: not implemented */; }


template<typename STR>
static size_t TokenizeT(const STR& str,
                        const STR& delimiters,
                        std::vector<STR>* tokens) { __builtin_trap() /* STUB: not implemented */; }

size_t Tokenize(const string16& str,
                const string16& delimiters,
                std::vector<string16>* tokens) { __builtin_trap() /* STUB: not implemented */; }

size_t Tokenize(const std::string& str,
                const std::string& delimiters,
                std::vector<std::string>* tokens) { __builtin_trap() /* STUB: not implemented */; }

size_t Tokenize(const butil::StringPiece& str,
                const butil::StringPiece& delimiters,
                std::vector<butil::StringPiece>* tokens) { __builtin_trap() /* STUB: not implemented */; }

template<typename STR>
static STR JoinStringT(const std::vector<STR>& parts, const STR& sep) { __builtin_trap() /* STUB: not implemented */; }

std::string JoinString(const std::vector<std::string>& parts, char sep) { __builtin_trap() /* STUB: not implemented */; }

string16 JoinString(const std::vector<string16>& parts, char16 sep) { __builtin_trap() /* STUB: not implemented */; }

std::string JoinString(const std::vector<std::string>& parts,
                       const std::string& separator) { __builtin_trap() /* STUB: not implemented */; }

string16 JoinString(const std::vector<string16>& parts,
                    const string16& separator) { __builtin_trap() /* STUB: not implemented */; }

template<class FormatStringType, class OutStringType>
OutStringType DoReplaceStringPlaceholders(const FormatStringType& format_string,
    const std::vector<OutStringType>& subst, std::vector<size_t>* offsets) { __builtin_trap() /* STUB: not implemented */; }

string16 ReplaceStringPlaceholders(const string16& format_string,
                                   const std::vector<string16>& subst,
                                   std::vector<size_t>* offsets) { __builtin_trap() /* STUB: not implemented */; }

std::string ReplaceStringPlaceholders(const butil::StringPiece& format_string,
                                      const std::vector<std::string>& subst,
                                      std::vector<size_t>* offsets) { __builtin_trap() /* STUB: not implemented */; }

string16 ReplaceStringPlaceholders(const string16& format_string,
                                   const string16& a,
                                   size_t* offset) { __builtin_trap() /* STUB: not implemented */; }

static bool IsWildcard(base_icu::UChar32 character) { __builtin_trap() /* STUB: not implemented */; }

// Move the strings pointers to the point where they start to differ.
template <typename CHAR, typename NEXT>
static void EatSameChars(const CHAR** pattern, const CHAR* pattern_end,
                         const CHAR** string, const CHAR* string_end,
                         NEXT next) { __builtin_trap() /* STUB: not implemented */; }

template <typename CHAR, typename NEXT>
static void EatWildcard(const CHAR** pattern, const CHAR* end, NEXT next) { __builtin_trap() /* STUB: not implemented */; }

template <typename CHAR, typename NEXT>
static bool MatchPatternT(const CHAR* eval, const CHAR* eval_end,
                          const CHAR* pattern, const CHAR* pattern_end,
                          int depth,
                          NEXT next) { __builtin_trap() /* STUB: not implemented */; }

struct NextCharUTF8 {
  base_icu::UChar32 operator()(const char** p, const char* end) { __builtin_trap() /* STUB: not implemented */; }
};

struct NextCharUTF16 {
  base_icu::UChar32 operator()(const char16** p, const char16* end) { __builtin_trap() /* STUB: not implemented */; }
};

bool MatchPattern(const butil::StringPiece& eval,
                  const butil::StringPiece& pattern) { __builtin_trap() /* STUB: not implemented */; }

bool MatchPattern(const string16& eval, const string16& pattern) { __builtin_trap() /* STUB: not implemented */; }

// The following code is compatible with the OpenBSD lcpy interface.  See:
//   http://www.gratisoft.us/todd/papers/strlcpy.html
//   ftp://ftp.openbsd.org/pub/OpenBSD/src/lib/libc/string/{wcs,str}lcpy.c

namespace {

template <typename CHAR>
size_t lcpyT(CHAR* dst, const CHAR* src, size_t dst_size) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace

size_t butil::strlcpy(char* dst, const char* src, size_t dst_size) { __builtin_trap() /* STUB: not implemented */; }
size_t butil::wcslcpy(wchar_t* dst, const wchar_t* src, size_t dst_size) { __builtin_trap() /* STUB: not implemented */; }
