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


#ifndef BRPC_AMF_INL_H
#define BRPC_AMF_INL_H

void* fast_memcpy(void *__restrict dest, const void *__restrict src, size_t n);


namespace brpc {

inline size_t AMFInputStream::cutn(void* out, size_t n) { __builtin_trap() /* STUB: not implemented */; }

inline bool AMFInputStream::check_emptiness() { __builtin_trap() /* STUB: not implemented */; }

inline size_t AMFInputStream::cut_u8(uint8_t* val) { __builtin_trap() /* STUB: not implemented */; }

inline size_t AMFInputStream::cut_u16(uint16_t* val) { __builtin_trap() /* STUB: not implemented */; }

inline size_t AMFInputStream::cut_u32(uint32_t* val) { __builtin_trap() /* STUB: not implemented */; }

inline size_t AMFInputStream::cut_u64(uint64_t* val) { __builtin_trap() /* STUB: not implemented */; }

inline void AMFOutputStream::done() { __builtin_trap() /* STUB: not implemented */; }

inline void AMFOutputStream::putn(const void* data, int n) { __builtin_trap() /* STUB: not implemented */; }

inline void AMFOutputStream::put_u8(uint8_t val) { __builtin_trap() /* STUB: not implemented */; }

inline void AMFOutputStream::put_u16(uint16_t val) { __builtin_trap() /* STUB: not implemented */; }

inline void AMFOutputStream::put_u32(uint32_t val) { __builtin_trap() /* STUB: not implemented */; }

inline void AMFOutputStream::put_u64(uint64_t val) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc


#endif  // BRPC_AMF_INL_H
