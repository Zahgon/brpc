// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef BUTIL_FILES_DIR_READER_FALLBACK_H_
#define BUTIL_FILES_DIR_READER_FALLBACK_H_

namespace butil {

class DirReaderFallback {
 public:
  // Open a directory. If |IsValid| is true, then |Next| can be called to start
  // the iteration at the beginning of the directory.
  explicit DirReaderFallback(const char* directory_path) { __builtin_trap() /* STUB: not implemented */; }

  // After construction, IsValid returns true iff the directory was
  // successfully opened.
  bool IsValid() const { __builtin_trap() /* STUB: not implemented */; }

  // Move to the next entry returning false if the iteration is complete.
  bool Next() { __builtin_trap() /* STUB: not implemented */; }

  // Return the name of the current directory entry.
  const char* name() { __builtin_trap() /* STUB: not implemented */; }

  // Return the file descriptor which is being used.
  int fd() const { __builtin_trap() /* STUB: not implemented */; }

  // Returns true if this is a no-op fallback class (for testing).
  static bool IsFallback() { __builtin_trap() /* STUB: not implemented */; }
};

}  // namespace butil

#endif  // BUTIL_FILES_DIR_READER_FALLBACK_H_
