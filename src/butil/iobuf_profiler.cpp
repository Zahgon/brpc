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

#include <fcntl.h>
#include "butil/iobuf_profiler.h"
#include "butil/strings/string_number_conversions.h"
#include "butil/file_util.h"
#include "butil/fd_guard.h"
#include "butil/fast_rand.h"
#include "butil/hash.h"
#include <execinfo.h>

extern int BAIDU_WEAK GetStackTrace(void** result, int max_depth, int skip_count);

namespace butil {

namespace iobuf {
extern void* cp(void *__restrict dest, const void *__restrict src, size_t n);
}

// Max and min sleep time for IOBuf profiler consuming thread
// when `_sample_queue' is empty.
const uint32_t IOBufProfiler::MIN_SLEEP_MS = 10;
const uint32_t IOBufProfiler::MAX_SLEEP_MS = 1000;

static pthread_once_t g_iobuf_profiler_info_once = PTHREAD_ONCE_INIT;
static bool g_iobuf_profiler_enabled = false;
static uint g_iobuf_profiler_sample_rate = 100;

// Environment variables:
// 1. ENABLE_IOBUF_PROFILER: set value to 1 to enable IOBuf profiler.
// 2. IOBUF_PROFILER_SAMPLE_RATE: set value between (0, 100] to control sample rate.
static void InitGlobalIOBufProfilerInfo() { __builtin_trap() /* STUB: not implemented */; }

bool IsIOBufProfilerEnabled() { __builtin_trap() /* STUB: not implemented */; }

bool IsIOBufProfilerSamplable() { __builtin_trap() /* STUB: not implemented */; }

size_t IOBufSample::stack_hash_code() const { __builtin_trap() /* STUB: not implemented */; }

IOBufProfiler* IOBufProfiler::GetInstance() { __builtin_trap() /* STUB: not implemented */; }

IOBufProfiler::IOBufProfiler()
    : butil::SimpleThread("IOBufProfiler")
    , _stop(false)
    , _sleep_ms(MIN_SLEEP_MS) { __builtin_trap() /* STUB: not implemented */; }

IOBufProfiler::~IOBufProfiler() { __builtin_trap() /* STUB: not implemented */; }

void IOBufProfiler::Submit(IOBufSample* s) { __builtin_trap() /* STUB: not implemented */; }

void IOBufProfiler::Dump(IOBufSample* s) { __builtin_trap() /* STUB: not implemented */; }

IOBufSample* IOBufSample::Copy(IOBufSample* ref) { __builtin_trap() /* STUB: not implemented */; }

IOBufRefSampleSharedPtr IOBufSample::CopyAndSharedWithDestroyer(IOBufSample* ref) { __builtin_trap() /* STUB: not implemented */; }

void IOBufProfiler::Flush2Disk(const char* filename) { __builtin_trap() /* STUB: not implemented */; }

void IOBufProfiler::StopAndJoin() { __builtin_trap() /* STUB: not implemented */; }

void IOBufProfiler::Run() { __builtin_trap() /* STUB: not implemented */; }

void IOBufProfiler::Consume() { __builtin_trap() /* STUB: not implemented */; }

void SubmitIOBufSample(IOBuf::Block* block, int64_t ref) { __builtin_trap() /* STUB: not implemented */; }

bool IOBufProfilerFlush(const char* filename) { __builtin_trap() /* STUB: not implemented */; }

}