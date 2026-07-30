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

// Date: Thu Nov 22 13:57:56 CST 2012

#include "butil/macros.h"
#include "butil/zero_copy_stream_as_streambuf.h"

namespace butil {

BAIDU_CASSERT(sizeof(std::streambuf::char_type) == sizeof(char),
              only_support_char);

int ZeroCopyStreamAsStreamBuf::overflow(int ch) { __builtin_trap() /* STUB: not implemented */; }

int ZeroCopyStreamAsStreamBuf::sync() { __builtin_trap() /* STUB: not implemented */; }

ZeroCopyStreamAsStreamBuf::~ZeroCopyStreamAsStreamBuf() { __builtin_trap() /* STUB: not implemented */; }

void ZeroCopyStreamAsStreamBuf::shrink() { __builtin_trap() /* STUB: not implemented */; }

std::streampos ZeroCopyStreamAsStreamBuf::seekoff(
    std::streamoff off,
    std::ios_base::seekdir way,
    std::ios_base::openmode which) { __builtin_trap() /* STUB: not implemented */; }


}  // namespace butil
