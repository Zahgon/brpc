// Copyright 2014 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/big_endian.h"

#include "butil/strings/string_piece.h"

namespace butil {

BigEndianReader::BigEndianReader(const char* buf, size_t len)
    : ptr_(buf), end_(ptr_ + len) { __builtin_trap() /* STUB: not implemented */; }

bool BigEndianReader::Skip(size_t len) { __builtin_trap() /* STUB: not implemented */; }

bool BigEndianReader::ReadBytes(void* out, size_t len) { __builtin_trap() /* STUB: not implemented */; }

bool BigEndianReader::ReadPiece(butil::StringPiece* out, size_t len) { __builtin_trap() /* STUB: not implemented */; }

template<typename T>
bool BigEndianReader::Read(T* value) { __builtin_trap() /* STUB: not implemented */; }

bool BigEndianReader::ReadU8(uint8_t* value) { __builtin_trap() /* STUB: not implemented */; }

bool BigEndianReader::ReadU16(uint16_t* value) { __builtin_trap() /* STUB: not implemented */; }

bool BigEndianReader::ReadU32(uint32_t* value) { __builtin_trap() /* STUB: not implemented */; }

BigEndianWriter::BigEndianWriter(char* buf, size_t len)
    : ptr_(buf), end_(ptr_ + len) { __builtin_trap() /* STUB: not implemented */; }

bool BigEndianWriter::Skip(size_t len) { __builtin_trap() /* STUB: not implemented */; }

bool BigEndianWriter::WriteBytes(const void* buf, size_t len) { __builtin_trap() /* STUB: not implemented */; }

template<typename T>
bool BigEndianWriter::Write(T value) { __builtin_trap() /* STUB: not implemented */; }

bool BigEndianWriter::WriteU8(uint8_t value) { __builtin_trap() /* STUB: not implemented */; }

bool BigEndianWriter::WriteU16(uint16_t value) { __builtin_trap() /* STUB: not implemented */; }

bool BigEndianWriter::WriteU32(uint32_t value) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
