// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/memory/ref_counted_memory.h"

#include <stdlib.h>

#include "butil/logging.h"

namespace butil {

bool RefCountedMemory::Equals(
    const scoped_refptr<RefCountedMemory>& other) const { __builtin_trap() /* STUB: not implemented */; }

RefCountedMemory::RefCountedMemory() { __builtin_trap() /* STUB: not implemented */; }

RefCountedMemory::~RefCountedMemory() { __builtin_trap() /* STUB: not implemented */; }

const unsigned char* RefCountedStaticMemory::front() const { __builtin_trap() /* STUB: not implemented */; }

size_t RefCountedStaticMemory::size() const { __builtin_trap() /* STUB: not implemented */; }

RefCountedStaticMemory::~RefCountedStaticMemory() { __builtin_trap() /* STUB: not implemented */; }

RefCountedBytes::RefCountedBytes() { __builtin_trap() /* STUB: not implemented */; }

RefCountedBytes::RefCountedBytes(const std::vector<unsigned char>& initializer)
    : data_(initializer) { __builtin_trap() /* STUB: not implemented */; }

RefCountedBytes::RefCountedBytes(const unsigned char* p, size_t size)
    : data_(p, p + size) { __builtin_trap() /* STUB: not implemented */; }

RefCountedBytes* RefCountedBytes::TakeVector(
    std::vector<unsigned char>* to_destroy) { __builtin_trap() /* STUB: not implemented */; }

const unsigned char* RefCountedBytes::front() const { __builtin_trap() /* STUB: not implemented */; }

size_t RefCountedBytes::size() const { __builtin_trap() /* STUB: not implemented */; }

RefCountedBytes::~RefCountedBytes() { __builtin_trap() /* STUB: not implemented */; }

RefCountedString::RefCountedString() { __builtin_trap() /* STUB: not implemented */; }

RefCountedString::~RefCountedString() { __builtin_trap() /* STUB: not implemented */; }

// static
RefCountedString* RefCountedString::TakeString(std::string* to_destroy) { __builtin_trap() /* STUB: not implemented */; }

const unsigned char* RefCountedString::front() const { __builtin_trap() /* STUB: not implemented */; }

size_t RefCountedString::size() const { __builtin_trap() /* STUB: not implemented */; }

RefCountedMallocedMemory::RefCountedMallocedMemory(
    void* data, size_t length)
    : data_(reinterpret_cast<unsigned char*>(data)), length_(length) { __builtin_trap() /* STUB: not implemented */; }

const unsigned char* RefCountedMallocedMemory::front() const { __builtin_trap() /* STUB: not implemented */; }

size_t RefCountedMallocedMemory::size() const { __builtin_trap() /* STUB: not implemented */; }

RefCountedMallocedMemory::~RefCountedMallocedMemory() { __builtin_trap() /* STUB: not implemented */; }

}  //  namespace butil
