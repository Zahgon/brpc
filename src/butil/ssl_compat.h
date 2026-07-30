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

#ifndef BUTIL_SSL_COMPAT_H
#define BUTIL_SSL_COMPAT_H

#include <openssl/ssl.h>
#include <openssl/opensslv.h>

/* Provide functions added in newer openssl but missing in older versions or boringssl */

#if defined(__cplusplus) || __STDC_VERSION__ >= 199901L/*C99*/
#define BRPC_INLINE inline
#else
#define BRPC_INLINE static
#endif

#if OPENSSL_VERSION_NUMBER < 0x10100000L

#include <string.h>
#include <openssl/engine.h>

BRPC_INLINE void *OPENSSL_zalloc(size_t num) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE int RSA_set0_key(RSA *r, BIGNUM *n, BIGNUM *e, BIGNUM *d) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE int RSA_set0_factors(RSA *r, BIGNUM *p, BIGNUM *q) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE int RSA_set0_crt_params(RSA *r, BIGNUM *dmp1, BIGNUM *dmq1, BIGNUM *iqmp) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE void RSA_get0_key(const RSA *r, 
        const BIGNUM **n, const BIGNUM **e, const BIGNUM **d) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE void RSA_get0_factors(const RSA *r, const BIGNUM **p, const BIGNUM **q) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE void RSA_get0_crt_params(const RSA *r,
        const BIGNUM **dmp1, const BIGNUM **dmq1,
        const BIGNUM **iqmp) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE void DSA_get0_pqg(const DSA *d,
        const BIGNUM **p, const BIGNUM **q, const BIGNUM **g) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE int DSA_set0_pqg(DSA *d, BIGNUM *p, BIGNUM *q, BIGNUM *g) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE void DSA_get0_key(const DSA *d,
        const BIGNUM **pub_key, const BIGNUM **priv_key) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE int DSA_set0_key(DSA *d, BIGNUM *pub_key, BIGNUM *priv_key) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE void DSA_SIG_get0(const DSA_SIG *sig, const BIGNUM **pr, const BIGNUM **ps) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE int DSA_SIG_set0(DSA_SIG *sig, BIGNUM *r, BIGNUM *s) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE void DH_get0_pqg(const DH *dh,
        const BIGNUM **p, const BIGNUM **q, const BIGNUM **g) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE int DH_set0_pqg(DH *dh, BIGNUM *p, BIGNUM *q, BIGNUM *g) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE void DH_get0_key(const DH *dh, const BIGNUM **pub_key, const BIGNUM **priv_key) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE int DH_set0_key(DH *dh, BIGNUM *pub_key, BIGNUM *priv_key) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE int DH_set_length(DH *dh, long length) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE int RSA_meth_set_priv_enc(RSA_METHOD *meth,
        int (*priv_enc) (int flen, const unsigned char *from,
            unsigned char *to, RSA *rsa,
            int padding)) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE int RSA_meth_set_priv_dec(RSA_METHOD *meth,
        int (*priv_dec) (int flen, const unsigned char *from,
            unsigned char *to, RSA *rsa,
            int padding)) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE int RSA_meth_set_finish(RSA_METHOD *meth, int (*finish) (RSA *rsa)) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE void RSA_meth_free(RSA_METHOD *meth) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE int RSA_bits(const RSA *r) { __builtin_trap() /* STUB: not implemented */; }

#endif /* OPENSSL_VERSION_NUMBER < 0x10100000L */

#if OPENSSL_VERSION_NUMBER < 0x0090801fL || defined (OPENSSL_IS_BORINGSSL)
BRPC_INLINE BIGNUM* get_rfc2409_prime_1024(BIGNUM* bn) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE BIGNUM* get_rfc3526_prime_2048(BIGNUM* bn) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE BIGNUM* get_rfc3526_prime_4096(BIGNUM* bn) { __builtin_trap() /* STUB: not implemented */; }


BRPC_INLINE BIGNUM* get_rfc3526_prime_8192(BIGNUM* bn) { __builtin_trap() /* STUB: not implemented */; }

BRPC_INLINE int EVP_PKEY_base_id(const EVP_PKEY *pkey) { __builtin_trap() /* STUB: not implemented */; }

#endif /* OPENSSL_VERSION_NUMBER < 0x0090801fL || OPENSSL_IS_BORINGSSL */

#if defined(OPENSSL_IS_BORINGSSL)
BRPC_INLINE int BIO_fd_non_fatal_error(int err) { __builtin_trap() /* STUB: not implemented */; }
#endif /*OPENSSL_IS_BORINGSSL*/
#endif /* BUTIL_SSL_COMPAT_H */
