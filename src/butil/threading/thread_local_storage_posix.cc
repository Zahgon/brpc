// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/threading/thread_local_storage.h"

#include "butil/logging.h"

namespace butil {

namespace internal {

bool PlatformThreadLocalStorage::AllocTLS(TLSKey* key) { __builtin_trap() /* STUB: not implemented */; }

void PlatformThreadLocalStorage::FreeTLS(TLSKey key) { __builtin_trap() /* STUB: not implemented */; }

void* PlatformThreadLocalStorage::GetTLSValue(TLSKey key) { __builtin_trap() /* STUB: not implemented */; }

void PlatformThreadLocalStorage::SetTLSValue(TLSKey key, void* value) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace internal

}  // namespace butil
