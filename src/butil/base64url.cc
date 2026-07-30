// Copyright 2015 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/base64.h"
#include "butil/base64url.h"

#include "third_party/modp_b64/modp_b64_data.h"

namespace butil {

// Base64url maps {+, /} to {-, _} in order for the encoded content to be safe
// to use in a URL. These characters will be translated by this implementation.
#define BASE64_CHARS "+/"
#define BASE64_URL_SAFE_CHARS "-_"
#define URL_SAFE_CHAR62 '-'
#define URL_SAFE_CHAR63 '_'

void Base64UrlEncode(const StringPiece& input,
                     Base64UrlEncodePolicy policy,
                     std::string* output) { __builtin_trap() /* STUB: not implemented */; }

bool Base64UrlDecode(const StringPiece& input,
                     Base64UrlDecodePolicy policy,
                     std::string* output) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
