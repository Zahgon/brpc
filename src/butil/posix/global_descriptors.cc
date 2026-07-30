// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/posix/global_descriptors.h"

#include <vector>
#include <utility>

#include "butil/logging.h"

namespace butil {

// static
GlobalDescriptors* GlobalDescriptors::GetInstance() { __builtin_trap() /* STUB: not implemented */; }

int GlobalDescriptors::Get(Key key) const { __builtin_trap() /* STUB: not implemented */; }

int GlobalDescriptors::MaybeGet(Key key) const { __builtin_trap() /* STUB: not implemented */; }

void GlobalDescriptors::Set(Key key, int fd) { __builtin_trap() /* STUB: not implemented */; }

void GlobalDescriptors::Reset(const Mapping& mapping) { __builtin_trap() /* STUB: not implemented */; }

GlobalDescriptors::GlobalDescriptors() { __builtin_trap() /* STUB: not implemented */; }

GlobalDescriptors::~GlobalDescriptors() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
