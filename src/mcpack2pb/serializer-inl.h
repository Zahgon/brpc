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

#ifndef MCPACK2PB_MCPACK_SERIALIZER_INL_H
#define MCPACK2PB_MCPACK_SERIALIZER_INL_H

void* fast_memcpy(void *__restrict dest, const void *__restrict src, size_t n);

namespace mcpack2pb {

inline OutputStream::Area::Area(const Area& rhs) 
    : _addr1(rhs._addr1)
    , _addr2(rhs._addr2)
    , _size1(rhs._size1)
    , _size2(rhs._size2)
    , _addional_area(NULL) { __builtin_trap() /* STUB: not implemented */; }

inline OutputStream::Area::~Area() { __builtin_trap() /* STUB: not implemented */; }

inline OutputStream::Area& OutputStream::Area::operator=(const OutputStream::Area& rhs) { __builtin_trap() /* STUB: not implemented */; }

inline void OutputStream::Area::add(void* data, size_t n) { __builtin_trap() /* STUB: not implemented */; }

inline void OutputStream::Area::assign(const void* data) const { __builtin_trap() /* STUB: not implemented */; }

inline void OutputStream::done() { __builtin_trap() /* STUB: not implemented */; }

inline void OutputStream::append(const void* data, int n) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline void OutputStream::append_packed_pod(const T& packed_pod) { __builtin_trap() /* STUB: not implemented */; }

inline void OutputStream::push_back(char c) { __builtin_trap() /* STUB: not implemented */; }

inline void* OutputStream::skip_continuous(int n) { __builtin_trap() /* STUB: not implemented */; }

inline OutputStream::Area OutputStream::reserve(int n) { __builtin_trap() /* STUB: not implemented */; }

inline void OutputStream::assign(const Area& area, const void* data) { __builtin_trap() /* STUB: not implemented */; }

inline void OutputStream::backup(int n) { __builtin_trap() /* STUB: not implemented */; }

inline Serializer::GroupInfo* Serializer::push_group_info() { __builtin_trap() /* STUB: not implemented */; }

inline Serializer::GroupInfo& Serializer::peek_group_info() { __builtin_trap() /* STUB: not implemented */; }

inline void Serializer::add_multiple_int8(const uint8_t* values, size_t count) { __builtin_trap() /* STUB: not implemented */; }
inline void Serializer::add_multiple_int16(const uint16_t* values, size_t count) { __builtin_trap() /* STUB: not implemented */; }
inline void Serializer::add_multiple_int32(const uint32_t* values, size_t count) { __builtin_trap() /* STUB: not implemented */; }
inline void Serializer::add_multiple_int64(const uint64_t* values, size_t count) { __builtin_trap() /* STUB: not implemented */; }

inline void Serializer::add_multiple_uint8(const int8_t* values, size_t count) { __builtin_trap() /* STUB: not implemented */; }
inline void Serializer::add_multiple_uint16(const int16_t* values, size_t count) { __builtin_trap() /* STUB: not implemented */; }
inline void Serializer::add_multiple_uint32(const int32_t* values, size_t count) { __builtin_trap() /* STUB: not implemented */; }
inline void Serializer::add_multiple_uint64(const int64_t* values, size_t count) { __builtin_trap() /* STUB: not implemented */; }

inline void Serializer::begin_mcpack_array(const StringWrapper& name, FieldType item_type)
{ __builtin_trap() /* STUB: not implemented */; }

inline void Serializer::begin_mcpack_array(FieldType item_type)
{ __builtin_trap() /* STUB: not implemented */; }

inline void Serializer::begin_compack_array(const StringWrapper& name, FieldType item_type)
{ __builtin_trap() /* STUB: not implemented */; }

inline void Serializer::begin_compack_array(FieldType item_type)
{ __builtin_trap() /* STUB: not implemented */; }

inline void Serializer::begin_object(const StringWrapper& name)
{ __builtin_trap() /* STUB: not implemented */; }

inline void Serializer::begin_object()
{ __builtin_trap() /* STUB: not implemented */; }

inline void Serializer::end_object()
{ __builtin_trap() /* STUB: not implemented */; }

inline void Serializer::end_object_iso()
{ __builtin_trap() /* STUB: not implemented */; }

}  // namespace mcpack2pb

#endif  // MCPACK2PB_MCPACK_SERIALIZER_INL_H
