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

// Date: Mon Feb  9 15:04:03 CST 2015

#include <stdio.h>
#include "butil/status.h"

namespace butil {

inline size_t status_size(size_t message_size) { __builtin_trap() /* STUB: not implemented */; }

int Status::set_errorv(int c, const char* fmt, va_list args) { __builtin_trap() /* STUB: not implemented */; }

int Status::set_error(int c, const butil::StringPiece& error_msg) { __builtin_trap() /* STUB: not implemented */; }

Status::State* Status::copy_state(const State* s) { __builtin_trap() /* STUB: not implemented */; };

std::string Status::error_str() const { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
