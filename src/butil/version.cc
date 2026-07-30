// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/version.h"

#include <stddef.h>

#include <algorithm>

#include "butil/logging.h"
#include "butil/strings/string_number_conversions.h"
#include "butil/strings/string_split.h"
#include "butil/strings/string_util.h"

namespace butil {

namespace {

// Parses the |numbers| vector representing the different numbers
// inside the version string and constructs a vector of valid integers. It stops
// when it reaches an invalid item (including the wildcard character). |parsed|
// is the resulting integer vector. Function returns true if all numbers were
// parsed successfully, false otherwise.
bool ParseVersionNumbers(const std::string& version_str,
                         std::vector<uint16_t>* parsed) { __builtin_trap() /* STUB: not implemented */; }

// Compares version components in |components1| with components in
// |components2|. Returns -1, 0 or 1 if |components1| is less than, equal to,
// or greater than |components2|, respectively.
int CompareVersionComponents(const std::vector<uint16_t>& components1,
                             const std::vector<uint16_t>& components2) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace

Version::Version() { __builtin_trap() /* STUB: not implemented */; }

Version::~Version() { __builtin_trap() /* STUB: not implemented */; }

Version::Version(const std::string& version_str) { __builtin_trap() /* STUB: not implemented */; }

bool Version::IsValid() const { __builtin_trap() /* STUB: not implemented */; }

// static
bool Version::IsValidWildcardString(const std::string& wildcard_string) { __builtin_trap() /* STUB: not implemented */; }

bool Version::IsOlderThan(const std::string& version_str) const { __builtin_trap() /* STUB: not implemented */; }

int Version::CompareToWildcardString(const std::string& wildcard_string) const { __builtin_trap() /* STUB: not implemented */; }

bool Version::Equals(const Version& that) const { __builtin_trap() /* STUB: not implemented */; }

int Version::CompareTo(const Version& other) const { __builtin_trap() /* STUB: not implemented */; }

const std::string Version::GetString() const { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
