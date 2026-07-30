// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/debug/crash_logging.h"

#include <cmath>
#include <map>

#include "butil/debug/stack_trace.h"
#include "butil/format_macros.h"
#include "butil/logging.h"
#include "butil/strings/string_util.h"
#include "butil/strings/stringprintf.h"

namespace butil {
namespace debug {

namespace {

// Global map of crash key names to registration entries.
typedef std::map<butil::StringPiece, CrashKey> CrashKeyMap;
CrashKeyMap* g_crash_keys_ = NULL;

// The maximum length of a single chunk.
size_t g_chunk_max_length_ = 0;

// String used to format chunked key names.
const char kChunkFormatString[] = "%s-%" PRIuS;

// The functions that are called to actually set the key-value pairs in the
// crash reportng system.
SetCrashKeyValueFuncT g_set_key_func_ = NULL;
ClearCrashKeyValueFuncT g_clear_key_func_ = NULL;

// For a given |length|, computes the number of chunks a value of that size
// will occupy.
size_t NumChunksForLength(size_t length) { __builtin_trap() /* STUB: not implemented */; }

// The longest max_length allowed by the system.
const size_t kLargestValueAllowed = 1024;

}  // namespace

void SetCrashKeyValue(const butil::StringPiece& key,
                      const butil::StringPiece& value) { __builtin_trap() /* STUB: not implemented */; }

void ClearCrashKey(const butil::StringPiece& key) { __builtin_trap() /* STUB: not implemented */; }

void SetCrashKeyToStackTrace(const butil::StringPiece& key,
                             const StackTrace& trace) { __builtin_trap() /* STUB: not implemented */; }

void SetCrashKeyFromAddresses(const butil::StringPiece& key,
                              const void* const* addresses,
                              size_t count) { __builtin_trap() /* STUB: not implemented */; }

ScopedCrashKey::ScopedCrashKey(const butil::StringPiece& key,
                               const butil::StringPiece& value)
    : key_(key.as_string()) { __builtin_trap() /* STUB: not implemented */; }

ScopedCrashKey::~ScopedCrashKey() { __builtin_trap() /* STUB: not implemented */; }

size_t InitCrashKeys(const CrashKey* const keys, size_t count,
                     size_t chunk_max_length) { __builtin_trap() /* STUB: not implemented */; }

const CrashKey* LookupCrashKey(const butil::StringPiece& key) { __builtin_trap() /* STUB: not implemented */; }

void SetCrashKeyReportingFunctions(
    SetCrashKeyValueFuncT set_key_func,
    ClearCrashKeyValueFuncT clear_key_func) { __builtin_trap() /* STUB: not implemented */; }

std::vector<std::string> ChunkCrashKeyValue(const CrashKey& crash_key,
                                            const butil::StringPiece& value,
                                            size_t chunk_max_length) { __builtin_trap() /* STUB: not implemented */; }

void ResetCrashLoggingForTesting() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace debug
}  // namespace butil
