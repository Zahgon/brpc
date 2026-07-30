// Copyright 2013 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/files/memory_mapped_file.h"

#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include "butil/logging.h"
#include "butil/threading/thread_restrictions.h"

namespace butil {

MemoryMappedFile::MemoryMappedFile() : data_(NULL), length_(0) { __builtin_trap() /* STUB: not implemented */; }

bool MemoryMappedFile::MapFileToMemory() { __builtin_trap() /* STUB: not implemented */; }

void MemoryMappedFile::CloseHandles() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
