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

// Date: Sun Aug  9 12:26:03 CST 2015

#include <stdlib.h>
#include <gflags/gflags.h>
#include "bvar/gflag.h"

namespace bvar {

GFlag::GFlag(const butil::StringPiece& gflag_name) { __builtin_trap() /* STUB: not implemented */; }

GFlag::GFlag(const butil::StringPiece& prefix,
      const butil::StringPiece& gflag_name)
    : _gflag_name(gflag_name.data(), gflag_name.size()) { __builtin_trap() /* STUB: not implemented */; }

void GFlag::describe(std::ostream& os, bool quote_string) const { __builtin_trap() /* STUB: not implemented */; }

#ifdef BAIDU_INTERNAL
void GFlag::get_value(boost::any* value) const { __builtin_trap() /* STUB: not implemented */; }
#endif

std::string GFlag::get_value() const { __builtin_trap() /* STUB: not implemented */; }

bool GFlag::set_value(const char* value) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace bvar
