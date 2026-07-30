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



#include "brpc/ssl_options.h"
#include "butil/files/scoped_file.h"
#include <openssl/bio.h>
#ifndef USE_MESALINK

#include <sys/socket.h>                // recv
#include <pthread.h>                   // pthread_once
#include <stdio.h>                     // fopen
#include <stdlib.h>                    // getenv
#include <openssl/ssl.h>
#include <openssl/err.h>
#include <openssl/x509.h>
#include <openssl/x509v3.h>
#include "butil/unique_ptr.h"
#include "butil/logging.h"
#include "butil/ssl_compat.h"
#include "butil/string_splitter.h"
#include "brpc/socket.h"
#include "brpc/details/ssl_helper.h"

namespace brpc {

#ifndef OPENSSL_NO_DH
static DH* g_dh_1024 = NULL;
static DH* g_dh_2048 = NULL;
static DH* g_dh_4096 = NULL;
static DH* g_dh_8192 = NULL;
#endif  // OPENSSL_NO_DH

static const char* const PEM_START = "-----BEGIN";

static bool IsPemString(const std::string& input) { __builtin_trap() /* STUB: not implemented */; }

const char* SSLStateToString(SSLState s) { __builtin_trap() /* STUB: not implemented */; }

static int ParseSSLProtocols(const std::string& str_protocol) { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const SSLError& ssl) { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const CertInfo& cert) { __builtin_trap() /* STUB: not implemented */; }

static void SSLInfoCallback(const SSL* ssl, int where, int ret) { __builtin_trap() /* STUB: not implemented */; }

static void SSLMessageCallback(int write_p, int version, int content_type,
                               const void* buf, size_t len, SSL* ssl, void* arg) { __builtin_trap() /* STUB: not implemented */; }

#if defined(OPENSSL_IS_BORINGSSL) || (OPENSSL_VERSION_NUMBER >= 0x10101000L)
static pthread_once_t g_ssl_keylog_once = PTHREAD_ONCE_INIT;
static FILE* g_ssl_keylog_file = NULL;

static void InitSSLKeyLogFile() { __builtin_trap() /* STUB: not implemented */; }

static void SSLKeyLogCallback(const SSL* ssl, const char* line) { __builtin_trap() /* STUB: not implemented */; }

static void MaybeSetKeyLogCallback(SSL_CTX* ctx) { __builtin_trap() /* STUB: not implemented */; }
#else
static void MaybeSetKeyLogCallback(SSL_CTX* ctx) { __builtin_trap() /* STUB: not implemented */; }
#endif

#ifndef OPENSSL_NO_DH
static DH* SSLGetDHCallback(SSL* ssl, int exp, int keylen) { __builtin_trap() /* STUB: not implemented */; }
#endif  // OPENSSL_NO_DH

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

static int ServerALPNCallback(
        SSL* ssl, const unsigned char** out, unsigned char* outlen,
        const unsigned char* in, unsigned int inlen, void* arg) { __builtin_trap() /* STUB: not implemented */; }

static int SetServerALPNCallback(SSL_CTX* ssl_ctx, const std::string* alpns) { __builtin_trap() /* STUB: not implemented */; }

SSL_CTX* CreateClientSSLContext(const ChannelSSLOptions& options) { __builtin_trap() /* STUB: not implemented */; }

SSL_CTX* CreateServerSSLContext(const std::string& certificate,
                                const std::string& private_key,
                                const ServerSSLOptions& options,
                                const std::string* alpns,
                                std::vector<std::string>* hostnames) { __builtin_trap() /* STUB: not implemented */; }

SSL* CreateSSLSession(SSL_CTX* ctx, SocketId id, int fd, bool server_mode) { __builtin_trap() /* STUB: not implemented */; }

void AddBIOBuffer(SSL* ssl, int fd, int bufsize) { __builtin_trap() /* STUB: not implemented */; }

SSLState DetectSSLState(int fd, int* error_code) { __builtin_trap() /* STUB: not implemented */; }

#if OPENSSL_VERSION_NUMBER < 0x10100000L

// NOTE: Can't find a macro for CRYPTO_THREADID
//       Fallback to use CRYPTO_LOCK_ECDH as flag
#ifdef CRYPTO_LOCK_ECDH
static void SSLGetThreadId(CRYPTO_THREADID* tid) { __builtin_trap() /* STUB: not implemented */; }
#else
static unsigned long SSLGetThreadId() { __builtin_trap() /* STUB: not implemented */; }
#endif  // CRYPTO_LOCK_ECDH

// Locks for SSL library
// NOTE: If we replace this with bthread_mutex_t, SSL routines
// may crash probably due to some TLS data used inside OpenSSL
// Also according to performance test, there is little difference
// between pthread mutex and bthread mutex
static butil::Mutex* g_ssl_mutexs = NULL;

static void SSLLockCallback(int mode, int n, const char* file, int line) { __builtin_trap() /* STUB: not implemented */; }
#endif // OPENSSL_VERSION_NUMBER < 0x10100000L

int SSLThreadInit() { __builtin_trap() /* STUB: not implemented */; }

#ifndef OPENSSL_NO_DH

static DH* SSLGetDH1024() { __builtin_trap() /* STUB: not implemented */; }

static DH* SSLGetDH2048() { __builtin_trap() /* STUB: not implemented */; }

static DH* SSLGetDH4096() { __builtin_trap() /* STUB: not implemented */; }

static DH* SSLGetDH8192() { __builtin_trap() /* STUB: not implemented */; }

#endif  // OPENSSL_NO_DH

int SSLDHInit() { __builtin_trap() /* STUB: not implemented */; }

static std::string GetNextLevelSeparator(const char* sep) { __builtin_trap() /* STUB: not implemented */; }

void Print(std::ostream& os, SSL* ssl, const char* sep) { __builtin_trap() /* STUB: not implemented */; }

void Print(std::ostream& os, X509* cert, const char* sep) { __builtin_trap() /* STUB: not implemented */; }

std::string ALPNProtocolToString(const AdaptiveProtocolType& protocol) { __builtin_trap() /* STUB: not implemented */; }

bool BuildALPNProtocolList(
    const std::vector<std::string>& alpn_protocols,
    std::vector<unsigned char>& result
) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc

#endif // USE_MESALINK
