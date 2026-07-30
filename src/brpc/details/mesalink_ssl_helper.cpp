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


#ifdef USE_MESALINK

#include <sys/socket.h>                // recv
#include <mesalink/openssl/ssl.h>
#include <mesalink/openssl/err.h>
#include <mesalink/openssl/x509.h>
#include <mesalink/openssl/bio.h>
#include <mesalink/openssl/evp.h>
#include <mesalink/openssl/pem.h>
#include "butil/unique_ptr.h"
#include "butil/logging.h"
#include "butil/string_splitter.h"
#include "brpc/socket.h"
#include "brpc/ssl_options.h"
#include "brpc/details/ssl_helper.h"

namespace brpc {

static const char* const PEM_START = "-----BEGIN";

static bool IsPemString(const std::string& input) { __builtin_trap() /* STUB: not implemented */; }

const char* SSLStateToString(SSLState s) { __builtin_trap() /* STUB: not implemented */; }

static int ParseSSLProtocols(const std::string& str_protocol) { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const SSLError& ssl) { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const CertInfo& cert) { __builtin_trap() /* STUB: not implemented */; }

void ExtractHostnames(X509* x, std::vector<std::string>* hostnames) { __builtin_trap() /* STUB: not implemented */; }

struct FreeSSL {
    inline void operator()(SSL* ssl) const { __builtin_trap() /* STUB: not implemented */; }
};

struct FreeBIO {
    inline void operator()(BIO* io) const { __builtin_trap() /* STUB: not implemented */; }
};

struct FreeX509 {
    inline void operator()(X509* x) const { __builtin_trap() /* STUB: not implemented */; }
};

struct FreeEVPKEY {
    inline void operator()(EVP_PKEY* k) const { __builtin_trap() /* STUB: not implemented */; }
};

static int LoadCertificate(SSL_CTX* ctx,
                           const std::string& certificate,
                           const std::string& private_key,
                           std::vector<std::string>* hostnames) { __builtin_trap() /* STUB: not implemented */; }

static int SetSSLOptions(SSL_CTX* ctx, const std::string& ciphers,
                         int protocols, const VerifyOptions& verify) { __builtin_trap() /* STUB: not implemented */; }

SSL_CTX* CreateClientSSLContext(const ChannelSSLOptions& options) { __builtin_trap() /* STUB: not implemented */; }

SSL_CTX* CreateServerSSLContext(const std::string& certificate,
                                const std::string& private_key,
                                const ServerSSLOptions& options,
                                std::vector<std::string>* hostnames) { __builtin_trap() /* STUB: not implemented */; }

SSL* CreateSSLSession(SSL_CTX* ctx, SocketId id, int fd, bool server_mode) { __builtin_trap() /* STUB: not implemented */; }

void AddBIOBuffer(SSL* ssl, int fd, int bufsize) { __builtin_trap() /* STUB: not implemented */; }

SSLState DetectSSLState(int fd, int* error_code) { __builtin_trap() /* STUB: not implemented */; }

int SSLThreadInit() { __builtin_trap() /* STUB: not implemented */; }

int SSLDHInit() { __builtin_trap() /* STUB: not implemented */; }

void Print(std::ostream& os, SSL* ssl, const char* sep) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc

#endif // USE_MESALINK
