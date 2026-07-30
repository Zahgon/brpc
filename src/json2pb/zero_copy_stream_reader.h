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

#ifndef  BRPC_JSON2PB_ZERO_COPY_STREAM_READER_H
#define  BRPC_JSON2PB_ZERO_COPY_STREAM_READER_H

#include <google/protobuf/io/zero_copy_stream.h> // ZeroCopyInputStream

namespace json2pb {

class ZeroCopyStreamReader {
public:
    typedef char Ch;
    ZeroCopyStreamReader(google::protobuf::io::ZeroCopyInputStream *stream)
            : _data(NULL), _data_size(0), _nread(0), _stream(stream) { __builtin_trap() /* STUB: not implemented */; }
    //Take a charactor and return its address.
    const char* PeekAddr() { __builtin_trap() /* STUB: not implemented */; }
    const char* TakeWithAddr() { __builtin_trap() /* STUB: not implemented */; }
    char Take() { __builtin_trap() /* STUB: not implemented */; }
    
    char Peek() { __builtin_trap() /* STUB: not implemented */; }
    //Tell whether read the end of this block.
    bool ReadBlockTail() { __builtin_trap() /* STUB: not implemented */; }
    size_t Tell() { __builtin_trap() /* STUB: not implemented */; }
    void Put(char) { __builtin_trap() /* STUB: not implemented */; }
    void Flush() { __builtin_trap() /* STUB: not implemented */; }
    char *PutBegin() { __builtin_trap() /* STUB: not implemented */; }
    size_t PutEnd(char *) { __builtin_trap() /* STUB: not implemented */; }
private:
    const char *_data;
    int _data_size;
    size_t _nread;
    google::protobuf::io::ZeroCopyInputStream *_stream;
};

} // namespace json2pb

#endif  //BRPC_JSON2PB_ZERO_COPY_STREAM_READER_H
