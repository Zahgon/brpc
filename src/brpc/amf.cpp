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


#include <google/protobuf/descriptor.h>
#include "butil/sys_byteorder.h"
#include "butil/logging.h"
#include "butil/find_cstr.h"
#include "brpc/log.h"
#include "brpc/amf.h"
#include "gflags/gflags.h"

namespace brpc {

DEFINE_int32(amf_max_depth, 128, "Maximum nesting depth for AMF objects and arrays");
DEFINE_int32(amf_max_string_size, 64 * 1024 * 1024,
             "Maximum byte size for AMF strings");
DEFINE_int32(amf_max_array_size, 1024 * 1024,
             "Maximum element count for AMF arrays");

static bool CheckAMFDepth(int depth) { __builtin_trap() /* STUB: not implemented */; }

static bool CheckAMFStringSize(uint32_t len) { __builtin_trap() /* STUB: not implemented */; }

static bool CheckAMFArraySize(uint32_t count) { __builtin_trap() /* STUB: not implemented */; }

const char* marker2str(AMFMarker marker) { __builtin_trap() /* STUB: not implemented */; }

const char* marker2str(uint8_t marker) { __builtin_trap() /* STUB: not implemented */; }

// =============== AMFField ==============

AMFField::AMFField()
    : _type(AMF_MARKER_UNDEFINED), _is_shortstr(false), _strsize(0) { __builtin_trap() /* STUB: not implemented */; }

AMFField::AMFField(const AMFField& rhs)
    : _type(rhs._type), _is_shortstr(rhs._is_shortstr), _strsize(rhs._strsize) { __builtin_trap() /* STUB: not implemented */; }

AMFField& AMFField::operator=(const AMFField& rhs) { __builtin_trap() /* STUB: not implemented */; }

void AMFField::SlowerClear() { __builtin_trap() /* STUB: not implemented */; }

const AMFField* AMFObject::Find(const char* name) const { __builtin_trap() /* STUB: not implemented */; }

void AMFField::SetString(const butil::StringPiece& str) { __builtin_trap() /* STUB: not implemented */; }

void AMFField::SetBool(bool val) { __builtin_trap() /* STUB: not implemented */; }

void AMFField::SetNumber(double val) { __builtin_trap() /* STUB: not implemented */; }

void AMFField::SetNull() { __builtin_trap() /* STUB: not implemented */; }

void AMFField::SetUndefined() { __builtin_trap() /* STUB: not implemented */; }

void AMFField::SetUnsupported() { __builtin_trap() /* STUB: not implemented */; }

AMFObject* AMFField::MutableObject() { __builtin_trap() /* STUB: not implemented */; }

AMFArray* AMFField::MutableArray() { __builtin_trap() /* STUB: not implemented */; }

// ============= AMFObject =============

void AMFObject::SetString(const std::string& name, const butil::StringPiece& str) { __builtin_trap() /* STUB: not implemented */; }

void AMFObject::SetBool(const std::string& name, bool val) { __builtin_trap() /* STUB: not implemented */; }

void AMFObject::SetNumber(const std::string& name, double val) { __builtin_trap() /* STUB: not implemented */; }

void AMFObject::SetNull(const std::string& name) { __builtin_trap() /* STUB: not implemented */; }

void AMFObject::SetUndefined(const std::string& name) { __builtin_trap() /* STUB: not implemented */; }

void AMFObject::SetUnsupported(const std::string& name) { __builtin_trap() /* STUB: not implemented */; }

AMFObject* AMFObject::MutableObject(const std::string& name) { __builtin_trap() /* STUB: not implemented */; }

AMFArray* AMFObject::MutableArray(const std::string& name) { __builtin_trap() /* STUB: not implemented */; }

static bool ReadAMFShortStringBody(std::string* str, AMFInputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

static bool ReadAMFLongStringBody(std::string* str, AMFInputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

bool ReadAMFString(std::string* str, AMFInputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

bool ReadAMFBool(bool* val, AMFInputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

bool ReadAMFNumber(double* val, AMFInputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

bool ReadAMFUint32(uint32_t* val, AMFInputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

bool ReadAMFNull(AMFInputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

bool ReadAMFUndefined(AMFInputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

bool ReadAMFUnsupported(AMFInputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

static bool ReadAMFObjectBody(google::protobuf::Message* message,
                              AMFInputStream* stream,
                              int depth);
static bool SkipAMFObjectBody(AMFInputStream* stream, int depth);

static bool ReadAMFObjectField(AMFInputStream* stream,
                               google::protobuf::Message* message,
                               const google::protobuf::FieldDescriptor* field,
                               int depth) { __builtin_trap() /* STUB: not implemented */; }

static bool ReadAMFObjectBody(google::protobuf::Message* message,
                              AMFInputStream* stream,
                              int depth) { __builtin_trap() /* STUB: not implemented */; }

static bool SkipAMFObjectBody(AMFInputStream* stream, int depth) { __builtin_trap() /* STUB: not implemented */; }

static bool ReadAMFEcmaArrayBody(google::protobuf::Message* message,
                                 AMFInputStream* stream,
                                 int depth) { __builtin_trap() /* STUB: not implemented */; }

bool ReadAMFObject(google::protobuf::Message* msg, AMFInputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

// [Reading AMFObject]

static bool ReadAMFObjectBody(AMFObject* obj, AMFInputStream* stream, int depth);
static bool ReadAMFEcmaArrayBody(AMFObject* obj, AMFInputStream* stream, int depth);
static bool ReadAMFArrayBody(AMFArray* arr, AMFInputStream* stream, int depth);

static bool ReadAMFObjectField(AMFInputStream* stream,
                               AMFObject* obj,
                               const std::string& name,
                               int depth) { __builtin_trap() /* STUB: not implemented */; }

static bool ReadAMFObjectBody(AMFObject* obj, AMFInputStream* stream, int depth) { __builtin_trap() /* STUB: not implemented */; }

static bool ReadAMFEcmaArrayBody(AMFObject* obj, AMFInputStream* stream, int depth) { __builtin_trap() /* STUB: not implemented */; }

bool ReadAMFObject(AMFObject* obj, AMFInputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

static bool ReadAMFArrayItem(AMFInputStream* stream, AMFArray* arr, int depth) { __builtin_trap() /* STUB: not implemented */; }

static bool ReadAMFArrayBody(AMFArray* arr, AMFInputStream* stream, int depth) { __builtin_trap() /* STUB: not implemented */; }

bool ReadAMFArray(AMFArray* arr, AMFInputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

// ======== AMFArray =========

AMFArray::AMFArray() : _size(0) { __builtin_trap() /* STUB: not implemented */; }

AMFArray::AMFArray(const AMFArray& rhs) 
    : _size(rhs._size) { __builtin_trap() /* STUB: not implemented */; }

AMFArray& AMFArray::operator=(const AMFArray& rhs) { __builtin_trap() /* STUB: not implemented */; }

void AMFArray::Clear() { __builtin_trap() /* STUB: not implemented */; }

AMFField* AMFArray::AddField() { __builtin_trap() /* STUB: not implemented */; }

void AMFArray::RemoveLastField() { __builtin_trap() /* STUB: not implemented */; }

// [ Write ]

void WriteAMFString(const butil::StringPiece& str, AMFOutputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

void WriteAMFBool(bool val, AMFOutputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

void WriteAMFNumber(double val, AMFOutputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

void WriteAMFUint32(uint32_t val, AMFOutputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

void WriteAMFNull(AMFOutputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

void WriteAMFUndefined(AMFOutputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

void WriteAMFUnsupported(AMFOutputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

void WriteAMFObject(const google::protobuf::Message& message,
                    AMFOutputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

static void WriteAMFField(const AMFField& field, AMFOutputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

void WriteAMFObject(const AMFObject& obj, AMFOutputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

void WriteAMFArray(const AMFArray& arr, AMFOutputStream* stream) { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const AMFField& field) { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const AMFObject& obj) { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const AMFArray& arr) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
