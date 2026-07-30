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

#ifndef BRPC_NONREFLECTABLE_MESSAGE_H
#define BRPC_NONREFLECTABLE_MESSAGE_H

#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/message.h>

#include "brpc/pb_compat.h"

namespace brpc {

//
// In bRPC, some non-Protobuf based protocol messages are also designed to implement
// Protobuf Message interfaces, to provide a unified protocol message.
// The API of Protobuf Message changes frequently, and these non-Protobuf based protocol
// messages do not rely on the reflection functionality of Protobuf.
//
// NonreflectableMessage is designed to isolate upstream API changes and
// provides basic implementations to simplify the adaptation process.
//
// Function implementations are kept order with the upstream,
// and use only #if version_check #endif, to make maintenance easier.
//
template <typename T>
class NonreflectableMessage : public ::google::protobuf::Message {
public:
    inline NonreflectableMessage() = default;
    inline NonreflectableMessage(const NonreflectableMessage&) : NonreflectableMessage() { __builtin_trap() /* STUB: not implemented */; }
    inline NonreflectableMessage& operator=(const NonreflectableMessage& other) { __builtin_trap() /* STUB: not implemented */; }
    inline NonreflectableMessage& operator=(const T& other) { __builtin_trap() /* STUB: not implemented */; }

#if GOOGLE_PROTOBUF_VERSION >= 5029000
    using ClassData = ::google::protobuf::internal::ClassData;
    using ClassDataFull = ::google::protobuf::internal::ClassDataFull;
#elif GOOGLE_PROTOBUF_VERSION >= 5026000
    using ClassData = ::google::protobuf::Message::ClassData;
    using ClassDataFull = ::google::protobuf::Message::ClassDataFull;
#endif

#if GOOGLE_PROTOBUF_VERSION >= 5026000
    const ClassData* GetClassData() const override { __builtin_trap() /* STUB: not implemented */; }
#endif

#if GOOGLE_PROTOBUF_VERSION < 3019000
    Message* New() const override { __builtin_trap() /* STUB: not implemented */; }
#endif

#if GOOGLE_PROTOBUF_VERSION >= 3000000 && GOOGLE_PROTOBUF_VERSION < 5029000
    Message* New(::google::protobuf::Arena* arena) const override { __builtin_trap() /* STUB: not implemented */; }
#endif

    void CopyFrom(const ::google::protobuf::Message& other) PB_321_OVERRIDE { __builtin_trap() /* STUB: not implemented */; }

    inline void CopyFrom(const NonreflectableMessage& other) { __builtin_trap() /* STUB: not implemented */; }

    void MergeFrom(const ::google::protobuf::Message& other) PB_526_OVERRIDE { __builtin_trap() /* STUB: not implemented */; }

    virtual void MergeFrom(const T&) = 0;

#if GOOGLE_PROTOBUF_VERSION > 3019000 && GOOGLE_PROTOBUF_VERSION < 5026000
    // Unsupported by default.
    std::string InitializationErrorString() const override { __builtin_trap() /* STUB: not implemented */; }
#endif

#if GOOGLE_PROTOBUF_VERSION < 3019000
    // Unsupported by default.
    void DiscardUnknownFields() override { __builtin_trap() /* STUB: not implemented */; }
#endif

#if GOOGLE_PROTOBUF_VERSION >= 3004000 && GOOGLE_PROTOBUF_VERSION < 5026000
    // Unsupported by default.
    size_t SpaceUsedLong() const override { __builtin_trap() /* STUB: not implemented */; }
#endif

    // Unsupported by default.
    ::std::string GetTypeName() const PB_526_OVERRIDE { __builtin_trap() /* STUB: not implemented */; }

    void Clear() override { __builtin_trap() /* STUB: not implemented */; }

#if GOOGLE_PROTOBUF_VERSION < 3010000
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream*) override { __builtin_trap() /* STUB: not implemented */; }
#endif

    // Quickly check if all required fields have values set.
    // Unsupported by default.
    bool IsInitialized() const PB_527_OVERRIDE { __builtin_trap() /* STUB: not implemented */; }

#if GOOGLE_PROTOBUF_VERSION >= 3010000 && GOOGLE_PROTOBUF_VERSION <= 5026000
    const char* _InternalParse(
            const char* ptr, ::google::protobuf::internal::ParseContext*) override { __builtin_trap() /* STUB: not implemented */; }
#endif

    // Size of bytes after serialization.
#if GOOGLE_PROTOBUF_VERSION < 3004000
    virtual size_t ByteSizeLong() const { __builtin_trap() /* STUB: not implemented */; }

    int ByteSize() const override { __builtin_trap() /* STUB: not implemented */; }
#else
    size_t ByteSizeLong() const override { __builtin_trap() /* STUB: not implemented */; }
#endif

#if GOOGLE_PROTOBUF_VERSION >= 3007000 && GOOGLE_PROTOBUF_VERSION < 3010000
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream*) const override { __builtin_trap() /* STUB: not implemented */; }
#endif

#if GOOGLE_PROTOBUF_VERSION >= 3010000 && GOOGLE_PROTOBUF_VERSION < 3011000
    uint8_t* InternalSerializeWithCachedSizesToArray(
            uint8_t* ptr, ::google::protobuf::io::EpsCopyOutputStream*) const override { __builtin_trap() /* STUB: not implemented */; }
#endif

#if GOOGLE_PROTOBUF_VERSION >= 3011000
    uint8_t* _InternalSerialize(
            uint8_t* ptr, ::google::protobuf::io::EpsCopyOutputStream*) const override { __builtin_trap() /* STUB: not implemented */; }
#endif

#if GOOGLE_PROTOBUF_VERSION < 4025000
    // Unnecessary for Nonreflectable message.
    int GetCachedSize() const override { __builtin_trap() /* STUB: not implemented */; }
#endif

#if GOOGLE_PROTOBUF_VERSION < 4025000
    // Unnecessary for Nonreflectable message.
    void SetCachedSize(int) const override { __builtin_trap() /* STUB: not implemented */; }
#endif

public:
    // Only can be used to determine whether the Types are the same.
    ::google::protobuf::Metadata GetMetadata() const PB_527_OVERRIDE { __builtin_trap() /* STUB: not implemented */; }

    // Only can be used to determine whether the Types are the same.
    inline static const ::google::protobuf::Descriptor* descriptor() noexcept { __builtin_trap() /* STUB: not implemented */; }

    inline static const T& default_instance() noexcept { __builtin_trap() /* STUB: not implemented */; }

private:
    static T _instance;

#if GOOGLE_PROTOBUF_VERSION >= 5027000
    struct NonreflectableMessageClassData : ClassDataFull {
        constexpr NonreflectableMessageClassData()
                : ClassDataFull(
#    if GOOGLE_PROTOBUF_VERSION >= 7034000
                        ClassData{
                                &_instance, // prototype
                                nullptr,    // tc_table
                                nullptr,    // is_initialized
                                nullptr,    // merge_to_from
                                ::google::protobuf::internal::MessageCreator(), // message_creator
                                0,     // cached_size_offset
                                false, // is_lite
                        },
                        nullptr, // descriptor_methods
                        nullptr, // descriptor_table
                        nullptr  // get_metadata_tracker
#    elif GOOGLE_PROTOBUF_VERSION >= 5029000
                        ClassData{
                                &_instance, // prototype
                                nullptr,    // tc_table
                                nullptr,    // on_demand_register_arena_dtor
                                nullptr,    // is_initialized
                                nullptr,    // merge_to_from
                                ::google::protobuf::internal::MessageCreator(), // message_creator
                                0,     // cached_size_offset
                                false, // is_lite
                        },
                        nullptr, // descriptor_methods
                        nullptr, // descriptor_table
                        nullptr  // get_metadata_tracker
#    elif GOOGLE_PROTOBUF_VERSION >= 5028000
                        ClassData{
                                &_instance, // prototype
                                nullptr,    // tc_table
                                nullptr,    // on_demand_register_arena_dtor
                                nullptr,    // is_initialized
                                nullptr,    // merge_to_from
                                0,          // cached_size_offset
                                false,      // is_lite
                        },
                        nullptr, // descriptor_methods
                        nullptr, // descriptor_table
                        nullptr  // get_metadata_tracker
#    else
                        ClassData{
                                nullptr, // tc_table
                                nullptr, // on_demand_register_arena_dtor
                                nullptr, // is_initialized
                                0,       // cached_size_offset
                                false,   // is_lite
                        },
                        nullptr, // merge_to_from
                        nullptr, // descriptor_methods
                        nullptr, // descriptor_table
                        nullptr  // get_metadata_tracker
#    endif
                ) { }
    };

    static const NonreflectableMessageClassData _class_data_;
#endif
};

#if GOOGLE_PROTOBUF_VERSION >= 5027000
template <typename T>
const typename NonreflectableMessage<T>::NonreflectableMessageClassData NonreflectableMessage<T>::_class_data_;
#endif

template <typename T>
T NonreflectableMessage<T>::_instance;

} // namespace brpc

#endif // BRPC_NONREFLECTABLE_MESSAGE_H
