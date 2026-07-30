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

// Date: Mon. Apr. 18 19:52:34 CST 2011

#include <limits.h>

#ifndef BUTIL_STRING_SPLITTER_INL_H
#define BUTIL_STRING_SPLITTER_INL_H

namespace butil {

StringSplitter::StringSplitter(const char* str_begin,
                               const char* str_end,
                               const char sep,
                               EmptyFieldAction action)
    : _head(str_begin)
    , _str_tail(str_end)
    , _sep(sep)
    , _empty_field_action(action) { __builtin_trap() /* STUB: not implemented */; }

StringSplitter::StringSplitter(const char* str, char sep,
                               EmptyFieldAction action)
    : StringSplitter(str, NULL, sep, action) { __builtin_trap() /* STUB: not implemented */; }

StringSplitter::StringSplitter(const StringPiece& input, char sep,
                               EmptyFieldAction action)
    : StringSplitter(input.data(), input.data() + input.length(), sep, action) { __builtin_trap() /* STUB: not implemented */; }

void StringSplitter::init() { __builtin_trap() /* STUB: not implemented */; }

StringSplitter& StringSplitter::operator++() { __builtin_trap() /* STUB: not implemented */; }

StringSplitter StringSplitter::operator++(int) { __builtin_trap() /* STUB: not implemented */; }

StringSplitter::operator const void*() const { __builtin_trap() /* STUB: not implemented */; }

const char* StringSplitter::field() const { __builtin_trap() /* STUB: not implemented */; }

size_t StringSplitter::length() const { __builtin_trap() /* STUB: not implemented */; }

StringPiece StringSplitter::field_sp() const { __builtin_trap() /* STUB: not implemented */; }

bool StringSplitter::not_end(const char* p) const { __builtin_trap() /* STUB: not implemented */; }

int StringSplitter::to_int8(int8_t* pv) const { __builtin_trap() /* STUB: not implemented */; }

int StringSplitter::to_uint8(uint8_t* pv) const { __builtin_trap() /* STUB: not implemented */; }

int StringSplitter::to_int(int* pv) const { __builtin_trap() /* STUB: not implemented */; }

int StringSplitter::to_uint(unsigned int* pv) const { __builtin_trap() /* STUB: not implemented */; }

int StringSplitter::to_long(long* pv) const { __builtin_trap() /* STUB: not implemented */; }

int StringSplitter::to_ulong(unsigned long* pv) const { __builtin_trap() /* STUB: not implemented */; }

int StringSplitter::to_longlong(long long* pv) const { __builtin_trap() /* STUB: not implemented */; }

int StringSplitter::to_ulonglong(unsigned long long* pv) const { __builtin_trap() /* STUB: not implemented */; }

int StringSplitter::to_float(float* pv) const { __builtin_trap() /* STUB: not implemented */; }

int StringSplitter::to_double(double* pv) const { __builtin_trap() /* STUB: not implemented */; }

StringMultiSplitter::StringMultiSplitter (
    const char* str, const char* seps, EmptyFieldAction action)
    : _head(str)
    , _str_tail(NULL)
    , _seps(seps)
    , _empty_field_action(action) { __builtin_trap() /* STUB: not implemented */; }

StringMultiSplitter::StringMultiSplitter (
    const char* str_begin, const char* str_end,
    const char* seps, EmptyFieldAction action)
    : _head(str_begin)
    , _str_tail(str_end)
    , _seps(seps)
    , _empty_field_action(action) { __builtin_trap() /* STUB: not implemented */; }

void StringMultiSplitter::init() { __builtin_trap() /* STUB: not implemented */; }

StringMultiSplitter& StringMultiSplitter::operator++() { __builtin_trap() /* STUB: not implemented */; }

StringMultiSplitter StringMultiSplitter::operator++(int) { __builtin_trap() /* STUB: not implemented */; }

bool StringMultiSplitter::is_sep(char c) const { __builtin_trap() /* STUB: not implemented */; }

StringMultiSplitter::operator const void*() const { __builtin_trap() /* STUB: not implemented */; }

const char* StringMultiSplitter::field() const { __builtin_trap() /* STUB: not implemented */; }

size_t StringMultiSplitter::length() const { __builtin_trap() /* STUB: not implemented */; }

StringPiece StringMultiSplitter::field_sp() const { __builtin_trap() /* STUB: not implemented */; }

bool StringMultiSplitter::not_end(const char* p) const { __builtin_trap() /* STUB: not implemented */; }

int StringMultiSplitter::to_int8(int8_t* pv) const { __builtin_trap() /* STUB: not implemented */; }

int StringMultiSplitter::to_uint8(uint8_t* pv) const { __builtin_trap() /* STUB: not implemented */; }

int StringMultiSplitter::to_int(int* pv) const { __builtin_trap() /* STUB: not implemented */; }

int StringMultiSplitter::to_uint(unsigned int* pv) const { __builtin_trap() /* STUB: not implemented */; }

int StringMultiSplitter::to_long(long* pv) const { __builtin_trap() /* STUB: not implemented */; }

int StringMultiSplitter::to_ulong(unsigned long* pv) const { __builtin_trap() /* STUB: not implemented */; }

int StringMultiSplitter::to_longlong(long long* pv) const { __builtin_trap() /* STUB: not implemented */; }

int StringMultiSplitter::to_ulonglong(unsigned long long* pv) const { __builtin_trap() /* STUB: not implemented */; }

int StringMultiSplitter::to_float(float* pv) const { __builtin_trap() /* STUB: not implemented */; }

int StringMultiSplitter::to_double(double* pv) const { __builtin_trap() /* STUB: not implemented */; }

void KeyValuePairsSplitter::UpdateDelimiterPosition() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil

#endif  // BUTIL_STRING_SPLITTER_INL_H
