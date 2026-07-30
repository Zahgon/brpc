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

#ifndef BRPC_SERVER_PRIVATE_ACCESSOR_H
#define BRPC_SERVER_PRIVATE_ACCESSOR_H

#include <google/protobuf/descriptor.h>
#include "brpc/server.h"
#include "brpc/acceptor.h"
#include "brpc/details/method_status.h"
#include "brpc/builtin/bad_method_service.h"
#include "brpc/restful.h"

namespace brpc {

// A wrapper to access some private methods/fields of `Server'
// This is supposed to be used by internal RPC protocols ONLY
class ServerPrivateAccessor {
public:
    explicit ServerPrivateAccessor(const Server* svr) { __builtin_trap() /* STUB: not implemented */; }

    void AddError() { __builtin_trap() /* STUB: not implemented */; }

    // Returns true if the `max_concurrency' limit is not reached.
    bool AddConcurrency(Controller* c) { __builtin_trap() /* STUB: not implemented */; }

    void RemoveConcurrency(const Controller* c) { __builtin_trap() /* STUB: not implemented */; }

    // Find by MethodDescriptor::full_name
    const Server::MethodProperty*
    FindMethodPropertyByFullName(const butil::StringPiece &fullname) { __builtin_trap() /* STUB: not implemented */; }
    const Server::MethodProperty*
    FindMethodPropertyByFullName(const butil::StringPiece& fullname) const { __builtin_trap() /* STUB: not implemented */; }
    const Server::MethodProperty*
    FindMethodPropertyByFullName(const butil::StringPiece& full_service_name,
                                 const butil::StringPiece& method_name) const { __builtin_trap() /* STUB: not implemented */; }
    const Server::MethodProperty* FindMethodPropertyByNameAndIndex(
        const butil::StringPiece& service_name, int method_index) const { __builtin_trap() /* STUB: not implemented */; }

    const Server::ServiceProperty*
    FindServicePropertyByFullName(const butil::StringPiece& fullname) const { __builtin_trap() /* STUB: not implemented */; }

    const Server::ServiceProperty*
    FindServicePropertyByName(const butil::StringPiece& name) const { __builtin_trap() /* STUB: not implemented */; }

    const Server::ServiceProperty*
    FindServicePropertyAdaptively(const butil::StringPiece& service_name) const { __builtin_trap() /* STUB: not implemented */; }

    Acceptor* acceptor() const { __builtin_trap() /* STUB: not implemented */; }

    RestfulMap* global_restful_map() const
    { __builtin_trap() /* STUB: not implemented */; }

private:
    const Server* _server;
};

// Count one error if release() is not called before destruction of this object.
class ScopedNonServiceError {
public:
    ScopedNonServiceError(const Server* server) : _server(server) { __builtin_trap() /* STUB: not implemented */; }
    ~ScopedNonServiceError() { __builtin_trap() /* STUB: not implemented */; }
    const Server* release() { __builtin_trap() /* STUB: not implemented */; }
private:
    DISALLOW_COPY_AND_ASSIGN(ScopedNonServiceError);
    const Server* _server;
};

} // namespace brpc


#endif // BRPC_SERVER_PRIVATE_ACCESSOR_H
