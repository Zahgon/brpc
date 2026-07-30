// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/strings/utf_offset_string_conversions.h"

#include <algorithm>

#include "butil/logging.h"
#include "butil/memory/scoped_ptr.h"
#include "butil/strings/string_piece.h"
#include "butil/strings/utf_string_conversion_utils.h"

namespace butil {

OffsetAdjuster::Adjustment::Adjustment(size_t original_offset,
                                       size_t original_length,
                                       size_t output_length)
    : original_offset(original_offset),
      original_length(original_length),
      output_length(output_length) { __builtin_trap() /* STUB: not implemented */; }

// static
void OffsetAdjuster::AdjustOffsets(
    const Adjustments& adjustments,
    std::vector<size_t>* offsets_for_adjustment) { __builtin_trap() /* STUB: not implemented */; }

// static
void OffsetAdjuster::AdjustOffset(const Adjustments& adjustments,
                                  size_t* offset) { __builtin_trap() /* STUB: not implemented */; }

// static
void OffsetAdjuster::UnadjustOffsets(
    const Adjustments& adjustments,
    std::vector<size_t>* offsets_for_unadjustment) { __builtin_trap() /* STUB: not implemented */; }

// static
void OffsetAdjuster::UnadjustOffset(const Adjustments& adjustments,
                                    size_t* offset) { __builtin_trap() /* STUB: not implemented */; }

// static
void OffsetAdjuster::MergeSequentialAdjustments(
    const Adjustments& first_adjustments,
    Adjustments* adjustments_on_adjusted_string) { __builtin_trap() /* STUB: not implemented */; }

// Converts the given source Unicode character type to the given destination
// Unicode character type as a STL string. The given input buffer and size
// determine the source, and the given output STL string will be replaced by
// the result.  If non-NULL, |adjustments| is set to reflect the all the
// alterations to the string that are not one-character-to-one-character.
// It will always be sorted by increasing offset.
template<typename SrcChar, typename DestStdString>
bool ConvertUnicode(const SrcChar* src,
                    size_t src_len,
                    DestStdString* output,
                    OffsetAdjuster::Adjustments* adjustments) { __builtin_trap() /* STUB: not implemented */; }

bool UTF8ToUTF16WithAdjustments(
    const char* src,
    size_t src_len,
    string16* output,
    butil::OffsetAdjuster::Adjustments* adjustments) { __builtin_trap() /* STUB: not implemented */; }

string16 UTF8ToUTF16WithAdjustments(
    const butil::StringPiece& utf8,
    butil::OffsetAdjuster::Adjustments* adjustments) { __builtin_trap() /* STUB: not implemented */; }

string16 UTF8ToUTF16AndAdjustOffsets(
    const butil::StringPiece& utf8,
    std::vector<size_t>* offsets_for_adjustment) { __builtin_trap() /* STUB: not implemented */; }

std::string UTF16ToUTF8AndAdjustOffsets(
    const butil::StringPiece16& utf16,
    std::vector<size_t>* offsets_for_adjustment) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
