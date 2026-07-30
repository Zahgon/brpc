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

#ifndef BRPC_CONTROLLER_PRIVATE_ACCESSOR_H
#define BRPC_CONTROLLER_PRIVATE_ACCESSOR_H

// This is an rpc-internal file.

#include "brpc/socket.h"
#include "brpc/controller.h"
#include "brpc/stream.h"

namespace google {
namespace protobuf {
class Message;
}
}

namespace brpc {

class Span;

class AuthContext;

// A wrapper to access some private methods/fields of `Controller'
// This is supposed to be used by internal RPC protocols ONLY
class ControllerPrivateAccessor {
public:
    explicit ControllerPrivateAccessor(Controller* cntl) { __builtin_trap() /* STUB: not implemented */; }

    void OnResponse(CallId id, int saved_error) { __builtin_trap() /* STUB: not implemented */; }

    ControllerPrivateAccessor &set_peer_id(SocketId peer_id) { __builtin_trap() /* STUB: not implemented */; }

    Socket* get_sending_socket() { __builtin_trap() /* STUB: not implemented */; }

    int64_t real_timeout_ms() { __builtin_trap() /* STUB: not implemented */; }

    void move_in_server_receiving_sock(SocketUniquePtr& ptr) { __builtin_trap() /* STUB: not implemented */; }

    StreamUserData* get_stream_user_data() { __builtin_trap() /* STUB: not implemented */; }

    ControllerPrivateAccessor &set_security_mode(bool security_mode) { __builtin_trap() /* STUB: not implemented */; }

    ControllerPrivateAccessor &set_remote_side(const butil::EndPoint& pt) { __builtin_trap() /* STUB: not implemented */; }

    ControllerPrivateAccessor &set_local_side(const butil::EndPoint& pt) { __builtin_trap() /* STUB: not implemented */; }
 
    ControllerPrivateAccessor &set_auth_context(const AuthContext* ctx) { __builtin_trap() /* STUB: not implemented */; }

    // Overloaded set_span methods to support both shared_ptr and raw pointer
    ControllerPrivateAccessor &set_span(const std::shared_ptr<Span>& span);
    ControllerPrivateAccessor &set_span(Span* span);
    
    ControllerPrivateAccessor &set_request_protocol(ProtocolType protocol) { __builtin_trap() /* STUB: not implemented */; }
    
    std::shared_ptr<Span> span() const;

    uint32_t pipelined_count() const { __builtin_trap() /* STUB: not implemented */; }
    void set_pipelined_count(uint32_t count) { __builtin_trap() /* STUB: not implemented */; }

    // The mysql protocol stores its statement type (MYSQL_NORMAL_STATEMENT /
    // MYSQL_PREPARED_STATEMENT) in the pipelined_count slot.
    void set_mysql_statement_type(uint32_t type) { __builtin_trap() /* STUB: not implemented */; }

    ControllerPrivateAccessor& set_server(const Server* server) { __builtin_trap() /* STUB: not implemented */; }

    // Pass the owership of |settings| to _cntl, while is going to be
    // destroyed in Controller::Reset()
    void set_remote_stream_settings(StreamSettings *settings) { __builtin_trap() /* STUB: not implemented */; }
    StreamSettings* remote_stream_settings() { __builtin_trap() /* STUB: not implemented */; }

    StreamIds request_streams() { __builtin_trap() /* STUB: not implemented */; }
    StreamIds response_streams() { __builtin_trap() /* STUB: not implemented */; }

    void set_method(const google::protobuf::MethodDescriptor* method) 
    { __builtin_trap() /* STUB: not implemented */; }

    void set_readable_progressive_attachment(ReadableProgressiveAttachment* s)
    { __builtin_trap() /* STUB: not implemented */; }

    void set_auth_flags(uint32_t auth_flags) { __builtin_trap() /* STUB: not implemented */; }

    void clear_auth_flags() { __builtin_trap() /* STUB: not implemented */; }

    // Set how the sending socket is reserved after the RPC (mysql transactions).
    void set_bind_sock_action(BindSockAction action) { __builtin_trap() /* STUB: not implemented */; }
    // Transfer ownership of the reserved socket to `ptr`.
    void get_bind_sock(SocketUniquePtr* ptr) { __builtin_trap() /* STUB: not implemented */; }
    // Reuse an externally-reserved socket for the next RPC.
    void use_bind_sock(SocketId sock_id) { __builtin_trap() /* STUB: not implemented */; }
    void set_session_data(void* d) { __builtin_trap() /* STUB: not implemented */; }
    void* session_data() const { __builtin_trap() /* STUB: not implemented */; }

    std::string& protocol_param() { __builtin_trap() /* STUB: not implemented */; }
    const std::string& protocol_param() const { __builtin_trap() /* STUB: not implemented */; }

    // Note: This function can only be called in server side. The deadline of client
    // side is properly set in the RPC sending path.
    void set_deadline_us(int64_t deadline_us) { __builtin_trap() /* STUB: not implemented */; }

    ControllerPrivateAccessor& set_begin_time_us(int64_t begin_time_us) { __builtin_trap() /* STUB: not implemented */; }

    ControllerPrivateAccessor& set_health_check_call() { __builtin_trap() /* STUB: not implemented */; }

    void set_checksum_value(const char* c, size_t size) { __builtin_trap() /* STUB: not implemented */; }

    void set_checksum_value(const std::string& c) { __builtin_trap() /* STUB: not implemented */; }

    const std::string& checksum_value() const { __builtin_trap() /* STUB: not implemented */; }

private:
    Controller* _cntl;
};

// Inherit this class to intercept Controller::IssueRPC. This is an internal
// utility only useable by brpc developers.
class RPCSender {
public:
    virtual ~RPCSender() { __builtin_trap() /* STUB: not implemented */; }
    virtual int IssueRPC(int64_t start_realtime_us) = 0;
};

} // namespace brpc


#endif // BRPC_CONTROLLER_PRIVATE_ACCESSOR_H
