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

#include "mcpack2pb/serializer.h"

namespace mcpack2pb {

const static OutputStream::Area INVALID_AREA(butil::LINKER_INITIALIZED);

// Binary head before fixed-size types.
struct FieldFixedHead {
public:
    void set_type(uint8_t type) { __builtin_trap() /* STUB: not implemented */; }
    uint8_t type() const { __builtin_trap() /* STUB: not implemented */; }
    size_t name_offset() const { __builtin_trap() /* STUB: not implemented */; }
    size_t name_size() const { __builtin_trap() /* STUB: not implemented */; }
    void set_name_size(size_t name_size) { __builtin_trap() /* STUB: not implemented */; }
    size_t value_offset() const { __builtin_trap() /* STUB: not implemented */; }
    size_t value_size() const { __builtin_trap() /* STUB: not implemented */; }
    size_t full_size() const { __builtin_trap() /* STUB: not implemented */; }
public:// NOTE(gejun): initializer requires public members.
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

// Binary head before items of array/object except isomorphic array.
struct ItemsHead {
    uint32_t item_count;
} __attribute__((__packed__));

// Assert type sizes:
BAIDU_CASSERT(sizeof(FieldFixedHead) == 2, size_assert);
BAIDU_CASSERT(sizeof(FieldShortHead) == 3, size_assert);
BAIDU_CASSERT(sizeof(FieldLongHead) == 6, size_assert);
BAIDU_CASSERT(sizeof(ItemsHead) == 4, size_assert);

template<typename T> struct GetFieldType {};

template<> struct GetFieldType<int8_t> {
    static const FieldType value = FIELD_INT8;
};
template<> struct GetFieldType<int16_t> {
    static const FieldType value = FIELD_INT16;
};
template<> struct GetFieldType<int32_t> {
    static const FieldType value = FIELD_INT32;
};
template<> struct GetFieldType<int64_t> {
    static const FieldType value = FIELD_INT64;
};
template<> struct GetFieldType<uint8_t> {
    static const FieldType value = FIELD_UINT8;
};
template<> struct GetFieldType<uint16_t> {
    static const FieldType value = FIELD_UINT16;
};
template<> struct GetFieldType<uint32_t> {
    static const FieldType value = FIELD_UINT32;
};
template<> struct GetFieldType<uint64_t> {
    static const FieldType value = FIELD_UINT64;
};
template<> struct GetFieldType<float> {
    static const FieldType value = FIELD_FLOAT;
};
template<> struct GetFieldType<double> {
    static const FieldType value = FIELD_DOUBLE;
};
template<> struct GetFieldType<bool> {
    static const FieldType value = FIELD_BOOL;
};

void Serializer::GroupInfo::print(std::ostream& os) const { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const Serializer::GroupInfo& gi) { __builtin_trap() /* STUB: not implemented */; }
    
Serializer::Serializer(OutputStream* stream)
    : _stream(stream)
    , _ndepth(0)
    , _group_info_more(NULL) { __builtin_trap() /* STUB: not implemented */; }

Serializer::~Serializer() { __builtin_trap() /* STUB: not implemented */; }

void add_pending_nulls(OutputStream* stream,
                       Serializer::GroupInfo& group_info);

inline bool object_add_item(Serializer::GroupInfo & group_info,
                            const StringWrapper& name) { __builtin_trap() /* STUB: not implemented */; }

inline bool array_add_item(OutputStream* stream,
                           Serializer::GroupInfo & group_info,
                           FieldType item_type,
                           uint32_t n) { __builtin_trap() /* STUB: not implemented */; }

//=========================
//adding primitive types

template <typename T>
struct FixedHeadAndValue {
    FieldFixedHead head;
    T value;
} __attribute__((__packed__));

template <typename T>
inline void add_primitive(
    OutputStream* stream, Serializer::GroupInfo & group_info, T value) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline void add_primitive(OutputStream* stream,
                          Serializer::GroupInfo & group_info,
                          const StringWrapper& name,
                          T value) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline void add_primitives(OutputStream* stream,
                           Serializer::GroupInfo & group_info,
                           const T* values, size_t n) { __builtin_trap() /* STUB: not implemented */; }

void Serializer::add_int8(const StringWrapper& name, int8_t value)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_int16(const StringWrapper& name, int16_t value)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_int32(const StringWrapper& name, int32_t value)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_int64(const StringWrapper& name, int64_t value)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_uint8(const StringWrapper& name, uint8_t value)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_uint16(const StringWrapper& name, uint16_t value)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_uint32(const StringWrapper& name, uint32_t value)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_uint64(const StringWrapper& name, uint64_t value)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_bool(const StringWrapper& name, bool value)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_float(const StringWrapper& name, float value)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_double(const StringWrapper& name, double value)
{ __builtin_trap() /* STUB: not implemented */; }

void Serializer::add_int8(int8_t value)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_int16(int16_t value)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_int32(int32_t value)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_int64(int64_t value)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_uint8(uint8_t value)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_uint16(uint16_t value)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_uint32(uint32_t value)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_uint64(uint64_t value)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_bool(bool value)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_float(float value)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_double(double value)
{ __builtin_trap() /* STUB: not implemented */; }

void Serializer::add_multiple_int8(const int8_t* values, size_t count)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_multiple_int16(const int16_t* values, size_t count)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_multiple_int32(const int32_t* values, size_t count)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_multiple_int64(const int64_t* values, size_t count)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_multiple_uint8(const uint8_t* values, size_t count)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_multiple_uint16(const uint16_t* values, size_t count)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_multiple_uint32(const uint32_t* values, size_t count)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_multiple_uint64(const uint64_t* values, size_t count)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_multiple_bool(const bool* values, size_t count)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_multiple_float(const float* values, size_t count)
{ __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_multiple_double(const double* values, size_t count)
{ __builtin_trap() /* STUB: not implemented */; }

// ==================
// append string/raw

inline void add_binary_internal(OutputStream* stream,
                            Serializer::GroupInfo & group_info,
                            const butil::StringPiece& value,
                            FieldType type) { __builtin_trap() /* STUB: not implemented */; }

inline void add_binary_internal(OutputStream* stream,
                             Serializer::GroupInfo & group_info,
                             const StringWrapper& name,
                             const butil::StringPiece& value,
                             FieldType type) { __builtin_trap() /* STUB: not implemented */; }

void Serializer::add_string(const StringWrapper& name, const StringWrapper& s) { __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_string(const StringWrapper& s) { __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_binary(const StringWrapper& name,
                         const std::string& data) { __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_binary(const StringWrapper& name,
                         const void* data, size_t n) { __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_binary(const std::string& data) { __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_binary(const void* data, size_t n) { __builtin_trap() /* STUB: not implemented */; }

// ===============
// append null.

inline void add_null_internal(OutputStream* stream,
                              Serializer::GroupInfo& group_info) { __builtin_trap() /* STUB: not implemented */; }

struct NullLayout {
    FieldFixedHead head;
    char zero;
} __attribute__((__packed__));

#define MCPACK_NULL_INITIALIZER {{FIELD_NULL,0},0}
#define MCPACK_NULL_ARRAY_INITIALIZER_4                     \
    MCPACK_NULL_INITIALIZER, MCPACK_NULL_INITIALIZER,       \
    MCPACK_NULL_INITIALIZER, MCPACK_NULL_INITIALIZER
#define MCPACK_NULL_ARRAY_INITIALIZER_16                                \
    MCPACK_NULL_ARRAY_INITIALIZER_4, MCPACK_NULL_ARRAY_INITIALIZER_4,   \
    MCPACK_NULL_ARRAY_INITIALIZER_4, MCPACK_NULL_ARRAY_INITIALIZER_4
#define MCPACK_NULL_ARRAY_INITIALIZER_64                                \
    MCPACK_NULL_ARRAY_INITIALIZER_16, MCPACK_NULL_ARRAY_INITIALIZER_16,   \
    MCPACK_NULL_ARRAY_INITIALIZER_16, MCPACK_NULL_ARRAY_INITIALIZER_16

static NullLayout s_null_array[] = {MCPACK_NULL_ARRAY_INITIALIZER_64};

// no inline. inline makes branches in array_add_item worse.
void add_pending_nulls(OutputStream* stream,
                       Serializer::GroupInfo& group_info) { __builtin_trap() /* STUB: not implemented */; }

inline void add_null_internal(OutputStream* stream,
                              Serializer::GroupInfo & group_info,
                              const StringWrapper& name) { __builtin_trap() /* STUB: not implemented */; }

void Serializer::add_null(const StringWrapper& name) { __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_null() { __builtin_trap() /* STUB: not implemented */; }

// ===============
// append empty_array.

struct ArrayHead {
    FieldLongHead head;
    ItemsHead items_head;
} __attribute__((__packed__));

struct ObjectHead {
    FieldLongHead head;
    ItemsHead fields_head;
} __attribute__((__packed__));


inline void add_empty_array_internal(OutputStream* stream,
                                    Serializer::GroupInfo& group_info) { __builtin_trap() /* STUB: not implemented */; }

inline void add_empty_array_internal(OutputStream* stream,
                                     Serializer::GroupInfo & group_info,
                                     const StringWrapper& name) { __builtin_trap() /* STUB: not implemented */; }

void Serializer::add_empty_array(const StringWrapper& name) { __builtin_trap() /* STUB: not implemented */; }
void Serializer::add_empty_array() { __builtin_trap() /* STUB: not implemented */; }

// =========================
// append array/object

void Serializer::begin_object_internal() { __builtin_trap() /* STUB: not implemented */; }

void Serializer::begin_object_internal(const StringWrapper& name) { __builtin_trap() /* STUB: not implemented */; }

inline void pop_group_info(int & ndepth) { __builtin_trap() /* STUB: not implemented */; }

void Serializer::end_object_internal(bool objectisoarray) { __builtin_trap() /* STUB: not implemented */; }

void Serializer::begin_array_internal(FieldType item_type, bool compack) { __builtin_trap() /* STUB: not implemented */; }

void Serializer::begin_array_internal(const StringWrapper& name,
                                      FieldType item_type,
                                      bool compack) { __builtin_trap() /* STUB: not implemented */; }

void Serializer::end_array() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace mcpack2pb
