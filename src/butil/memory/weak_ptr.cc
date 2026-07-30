// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/memory/weak_ptr.h"

namespace butil {
namespace internal {

WeakReference::Flag::Flag() : is_valid_(true) { __builtin_trap() /* STUB: not implemented */; }

void WeakReference::Flag::Invalidate() { __builtin_trap() /* STUB: not implemented */; }

bool WeakReference::Flag::IsValid() const { __builtin_trap() /* STUB: not implemented */; }

WeakReference::Flag::~Flag() { __builtin_trap() /* STUB: not implemented */; }

WeakReference::WeakReference() { __builtin_trap() /* STUB: not implemented */; }

WeakReference::WeakReference(const Flag* flag) : flag_(flag) { __builtin_trap() /* STUB: not implemented */; }

WeakReference::~WeakReference() { __builtin_trap() /* STUB: not implemented */; }

bool WeakReference::is_valid() const { __builtin_trap() /* STUB: not implemented */; }

WeakReferenceOwner::WeakReferenceOwner() { __builtin_trap() /* STUB: not implemented */; }

WeakReferenceOwner::~WeakReferenceOwner() { __builtin_trap() /* STUB: not implemented */; }

WeakReference WeakReferenceOwner::GetRef() const { __builtin_trap() /* STUB: not implemented */; }

void WeakReferenceOwner::Invalidate() { __builtin_trap() /* STUB: not implemented */; }

WeakPtrBase::WeakPtrBase() { __builtin_trap() /* STUB: not implemented */; }

WeakPtrBase::~WeakPtrBase() { __builtin_trap() /* STUB: not implemented */; }

WeakPtrBase::WeakPtrBase(const WeakReference& ref) : ref_(ref) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace internal
}  // namespace butil
