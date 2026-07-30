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


#define INTERNAL_SUPPRESS_PROTOBUF_FIELD_DEPRECATION
#include "brpc/thrift_message.h"

#include "butil/logging.h"

namespace brpc {

ThriftFramedMessage::ThriftFramedMessage()
    : NonreflectableMessage<ThriftFramedMessage>() { __builtin_trap() /* STUB: not implemented */; }

void ThriftFramedMessage::SharedCtor() { __builtin_trap() /* STUB: not implemented */; }

ThriftFramedMessage::~ThriftFramedMessage() { __builtin_trap() /* STUB: not implemented */; }

void ThriftFramedMessage::SharedDtor() { __builtin_trap() /* STUB: not implemented */; }

void ThriftFramedMessage::Clear() { __builtin_trap() /* STUB: not implemented */; }

size_t ThriftFramedMessage::ByteSizeLong() const { __builtin_trap() /* STUB: not implemented */; }

void ThriftFramedMessage::MergeFrom(const ThriftFramedMessage& from) { __builtin_trap() /* STUB: not implemented */; }

void ThriftFramedMessage::Swap(ThriftFramedMessage* other) { __builtin_trap() /* STUB: not implemented */; }

::google::protobuf::Metadata ThriftFramedMessage::GetMetadata() const { __builtin_trap() /* STUB: not implemented */; }

void ThriftStub::CallMethod(const char* method_name,
                            Controller* cntl,
                            const ThriftFramedMessage* req,
                            ThriftFramedMessage* res,
                            ::google::protobuf::Closure* done) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
