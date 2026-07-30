// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/threading/thread_checker_impl.h"

namespace butil {

ThreadCheckerImpl::ThreadCheckerImpl()
    : valid_thread_id_() { __builtin_trap() /* STUB: not implemented */; }

ThreadCheckerImpl::~ThreadCheckerImpl() { __builtin_trap() /* STUB: not implemented */; }

bool ThreadCheckerImpl::CalledOnValidThread() const { __builtin_trap() /* STUB: not implemented */; }

void ThreadCheckerImpl::DetachFromThread() { __builtin_trap() /* STUB: not implemented */; }

void ThreadCheckerImpl::EnsureThreadIdAssigned() const { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
