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


#include "butil/logging.h"
#include "json2pb/json_to_pb.h"
#include "brpc/compress.h"
#include "brpc/protocol.h"
#include "brpc/proto_base.pb.h"

namespace brpc {

static const int MAX_HANDLER_SIZE = 1024;
static CompressHandler s_handler_map[MAX_HANDLER_SIZE] = { { NULL, NULL, NULL } };

int RegisterCompressHandler(CompressType type, 
                            CompressHandler handler) { __builtin_trap() /* STUB: not implemented */; }

// Find CompressHandler by type.
// Returns NULL if not found
const CompressHandler* FindCompressHandler(CompressType type) { __builtin_trap() /* STUB: not implemented */; }

const char* CompressTypeToCStr(CompressType type) { __builtin_trap() /* STUB: not implemented */; }

void ListCompressHandler(std::vector<CompressHandler>* vec) { __builtin_trap() /* STUB: not implemented */; }

bool ParseFromCompressedData(const butil::IOBuf& data, 
                             google::protobuf::Message* msg,
                             CompressType compress_type) { __builtin_trap() /* STUB: not implemented */; }

bool SerializeAsCompressedData(const google::protobuf::Message& msg,
                               butil::IOBuf* buf, CompressType compress_type) { __builtin_trap() /* STUB: not implemented */; }

::google::protobuf::Metadata Serializer::GetMetadata() const { __builtin_trap() /* STUB: not implemented */; }

::google::protobuf::Metadata Deserializer::GetMetadata() const { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
