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

#ifndef MCPACK2PB_MCPACK_PARSER_INL_H
#define MCPACK2PB_MCPACK_PARSER_INL_H

namespace mcpack2pb {

// Binary head before items of array/object except isomorphic array.
struct ItemsHead {
    uint32_t item_count;
} __attribute__((__packed__));

inline size_t InputStream::popn(size_t n) { __builtin_trap() /* STUB: not implemented */; }
    
inline size_t InputStream::cutn(void* out, size_t n) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline size_t InputStream::cut_packed_pod(T* packed_pod) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline T InputStream::cut_packed_pod() { __builtin_trap() /* STUB: not implemented */; }
    
inline butil::StringPiece InputStream::ref_cut(std::string* aux, size_t n) { __builtin_trap() /* STUB: not implemented */; }

inline uint8_t InputStream::peek1() { __builtin_trap() /* STUB: not implemented */; }

// Binary head before items of isomorphic array.
struct IsoItemsHead {
    uint8_t type;
} __attribute__((__packed__));

inline ObjectIterator UnparsedValue::as_object() { __builtin_trap() /* STUB: not implemented */; }

inline ArrayIterator UnparsedValue::as_array() { __builtin_trap() /* STUB: not implemented */; }

inline ISOArrayIterator UnparsedValue::as_iso_array() { __builtin_trap() /* STUB: not implemented */; }

inline void ObjectIterator::init(InputStream* stream, size_t size) { __builtin_trap() /* STUB: not implemented */; }

inline void ArrayIterator::init(InputStream* stream, size_t size) { __builtin_trap() /* STUB: not implemented */; }

inline void ISOArrayIterator::init(InputStream* stream, size_t size) { __builtin_trap() /* STUB: not implemented */; }

inline void ISOArrayIterator::operator++() { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline T ISOArrayIterator::as_integer() const { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
inline T ISOArrayIterator::as_fp() const { __builtin_trap() /* STUB: not implemented */; }

}  // namespace mcpack2pb

#endif  // MCPACK2PB_MCPACK_PARSER_INL_H
