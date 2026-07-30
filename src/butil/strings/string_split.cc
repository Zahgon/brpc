// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/strings/string_split.h"

#include "butil/logging.h"
#include "butil/strings/string_util.h"
#include "butil/strings/utf_string_conversions.h"
#include "butil/third_party/icu/icu_utf.h"

namespace butil {

namespace {

template <typename STR>
void SplitStringT(const STR& str,
                  const typename STR::value_type s,
                  bool trim_whitespace,
                  std::vector<STR>* r) { __builtin_trap() /* STUB: not implemented */; }

template <typename STR>
bool SplitStringIntoKeyValueT(const STR& line,
                             typename STR::value_type key_value_delimiter,
                             STR* key,
                             STR* value) { __builtin_trap() /* STUB: not implemented */; }

template <typename STR>
void SplitStringUsingSubstrT(const STR& str,
                                    const STR& s,
                                    std::vector<STR>* r) { __builtin_trap() /* STUB: not implemented */; }

template<typename STR>
void SplitStringAlongWhitespaceT(const STR& str, std::vector<STR>* result) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace

void SplitString(const string16& str,
                 char16 c,
                 std::vector<string16>* r) { __builtin_trap() /* STUB: not implemented */; }

void SplitString(const butil::StringPiece16& str,
                 char16 c,
                 std::vector<butil::StringPiece16>* r) { __builtin_trap() /* STUB: not implemented */; }

void SplitString(const std::string& str,
                 char c,
                 std::vector<std::string>* r) { __builtin_trap() /* STUB: not implemented */; }

void SplitString(const StringPiece& str,
                 char c,
                 std::vector<StringPiece>* r) { __builtin_trap() /* STUB: not implemented */; }

template<typename STR>
bool SplitStringIntoKeyValuePairsT(const STR& line,
                                  char key_value_delimiter,
                                  char key_value_pair_delimiter,
                                  std::vector<std::pair<STR, STR> >* key_value_pairs) { __builtin_trap() /* STUB: not implemented */; }

bool SplitStringIntoKeyValuePairs(const std::string& line,
                                  char key_value_delimiter,
                                  char key_value_pair_delimiter,
                                  StringPairs* key_value_pairs) { __builtin_trap() /* STUB: not implemented */; }

bool SplitStringIntoKeyValuePairs(const butil::StringPiece& line,
                                  char key_value_delimiter,
                                  char key_value_pair_delimiter,
                                  StringPiecePairs* key_value_pairs) { __builtin_trap() /* STUB: not implemented */; }

void SplitStringUsingSubstr(const string16& str,
                            const string16& s,
                            std::vector<string16>* r) { __builtin_trap() /* STUB: not implemented */; }

void SplitStringUsingSubstr(const butil::StringPiece16& str,
                            const butil::StringPiece16& s,
                            std::vector<butil::StringPiece16>* r) { __builtin_trap() /* STUB: not implemented */; }

void SplitStringUsingSubstr(const std::string& str,
                            const std::string& s,
                            std::vector<std::string>* r) { __builtin_trap() /* STUB: not implemented */; }

void SplitStringUsingSubstr(const butil::StringPiece& str,
                            const butil::StringPiece& s,
                            std::vector<butil::StringPiece>* r) { __builtin_trap() /* STUB: not implemented */; }

void SplitStringDontTrim(const string16& str,
                         char16 c,
                         std::vector<string16>* r) { __builtin_trap() /* STUB: not implemented */; }

void SplitStringDontTrim(const butil::StringPiece16& str,
                         char16 c,
                         std::vector<butil::StringPiece16>* r) { __builtin_trap() /* STUB: not implemented */; }

void SplitStringDontTrim(const std::string& str,
                         char c,
                         std::vector<std::string>* r) { __builtin_trap() /* STUB: not implemented */; }

void SplitStringDontTrim(const butil::StringPiece& str,
                         char c,
                         std::vector<butil::StringPiece>* r) { __builtin_trap() /* STUB: not implemented */; }

void SplitStringAlongWhitespace(const string16& str,
                                std::vector<string16>* result) { __builtin_trap() /* STUB: not implemented */; }

void SplitStringAlongWhitespace(const butil::StringPiece16& str,
                                std::vector<butil::StringPiece16>* result) { __builtin_trap() /* STUB: not implemented */; }

void SplitStringAlongWhitespace(const std::string& str,
                                std::vector<std::string>* result) { __builtin_trap() /* STUB: not implemented */; }

void SplitStringAlongWhitespace(const butil::StringPiece& str,
                                std::vector<butil::StringPiece>* result) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
