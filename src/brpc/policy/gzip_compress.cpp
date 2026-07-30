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


#include <google/protobuf/io/gzip_stream.h>    // GzipXXXStream
#include <google/protobuf/text_format.h>
#include "butil/logging.h"
#include "brpc/policy/gzip_compress.h"
#include "brpc/protocol.h"
#include "brpc/compress.h"

namespace brpc {
namespace policy {

const char* Format2CStr(google::protobuf::io::GzipOutputStream::Format format) { __builtin_trap() /* STUB: not implemented */; }

const char* Format2CStr(google::protobuf::io::GzipInputStream::Format format) { __builtin_trap() /* STUB: not implemented */; }

static bool Compress(const google::protobuf::Message& msg, butil::IOBuf* buf,
                     google::protobuf::io::GzipOutputStream::Format format) { __builtin_trap() /* STUB: not implemented */; }

static bool Decompress(const butil::IOBuf& data, google::protobuf::Message* msg,
                       google::protobuf::io::GzipInputStream::Format format) { __builtin_trap() /* STUB: not implemented */; }

bool GzipCompress(const google::protobuf::Message& msg, butil::IOBuf* buf) { __builtin_trap() /* STUB: not implemented */; }

bool GzipDecompress(const butil::IOBuf& data, google::protobuf::Message* msg) { __builtin_trap() /* STUB: not implemented */; }

bool GzipCompress(const butil::IOBuf& msg, butil::IOBuf* buf,
                  const GzipCompressOptions* options_in) { __builtin_trap() /* STUB: not implemented */; }

inline bool GzipDecompressBase(
    const butil::IOBuf& data, butil::IOBuf* msg,
    google::protobuf::io::GzipInputStream::Format format) { __builtin_trap() /* STUB: not implemented */; }

bool ZlibCompress(const google::protobuf::Message& msg, butil::IOBuf* buf) { __builtin_trap() /* STUB: not implemented */; }

bool ZlibDecompress(const butil::IOBuf& data,
                    google::protobuf::Message* msg) { __builtin_trap() /* STUB: not implemented */; }

bool GzipDecompress(const butil::IOBuf& data, butil::IOBuf* msg) { __builtin_trap() /* STUB: not implemented */; }

bool ZlibDecompress(const butil::IOBuf& data, butil::IOBuf* msg) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace policy
} // namespace brpc
