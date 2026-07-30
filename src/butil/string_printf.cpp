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

#include <stdio.h>                               // vsnprintf
#include <string.h>                              // strlen
#include "butil/string_printf.h"

namespace butil {

// Copyright 2012 Facebook, Inc.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//   http://www.apache.org/licenses/LICENSE-2.0
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

namespace {
inline int string_printf_impl(std::string& output, const char* format,
                              va_list args) { __builtin_trap() /* STUB: not implemented */; }

inline int string_printf_impl(std::string& output,  size_t hint,
                              const char* format, va_list args) { __builtin_trap() /* STUB: not implemented */; }
}  // end anonymous namespace

std::string string_printf(const char* format, ...) { __builtin_trap() /* STUB: not implemented */; }

std::string string_printf(size_t hint_size, const char* format, ...) { __builtin_trap() /* STUB: not implemented */; }

// Basic declarations; allow for parameters of strings and string
// pieces to be specified.
int string_appendf(std::string* output, const char* format, ...) { __builtin_trap() /* STUB: not implemented */; }

int string_vappendf(std::string* output, const char* format, va_list args) { __builtin_trap() /* STUB: not implemented */; }

int string_printf(std::string* output, const char* format, ...) { __builtin_trap() /* STUB: not implemented */; };

int string_vprintf(std::string* output, const char* format, va_list args) { __builtin_trap() /* STUB: not implemented */; };

}  // namespace butil
