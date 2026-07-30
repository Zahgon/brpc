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

#include "brpc/checksum.h"

#include "brpc/protocol.h"
#include "butil/logging.h"

namespace brpc {

static const int MAX_HANDLER_SIZE = 1024;
static ChecksumHandler s_handler_map[MAX_HANDLER_SIZE] = {{NULL, NULL, NULL}};

int RegisterChecksumHandler(ChecksumType type, ChecksumHandler handler) { __builtin_trap() /* STUB: not implemented */; }

// Find ChecksumHandler by type.
// Returns NULL if not found
inline const ChecksumHandler* FindChecksumHandler(ChecksumType type) { __builtin_trap() /* STUB: not implemented */; }

const char* ChecksumTypeToCStr(ChecksumType type) { __builtin_trap() /* STUB: not implemented */; }

void ListChecksumHandler(std::vector<ChecksumHandler>* vec) { __builtin_trap() /* STUB: not implemented */; }

// Compute `data' checksum
void ComputeDataChecksum(const ChecksumIn& in, ChecksumType checksum_type) { __builtin_trap() /* STUB: not implemented */; }

// Verify `data' checksum Returns true on success, false otherwise
bool VerifyDataChecksum(const ChecksumIn& in, ChecksumType checksum_type) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace brpc
