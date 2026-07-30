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

#ifdef BAIDU_INTERNAL


#include "butil/logging.h"
#include "brpc/policy/giano_authenticator.h"

namespace brpc {
namespace policy {

GianoAuthenticator::GianoAuthenticator(const baas::CredentialGenerator* gen,
                                       const baas::CredentialVerifier* ver) { __builtin_trap() /* STUB: not implemented */; }

GianoAuthenticator::~GianoAuthenticator() { __builtin_trap() /* STUB: not implemented */; }

int GianoAuthenticator::GenerateCredential(std::string* auth_str) const { __builtin_trap() /* STUB: not implemented */; }

int GianoAuthenticator::VerifyCredential(
        const std::string& auth_str,
        const butil::EndPoint& client_addr,
        AuthContext* out_ctx) const { __builtin_trap() /* STUB: not implemented */; }

}  // namespace policy
}  // namespace brpc
#endif // BAIDU_INTERNAL
