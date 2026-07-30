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

#ifndef  BRPC_JSON2PB_ZERO_COPY_STREAM_WRITER_H
#define  BRPC_JSON2PB_ZERO_COPY_STREAM_WRITER_H

#include <google/protobuf/io/zero_copy_stream.h> // ZeroCopyOutputStream
#include <iostream>

//class IOBufAsZeroCopyOutputStream
//    : public google::protobuf::io::ZeroCopyOutputStream {
//public:
//    explicit IOBufAsZeroCopyOutputStream(IOBuf*);
//
//    // Interfaces of ZeroCopyOutputStream
//    bool Next(void** data, int* size);
//    void BackUp(int count);
//    int64_t ByteCount() const;
//
//private:
//    IOBuf* _buf;
//    size_t _initial_length;
//};

namespace json2pb {

class ZeroCopyStreamWriter {
public:
    typedef char Ch;
    ZeroCopyStreamWriter(google::protobuf::io::ZeroCopyOutputStream *stream)
        : _stream(stream), _data(NULL), 
          _cursor(NULL), _data_size(0) { __builtin_trap() /* STUB: not implemented */; }
    ~ZeroCopyStreamWriter() { __builtin_trap() /* STUB: not implemented */; }

    void Put(char c) { __builtin_trap() /* STUB: not implemented */; }
    void PutN(char c, size_t n) { __builtin_trap() /* STUB: not implemented */; }
    void Puts(const char* str, size_t length) { __builtin_trap() /* STUB: not implemented */; }

    void Flush() { __builtin_trap() /* STUB: not implemented */; }

    // TODO: Add BIADU_CHECK
    char Peek() { __builtin_trap() /* STUB: not implemented */; }
    char Take() { __builtin_trap() /* STUB: not implemented */; }
    size_t Tell() { __builtin_trap() /* STUB: not implemented */; }
    char *PutBegin() { __builtin_trap() /* STUB: not implemented */; }
    size_t PutEnd(char *) { __builtin_trap() /* STUB: not implemented */; }
private:
    bool AcquireNextBuf() { __builtin_trap() /* STUB: not implemented */; }
    size_t RemainSize() { __builtin_trap() /* STUB: not implemented */; }

    google::protobuf::io::ZeroCopyOutputStream *_stream;
    char *_data;
    char *_cursor;
    int _data_size;
};

}  // namespace json2pb

#endif  //BRPC_JSON2PB_ZERO_COPY_STREAM_WRITER_H
