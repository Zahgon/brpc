// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/posix/file_descriptor_shuffle.h"

#include <unistd.h>
#include <stddef.h>
#include <ostream>

#include "butil/posix/eintr_wrapper.h"
#include "butil/logging.h"

namespace butil {

bool PerformInjectiveMultimapDestructive(
    InjectiveMultimap* m, InjectionDelegate* delegate) { __builtin_trap() /* STUB: not implemented */; }

bool PerformInjectiveMultimap(const InjectiveMultimap& m_in,
                              InjectionDelegate* delegate) { __builtin_trap() /* STUB: not implemented */; }

bool FileDescriptorTableInjection::Duplicate(int* result, int fd) { __builtin_trap() /* STUB: not implemented */; }

bool FileDescriptorTableInjection::Move(int src, int dest) { __builtin_trap() /* STUB: not implemented */; }

void FileDescriptorTableInjection::Close(int fd) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
