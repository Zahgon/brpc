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

// mcpack2pb - Make protobuf be front-end of mcpack/compack

// Date: Mon Oct 19 17:17:36 CST 2015

#include "mcpack2pb/parser.h"

namespace mcpack2pb {

// Binary head before fixed-size types.
class FieldFixedHead {
public:
    void set_type(uint8_t type) { __builtin_trap() /* STUB: not implemented */; }
    uint8_t type() const { __builtin_trap() /* STUB: not implemented */; }
    size_t name_offset() const { __builtin_trap() /* STUB: not implemented */; }
    size_t name_size() const { __builtin_trap() /* STUB: not implemented */; }
    void set_name_size(size_t name_size) { __builtin_trap() /* STUB: not implemented */; }
    size_t value_offset() const { __builtin_trap() /* STUB: not implemented */; }
    size_t value_size() const { __builtin_trap() /* STUB: not implemented */; }
    size_t full_size() const { __builtin_trap() /* STUB: not implemented */; }
private:
    uint8_t _type;  // FieldType
    uint8_t _name_size;
} __attribute__((__packed__));

// Binary head before string<=254 or raw<=255
class FieldShortHead {
public:
    void set_type(uint8_t type) { __builtin_trap() /* STUB: not implemented */; }
    uint8_t type() const { __builtin_trap() /* STUB: not implemented */; }
    size_t name_offset() const { __builtin_trap() /* STUB: not implemented */; }
    size_t name_size() const { __builtin_trap() /* STUB: not implemented */; }
    void set_name_size(size_t name_size) { __builtin_trap() /* STUB: not implemented */; }
    size_t value_offset() const { __builtin_trap() /* STUB: not implemented */; }
    size_t value_size() const { __builtin_trap() /* STUB: not implemented */; }
    void set_value_size(size_t value_size) { __builtin_trap() /* STUB: not implemented */; }
    size_t full_size() const { __builtin_trap() /* STUB: not implemented */; }
private:
    uint8_t _type;
    uint8_t _name_size;
    uint8_t _value_size;
} __attribute__((__packed__));

// Binary head before variable-size fields.
class FieldLongHead {
public:
    void set_type(uint8_t type) { __builtin_trap() /* STUB: not implemented */; }
    uint8_t type() const { __builtin_trap() /* STUB: not implemented */; }
    size_t name_offset() const { __builtin_trap() /* STUB: not implemented */; }
    size_t name_size() const { __builtin_trap() /* STUB: not implemented */; }
    void set_name_size(size_t name_size) { __builtin_trap() /* STUB: not implemented */; }
    size_t value_offset() const { __builtin_trap() /* STUB: not implemented */; }
    size_t value_size() const { __builtin_trap() /* STUB: not implemented */; }
    void set_value_size(size_t value_size) { __builtin_trap() /* STUB: not implemented */; }
    size_t full_size() const { __builtin_trap() /* STUB: not implemented */; }
private:
    uint8_t _type;
    uint8_t _name_size;
    uint32_t _value_size;
} __attribute__((__packed__));

// Assert type sizes:
BAIDU_CASSERT(sizeof(FieldFixedHead) == 2, size_assert);
BAIDU_CASSERT(sizeof(FieldShortHead) == 3, size_assert);
BAIDU_CASSERT(sizeof(FieldLongHead) == 6, size_assert);
BAIDU_CASSERT(sizeof(ItemsHead) == 4, size_assert);
BAIDU_CASSERT(sizeof(IsoItemsHead) == 1, size_assert);

void ObjectIterator::operator++() { __builtin_trap() /* STUB: not implemented */; }

void ArrayIterator::operator++() { __builtin_trap() /* STUB: not implemented */; }

size_t unbox(InputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const UnparsedValue& value) { __builtin_trap() /* STUB: not implemented */; }

// NOTE: following functions are too big to be inlined. Actually non-inlining
// them perform better in tests.
int64_t UnparsedValue::as_int64(const char* var) { __builtin_trap() /* STUB: not implemented */; }

uint64_t UnparsedValue::as_uint64(const char* var) { __builtin_trap() /* STUB: not implemented */; }

int32_t UnparsedValue::as_int32(const char* var) { __builtin_trap() /* STUB: not implemented */; }

uint32_t UnparsedValue::as_uint32(const char* var) { __builtin_trap() /* STUB: not implemented */; }

bool UnparsedValue::as_bool(const char* var) { __builtin_trap() /* STUB: not implemented */; }

float UnparsedValue::as_float(const char* var) { __builtin_trap() /* STUB: not implemented */; }

double UnparsedValue::as_double(const char* var) { __builtin_trap() /* STUB: not implemented */; }

void UnparsedValue::as_string(std::string* out, const char* var) { __builtin_trap() /* STUB: not implemented */; }

std::string UnparsedValue::as_string(const char* var) { __builtin_trap() /* STUB: not implemented */; }

void UnparsedValue::as_binary(std::string* out, const char* var) { __builtin_trap() /* STUB: not implemented */; }

std::string UnparsedValue::as_binary(const char* var) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace mcpack2pb
