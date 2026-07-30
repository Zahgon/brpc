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

#include "brpc/policy/mysql/mysql_auth_scramble.h"

#include <cstring>

#include <openssl/bio.h>
#include <openssl/evp.h>
#include <openssl/pem.h>
#include <openssl/rsa.h>

#include "butil/sha1.h"

namespace brpc {
namespace policy {
namespace mysql {

namespace {

bool Sha256Bytes(const unsigned char* data, size_t len, unsigned char out[32]) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace

std::string NativePasswordScramble(const butil::StringPiece& salt,
                                   const butil::StringPiece& password) { __builtin_trap() /* STUB: not implemented */; }

std::string CachingSha2PasswordScramble(const butil::StringPiece& salt,
                                        const butil::StringPiece& password) { __builtin_trap() /* STUB: not implemented */; }

std::string CachingSha2PasswordRsaEncrypt(
        const butil::StringPiece& server_pubkey_pem,
        const butil::StringPiece& salt,
        const butil::StringPiece& password) { __builtin_trap() /* STUB: not implemented */; }

std::string CachingSha2PasswordCleartext(const butil::StringPiece& password) { __builtin_trap() /* STUB: not implemented */; }

std::string CachingSha2PasswordSlowPath(
        const butil::StringPiece& password,
        const butil::StringPiece& salt,
        const butil::StringPiece& server_pubkey_pem,
        bool is_ssl) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace mysql
}  // namespace policy
}  // namespace brpc
