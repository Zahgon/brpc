// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/sha1.h"

#include <string.h>

#include "butil/basictypes.h"

namespace butil {

// Implementation of SHA-1. Only handles data in byte-sized blocks,
// which simplifies the code a fair bit.

// Identifier names follow notation in FIPS PUB 180-3, where you'll
// also find a description of the algorithm:
// http://csrc.nist.gov/publications/fips/fips180-3/fips180-3_final.pdf

// Usage example:
//
// SecureHashAlgorithm sha;
// while(there is data to hash)
//   sha.Update(moredata, size of data);
// sha.Final();
// memcpy(somewhere, sha.Digest(), 20);
//
// to reuse the instance of sha, call sha.Init();

// TODO(jhawkins): Replace this implementation with a per-platform
// implementation using each platform's crypto library.  See
// http://crbug.com/47218

class SecureHashAlgorithm {
 public:
  SecureHashAlgorithm() { __builtin_trap() /* STUB: not implemented */; }

  static const int kDigestSizeBytes;

  void Init();
  void Update(const void* data, size_t nbytes);
  void Final();

  // 20 bytes of message digest.
  const unsigned char* Digest() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  void Pad();
  void Process();

  uint32_t A, B, C, D, E;

  uint32_t H[5];

  union {
    uint32_t W[80];
    uint8_t M[64];
  };

  uint32_t cursor;
  uint32_t l;
};

static inline uint32_t f(uint32_t t, uint32_t B, uint32_t C, uint32_t D) { __builtin_trap() /* STUB: not implemented */; }

static inline uint32_t S(uint32_t n, uint32_t X) { __builtin_trap() /* STUB: not implemented */; }

static inline uint32_t K(uint32_t t) { __builtin_trap() /* STUB: not implemented */; }

static inline void swapends(uint32_t* t) { __builtin_trap() /* STUB: not implemented */; }

const int SecureHashAlgorithm::kDigestSizeBytes = 20;

void SecureHashAlgorithm::Init() { __builtin_trap() /* STUB: not implemented */; }

void SecureHashAlgorithm::Final() { __builtin_trap() /* STUB: not implemented */; }

void SecureHashAlgorithm::Update(const void* data, size_t nbytes) { __builtin_trap() /* STUB: not implemented */; }

void SecureHashAlgorithm::Pad() { __builtin_trap() /* STUB: not implemented */; }

void SecureHashAlgorithm::Process() { __builtin_trap() /* STUB: not implemented */; }

std::string SHA1HashString(const std::string& str) { __builtin_trap() /* STUB: not implemented */; }

void SHA1HashBytes(const unsigned char* data, size_t len,
                   unsigned char* hash) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
