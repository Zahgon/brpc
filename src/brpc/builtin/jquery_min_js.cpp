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


#include <pthread.h>
#include "butil/logging.h"
#include "brpc/policy/gzip_compress.h"
#include "brpc/builtin/jquery_min_js.h"


namespace brpc {

static pthread_once_t s_jquery_min_buf_once = PTHREAD_ONCE_INIT; 
static butil::IOBuf* s_jquery_min_buf = NULL;
static butil::IOBuf* s_jquery_min_buf_gzip = NULL;
static void InitJQueryMinBuf() { __builtin_trap() /* STUB: not implemented */; }
const butil::IOBuf& jquery_min_js_iobuf() { __builtin_trap() /* STUB: not implemented */; }
const butil::IOBuf& jquery_min_js_iobuf_gzip() { __builtin_trap() /* STUB: not implemented */; }


/*! jQuery v1.8.3 jquery.com | jquery.org/license */
const char* jquery_min_js() { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
