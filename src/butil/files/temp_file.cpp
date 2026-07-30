// Licensed to the Apache Software Foundation (ASF) under one
// or more contributor license agreements.  See the NOTICE file
// distributed with this work for additional information
// regarding copyright ownership.  The ASF licenses this file
// to you under the Apache License, Version 2.0 (the
// "License"); you may not use this file except in compliance
// with the License.  You may obtain a copy of the License at
//
//   http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing,
// software distributed under the License is distributed on an
// "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY
// KIND, either express or implied.  See the License for the
// specific language governing permissions and limitations
// under the License.

// Date: Thu Oct 28 15:27:05 2010

#include <fcntl.h>                                  // open
#include <unistd.h>                                 // close
#include <stdio.h>                                  // snprintf, vdprintf
#include <stdlib.h>                                 // mkstemp
#include <string.h>                                 // strlen 
#include <stdarg.h>                                 // va_list
#include <errno.h>                                  // errno
#include <new>                                      // placement new
#include "temp_file.h"                              // TempFile

// Initializing array. Needs to be macro.
#define BASE_FILES_TEMP_FILE_PATTERN "temp_file_XXXXXX";

namespace butil {

TempFile::TempFile() : _ever_opened(0) { __builtin_trap() /* STUB: not implemented */; }

TempFile::TempFile(const char* ext) { __builtin_trap() /* STUB: not implemented */; }

int TempFile::_reopen_if_necessary() { __builtin_trap() /* STUB: not implemented */; }

TempFile::~TempFile() { __builtin_trap() /* STUB: not implemented */; }
    
int TempFile::save(const char *content) { __builtin_trap() /* STUB: not implemented */; }

int TempFile::save_format(const char *fmt, ...) { __builtin_trap() /* STUB: not implemented */; }

// Write until all buffer was written or an error except EINTR.
// Returns:
//    -1   error happened, errno is set
// count   all written
static ssize_t temp_file_write_all(int fd, const void *buf, size_t count) { __builtin_trap() /* STUB: not implemented */; }

int TempFile::save_bin(const void *buf, size_t count) { __builtin_trap() /* STUB: not implemented */; }

} // namespace butil
