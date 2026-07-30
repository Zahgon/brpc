// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/file_util.h"

#if defined(OS_WIN)
#include <io.h>
#endif
#include <stdio.h>

#include <fstream>
#include <limits>

#include "butil/files/file_enumerator.h"
#include "butil/files/file_path.h"
#include "butil/logging.h"
#include "butil/strings/string_piece.h"
#include "butil/strings/string_util.h"
#include "butil/strings/stringprintf.h"
#include "butil/strings/utf_string_conversions.h"

namespace butil {

namespace {

// The maximum number of 'uniquified' files we will try to create.
// This is used when the filename we're trying to download is already in use,
// so we create a new unique filename by appending " (nnn)" before the
// extension, where 1 <= nnn <= kMaxUniqueFiles.
// Also used by code that cleans up said files.
static const int kMaxUniqueFiles = 100;

}  // namespace

int64_t ComputeDirectorySize(const FilePath& root_path) { __builtin_trap() /* STUB: not implemented */; }

bool Move(const FilePath& from_path, const FilePath& to_path) { __builtin_trap() /* STUB: not implemented */; }

bool CopyFile(const FilePath& from_path, const FilePath& to_path) { __builtin_trap() /* STUB: not implemented */; }

bool ContentsEqual(const FilePath& filename1, const FilePath& filename2) { __builtin_trap() /* STUB: not implemented */; }

bool TextContentsEqual(const FilePath& filename1, const FilePath& filename2) { __builtin_trap() /* STUB: not implemented */; }

bool ReadFileToString(const FilePath& path,
                      std::string* contents,
                      size_t max_size) { __builtin_trap() /* STUB: not implemented */; }

bool ReadFileToString(const FilePath& path, std::string* contents) { __builtin_trap() /* STUB: not implemented */; }

bool IsDirectoryEmpty(const FilePath& dir_path) { __builtin_trap() /* STUB: not implemented */; }

FILE* CreateAndOpenTemporaryFile(FilePath* path) { __builtin_trap() /* STUB: not implemented */; }

bool CreateDirectory(const FilePath& full_path) { __builtin_trap() /* STUB: not implemented */; }

bool CreateDirectory(const FilePath& full_path, bool create_parent) { __builtin_trap() /* STUB: not implemented */; }

bool CreateDirectoryAndGetError(const FilePath& full_path,
                                File::Error* error) { __builtin_trap() /* STUB: not implemented */; }

bool GetFileSize(const FilePath& file_path, int64_t* file_size) { __builtin_trap() /* STUB: not implemented */; }

bool TouchFile(const FilePath& path,
               const Time& last_accessed,
               const Time& last_modified) { __builtin_trap() /* STUB: not implemented */; }

bool CloseFile(FILE* file) { __builtin_trap() /* STUB: not implemented */; }

bool TruncateFile(FILE* file) { __builtin_trap() /* STUB: not implemented */; }

int GetUniquePathNumber(const FilePath& path,
                        const FilePath::StringType& suffix) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
