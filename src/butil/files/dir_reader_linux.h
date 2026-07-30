// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef BUTIL_FILES_DIR_READER_LINUX_H_
#define BUTIL_FILES_DIR_READER_LINUX_H_

#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <sys/syscall.h>
#include <unistd.h>

#include "butil/logging.h"
#include "butil/posix/eintr_wrapper.h"

// See the comments in dir_reader_posix.h about this.

namespace butil {

struct linux_dirent {
  uint64_t        d_ino;
  int64_t         d_off;
  unsigned short  d_reclen;
  unsigned char   d_type;
  char            d_name[0];
};

class DirReaderLinux {
 public:
  explicit DirReaderLinux(const char* directory_path)
      : fd_(open(directory_path, O_RDONLY | O_DIRECTORY)),
        offset_(0),
        size_(0) { __builtin_trap() /* STUB: not implemented */; }

  ~DirReaderLinux() { __builtin_trap() /* STUB: not implemented */; }

  bool IsValid() const { __builtin_trap() /* STUB: not implemented */; }

  // Move to the next entry returning false if the iteration is complete.
  bool Next() { __builtin_trap() /* STUB: not implemented */; }

  const char* name() const { __builtin_trap() /* STUB: not implemented */; }

  int fd() const { __builtin_trap() /* STUB: not implemented */; }

  static bool IsFallback() { __builtin_trap() /* STUB: not implemented */; }

 private:
  const int fd_;
  unsigned char buf_[512];
  size_t offset_, size_;

  DISALLOW_COPY_AND_ASSIGN(DirReaderLinux);
};

}  // namespace butil

#endif // BUTIL_FILES_DIR_READER_LINUX_H_
