// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/files/file.h"
#include "butil/files/file_path.h"

namespace butil {

File::Info::Info()
    : size(0),
      is_directory(false),
      is_symbolic_link(false) { __builtin_trap() /* STUB: not implemented */; }

File::Info::~Info() { __builtin_trap() /* STUB: not implemented */; }

File::File()
    : error_details_(FILE_ERROR_FAILED),
      created_(false),
      async_(false) { __builtin_trap() /* STUB: not implemented */; }

#if !defined(OS_NACL)
File::File(const FilePath& name, uint32_t flags)
    : error_details_(FILE_OK),
      created_(false),
      async_(false) { __builtin_trap() /* STUB: not implemented */; }
#endif

File::File(PlatformFile platform_file)
    : file_(platform_file),
      error_details_(FILE_OK),
      created_(false),
      async_(false) { __builtin_trap() /* STUB: not implemented */; }

File::File(Error error_details)
    : error_details_(error_details),
      created_(false),
      async_(false) { __builtin_trap() /* STUB: not implemented */; }

File::File(RValue other)
    : file_(other.object->TakePlatformFile()),
      error_details_(other.object->error_details()),
      created_(other.object->created()),
      async_(other.object->async_) { __builtin_trap() /* STUB: not implemented */; }

File::~File() { __builtin_trap() /* STUB: not implemented */; }

File& File::operator=(RValue other) { __builtin_trap() /* STUB: not implemented */; }

#if !defined(OS_NACL)
void File::Initialize(const FilePath& name, uint32_t flags) { __builtin_trap() /* STUB: not implemented */; }
#endif

std::string File::ErrorToString(Error error) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
