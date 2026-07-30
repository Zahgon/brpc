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


#include <google/protobuf/descriptor.h>          // MethodDescriptor
#include <google/protobuf/message.h>             // Message
#include <google/protobuf/io/zero_copy_stream_impl_lite.h>
#include <google/protobuf/io/coded_stream.h>

#include "butil/strings/string_util.h"
#include "butil/time.h"

#include "brpc/controller.h"                     // Controller
#include "brpc/socket.h"                         // Socket
#include "brpc/server.h"                         // Server
#include "brpc/details/server_private_accessor.h"
#include "brpc/span.h"
#include "brpc/compress.h"                       // ParseFromCompressedData
#include "brpc/details/controller_private_accessor.h"
#include "brpc/rpc_dump.h"
#include "brpc/policy/hulu_pbrpc_meta.pb.h"      // HuluRpcRequestMeta
#include "brpc/policy/hulu_pbrpc_protocol.h"
#include "brpc/policy/most_common_message.h"
#include "brpc/policy/hulu_pbrpc_controller.h"   // HuluController
#include "brpc/details/usercode_backup_pool.h"

extern "C" {
void bthread_assign_data(void* data);
}


namespace brpc {
namespace policy {

// Notes:
// 1. 12-byte header [HULU][body_size][meta_size]
// 2. Fields in header are NOT in network byte order (which may cause
//    problems on machines with different byte order)
// 3. Use service->name() (rather than service->full_name()) + method_index
//    to locate method defined in .proto file
// 4. 'user_message_size' is the size of protobuf request,
//    and should be set if request/response has attachment
// 5. Not supported:
//    chunk_info                   - hulu doesn't support either
//    TalkType                     - nobody has use this so far in hulu

enum HuluCompressType {
    HULU_COMPRESS_TYPE_NONE = 0,
    HULU_COMPRESS_TYPE_SNAPPY = 1,
    HULU_COMPRESS_TYPE_GZIP = 2,
    HULU_COMPRESS_TYPE_ZLIB = 3,
};

CompressType Hulu2CompressType(HuluCompressType type) { __builtin_trap() /* STUB: not implemented */; }

HuluCompressType CompressType2Hulu(CompressType type) { __builtin_trap() /* STUB: not implemented */; }

// Can't use RawPacker/RawUnpacker because HULU does not use network byte order!
class HuluRawPacker {
public:
    explicit HuluRawPacker(void* stream) : _stream((char*)stream) { __builtin_trap() /* STUB: not implemented */; }

    HuluRawPacker& pack32(uint32_t hostvalue) { __builtin_trap() /* STUB: not implemented */; }

    HuluRawPacker& pack64(uint64_t hostvalue) { __builtin_trap() /* STUB: not implemented */; }

private:
    char* _stream;
};

class HuluRawUnpacker {
public:
    explicit HuluRawUnpacker(const void* stream) 
        : _stream((const char*)stream) { __builtin_trap() /* STUB: not implemented */; }

    HuluRawUnpacker& unpack32(uint32_t & hostvalue) { __builtin_trap() /* STUB: not implemented */; }

    HuluRawUnpacker& unpack64(uint64_t & hostvalue) { __builtin_trap() /* STUB: not implemented */; }

private:
    const char* _stream;
};

inline void PackHuluHeader(char* hulu_header, uint32_t meta_size, int body_size) { __builtin_trap() /* STUB: not implemented */; }

template <typename Meta>
static void SerializeHuluHeaderAndMeta(
    butil::IOBuf* out, const Meta& meta, int payload_size) { __builtin_trap() /* STUB: not implemented */; }

ParseResult ParseHuluMessage(butil::IOBuf* source, Socket* socket,
                             bool /*read_eof*/, const void* /*arg*/) { __builtin_trap() /* STUB: not implemented */; }

// Assemble response packet using `correlation_id', `controller',
// `res', and then write this packet to `sock'
static void SendHuluResponse(int64_t correlation_id,
                             HuluController* cntl, 
                             const google::protobuf::Message* req,
                             const google::protobuf::Message* res,
                             const Server* server,
                             MethodStatus* method_status,
                             int64_t received_us) { __builtin_trap() /* STUB: not implemented */; }

// Defined in baidu_rpc_protocol.cpp
void EndRunningCallMethodInPool(
    ::google::protobuf::Service* service,
    const ::google::protobuf::MethodDescriptor* method,
    ::google::protobuf::RpcController* controller,
    const ::google::protobuf::Message* request,
    ::google::protobuf::Message* response,
    ::google::protobuf::Closure* done);

void ProcessHuluRequest(InputMessageBase* msg_base) { __builtin_trap() /* STUB: not implemented */; }

bool VerifyHuluRequest(const InputMessageBase* msg_base) { __builtin_trap() /* STUB: not implemented */; }

void ProcessHuluResponse(InputMessageBase* msg_base) { __builtin_trap() /* STUB: not implemented */; }

void PackHuluRequest(butil::IOBuf* req_buf,
                     SocketMessage**,
                     uint64_t correlation_id,
                     const google::protobuf::MethodDescriptor* method,
                     Controller* cntl,
                     const butil::IOBuf& req_body,
                     const Authenticator* auth) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace policy
} // namespace brpc

