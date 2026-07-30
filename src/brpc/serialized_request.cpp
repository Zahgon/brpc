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

#include "brpc/serialized_request.h"

#include "brpc/proto_base.pb.h"
#include "butil/logging.h"

namespace brpc {

SerializedRequest::SerializedRequest()
    : NonreflectableMessage<SerializedRequest>() { __builtin_trap() /* STUB: not implemented */; }

SerializedRequest::SerializedRequest(const SerializedRequest& from)
    : NonreflectableMessage<SerializedRequest>(from) { __builtin_trap() /* STUB: not implemented */; }

void SerializedRequest::SharedCtor() { __builtin_trap() /* STUB: not implemented */; }

SerializedRequest::~SerializedRequest() { __builtin_trap() /* STUB: not implemented */; }

void SerializedRequest::SharedDtor() { __builtin_trap() /* STUB: not implemented */; }

void SerializedRequest::Clear() { __builtin_trap() /* STUB: not implemented */; }

size_t SerializedRequest::ByteSizeLong() const { __builtin_trap() /* STUB: not implemented */; }

void SerializedRequest::MergeFrom(const SerializedRequest& from) { __builtin_trap() /* STUB: not implemented */; }

void SerializedRequest::Swap(SerializedRequest* other) { __builtin_trap() /* STUB: not implemented */; }

::google::protobuf::Metadata SerializedRequest::GetMetadata() const { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
