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

#include "brpc/nshead_message.h"

#include "brpc/proto_base.pb.h"
#include "butil/logging.h"

namespace brpc {

NsheadMessage::NsheadMessage()
    : NonreflectableMessage<NsheadMessage>() { __builtin_trap() /* STUB: not implemented */; }

NsheadMessage::NsheadMessage(const NsheadMessage& from)
    : NonreflectableMessage<NsheadMessage>(from) { __builtin_trap() /* STUB: not implemented */; }

void NsheadMessage::SharedCtor() { __builtin_trap() /* STUB: not implemented */; }

NsheadMessage::~NsheadMessage() { __builtin_trap() /* STUB: not implemented */; }

void NsheadMessage::SharedDtor() { __builtin_trap() /* STUB: not implemented */; }

void NsheadMessage::Clear() { __builtin_trap() /* STUB: not implemented */; }

size_t NsheadMessage::ByteSizeLong() const { __builtin_trap() /* STUB: not implemented */; }

void NsheadMessage::MergeFrom(const ::google::protobuf::Message& from) { __builtin_trap() /* STUB: not implemented */; }

void NsheadMessage::MergeFrom(const NsheadMessage& from) { __builtin_trap() /* STUB: not implemented */; }

void NsheadMessage::Swap(NsheadMessage* other) { __builtin_trap() /* STUB: not implemented */; }

::google::protobuf::Metadata NsheadMessage::GetMetadata() const { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
