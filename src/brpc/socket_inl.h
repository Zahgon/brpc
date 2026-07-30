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

// This file contains inlined implementation of socket.h

#ifndef BRPC_SOCKET_INL_H
#define BRPC_SOCKET_INL_H


namespace brpc {

inline bool Socket::MoreReadEvents(int* progress) { __builtin_trap() /* STUB: not implemented */; }

inline void Socket::SetLogOff() { __builtin_trap() /* STUB: not implemented */; }

inline bool Socket::IsAvailable() const { __builtin_trap() /* STUB: not implemented */; }

static const uint32_t EOF_FLAG = (1 << 31);

inline void Socket::PostponeEOF() { __builtin_trap() /* STUB: not implemented */; }

inline void Socket::CheckEOF() { __builtin_trap() /* STUB: not implemented */; }

inline void Socket::CheckEOFInternal() { __builtin_trap() /* STUB: not implemented */; }

inline void Socket::SetEOF() { __builtin_trap() /* STUB: not implemented */; }

inline void Socket::reset_parsing_context(Destroyable* new_context) { __builtin_trap() /* STUB: not implemented */; }

inline Destroyable* Socket::release_parsing_context() { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
bool Socket::initialize_parsing_context(T** ctx) { __builtin_trap() /* STUB: not implemented */; }

// NOTE: Push/Pop may be called from different threads simultaneously.
inline void Socket::PushPipelinedInfo(const PipelinedInfo& pi) { __builtin_trap() /* STUB: not implemented */; }

inline bool Socket::PopPipelinedInfo(PipelinedInfo* info) { __builtin_trap() /* STUB: not implemented */; }

inline void Socket::GivebackPipelinedInfo(const PipelinedInfo& pi) { __builtin_trap() /* STUB: not implemented */; }

inline bool Socket::ValidFileDescriptor(int fd) { __builtin_trap() /* STUB: not implemented */; }

inline Socket::SharedPart* Socket::GetSharedPart() const { __builtin_trap() /* STUB: not implemented */; }

inline Socket::SharedPart* Socket::GetOrNewSharedPart() { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc


#endif  // BRPC_SOCKET_INL_H
