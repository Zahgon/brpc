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
#include "brpc/builtin/viz_min_js.h"


namespace brpc {

static pthread_once_t s_viz_min_buf_once = PTHREAD_ONCE_INIT; 
static butil::IOBuf* s_viz_min_buf = NULL;
static void InitVizMinBuf() { __builtin_trap() /* STUB: not implemented */; }
const butil::IOBuf& viz_min_js_iobuf() { __builtin_trap() /* STUB: not implemented */; }

// viz.js is huge. We separate the creation of gzip version from uncompress
// version so that at most time we only keep gzip version in memory.
static pthread_once_t s_viz_min_buf_gzip_once = PTHREAD_ONCE_INIT; 
static butil::IOBuf* s_viz_min_buf_gzip = NULL;
static void InitVizMinBufGzip() { __builtin_trap() /* STUB: not implemented */; }
const butil::IOBuf& viz_min_js_iobuf_gzip() { __builtin_trap() /* STUB: not implemented */; }

const char* viz_min_js() { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
