// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/strings/sys_string_conversions.h"

#include <wchar.h>

#include "butil/strings/string_piece.h"
#include "butil/strings/utf_string_conversions.h"

namespace butil {

std::string SysWideToUTF8(const std::wstring& wide) { __builtin_trap() /* STUB: not implemented */; }
std::wstring SysUTF8ToWide(const StringPiece& utf8) { __builtin_trap() /* STUB: not implemented */; }

#if defined(OS_CHROMEOS) || defined(OS_ANDROID)
// TODO(port): Consider reverting the OS_ANDROID when we have wcrtomb()
// support and a better understanding of what calls these routines.

// ChromeOS always runs in UTF-8 locale.
std::string SysWideToNativeMB(const std::wstring& wide) { __builtin_trap() /* STUB: not implemented */; }

std::wstring SysNativeMBToWide(const StringPiece& native_mb) { __builtin_trap() /* STUB: not implemented */; }

#else

std::string SysWideToNativeMB(const std::wstring& wide) { __builtin_trap() /* STUB: not implemented */; }

std::wstring SysNativeMBToWide(const StringPiece& native_mb) { __builtin_trap() /* STUB: not implemented */; }

#endif  // OS_CHROMEOS

}  // namespace butil
