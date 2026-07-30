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


#include "brpc/server_id.h"


namespace brpc {

ServerId2SocketIdMapper::ServerId2SocketIdMapper() { __builtin_trap() /* STUB: not implemented */; }

ServerId2SocketIdMapper::~ServerId2SocketIdMapper() { __builtin_trap() /* STUB: not implemented */; }

bool ServerId2SocketIdMapper::AddServer(const ServerId& server) { __builtin_trap() /* STUB: not implemented */; }

bool ServerId2SocketIdMapper::RemoveServer(const ServerId& server) { __builtin_trap() /* STUB: not implemented */; }

std::vector<SocketId>& ServerId2SocketIdMapper::AddServers(
    const std::vector<ServerId>& servers) { __builtin_trap() /* STUB: not implemented */; }

std::vector<SocketId>& ServerId2SocketIdMapper::RemoveServers(
    const std::vector<ServerId>& servers) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
