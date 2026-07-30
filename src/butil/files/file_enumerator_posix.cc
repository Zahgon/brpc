// Copyright (c) 2013 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/files/file_enumerator.h"

#include <dirent.h>
#include <errno.h>
#include <fnmatch.h>

#include "butil/logging.h"
#include "butil/threading/thread_restrictions.h"

namespace butil {

// FileEnumerator::FileInfo ----------------------------------------------------

FileEnumerator::FileInfo::FileInfo() { __builtin_trap() /* STUB: not implemented */; }

bool FileEnumerator::FileInfo::IsDirectory() const { __builtin_trap() /* STUB: not implemented */; }

FilePath FileEnumerator::FileInfo::GetName() const { __builtin_trap() /* STUB: not implemented */; }

int64_t FileEnumerator::FileInfo::GetSize() const { __builtin_trap() /* STUB: not implemented */; }

butil::Time FileEnumerator::FileInfo::GetLastModifiedTime() const { __builtin_trap() /* STUB: not implemented */; }

// FileEnumerator --------------------------------------------------------------

FileEnumerator::FileEnumerator(const FilePath& root_path,
                               bool recursive,
                               int file_type)
    : current_directory_entry_(0),
      root_path_(root_path),
      recursive_(recursive),
      file_type_(file_type) { __builtin_trap() /* STUB: not implemented */; }

FileEnumerator::FileEnumerator(const FilePath& root_path,
                               bool recursive,
                               int file_type,
                               const FilePath::StringType& pattern)
    : current_directory_entry_(0),
      root_path_(root_path),
      recursive_(recursive),
      file_type_(file_type),
      pattern_(root_path.Append(pattern).value()) { __builtin_trap() /* STUB: not implemented */; }

FileEnumerator::~FileEnumerator() { __builtin_trap() /* STUB: not implemented */; }

FilePath FileEnumerator::Next() { __builtin_trap() /* STUB: not implemented */; }

FileEnumerator::FileInfo FileEnumerator::GetInfo() const { __builtin_trap() /* STUB: not implemented */; }

bool FileEnumerator::ReadDirectory(std::vector<FileInfo>* entries,
                                   const FilePath& source, bool show_links) { __builtin_trap() /* STUB: not implemented */; }  // namespace butil
