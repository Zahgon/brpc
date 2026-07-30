// [ Modified from code in SRS2 (src/protocol/srs_rtmp_handshake.cpp:140) ]
// The MIT License (MIT)
// Copyright (c) 2013-2015 SRS(ossrs)
// Permission is hereby granted, free of charge, to any person obtaining a copy of
// this software and associated documentation files (the "Software"), to deal in
// the Software without restriction, including without limitation the rights to
// use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
// the Software, and to permit persons to whom the Software is furnished to do so,
// subject to the following conditions:
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
// FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
// COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
// IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
// CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

#include "butil/logging.h"
#include "butil/ssl_compat.h"
#include "brpc/log.h"
#include "brpc/policy/dh.h"

namespace brpc {
namespace policy {

void DHWrapper::clear() { __builtin_trap() /* STUB: not implemented */; }
    
int DHWrapper::initialize(bool ensure_128bytes_public_key) { __builtin_trap() /* STUB: not implemented */; }
    
int DHWrapper::copy_public_key(char* pkey, int* pkey_size) const { __builtin_trap() /* STUB: not implemented */; }
    
int DHWrapper::copy_shared_key(const void* ppkey, int ppkey_size,
                           void* skey, int* skey_size) const { __builtin_trap() /* STUB: not implemented */; }
    
int DHWrapper::do_initialize() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace policy
} // namespace brpc
