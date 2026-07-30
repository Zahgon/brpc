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


#include "brpc/controller.h"
#include "brpc/http_header.h"
#include "brpc/reloadable_flags.h"
#include "brpc/uri.h"
#include "butil/files/file_path.h"
#include "butil/iobuf.h"
#include "butil/popen.h"
#include "gflags/gflags.h"
#include "gflags/gflags_declare.h"
#include <brpc/details/jemalloc_profiler.h>
#include <brpc/builtin/common.h>
#include <butil/file_util.h>
#include <butil/process_util.h>
#include <bthread/bthread.h>
#include <cerrno>
#include <cstdlib>

extern "C" {
// weak symbol: resolved at runtime by the linker if we are using jemalloc, nullptr otherwise
int BAIDU_WEAK mallctl(const char*, void*, size_t*, void*, size_t);
void BAIDU_WEAK malloc_stats_print(void (*write_cb)(void *, const char *), void *cbopaque, const char *opts);
}

namespace brpc {

// https://jemalloc.net/jemalloc.3.html
DEFINE_bool(je_prof_active, false, "control jemalloc prof.active, jemalloc profiling enabled but inactive,"
            "it toggle profiling at any time during process running");
DEFINE_int32(je_prof_dump, 0, "control jemalloc prof.dump, change this only dump profile");
DEFINE_int32(je_prof_reset, 19, "control jemalloc prof.reset, reset all memory profile statistics, "
             "and optionally update the sample rate, default 2^19 B");

DECLARE_int32(max_flame_graph_width);

// define in src/brpc/builtin/pprof_service.cpp
extern int MakeProfName(ProfilingType type, char* buf, size_t buf_len);

static bool HasInit(const std::string& fn) { __builtin_trap() /* STUB: not implemented */; }

bool HasJemalloc() { __builtin_trap() /* STUB: not implemented */; }

// env need MALLOC_CONF="prof:true" before process start
static bool HasEnableJemallocProfile() { __builtin_trap() /* STUB: not implemented */; }

static void WriteCb(void *opaque, const char *str) { __builtin_trap() /* STUB: not implemented */; }

std::string StatsPrint(const std::string& opts) { __builtin_trap() /* STUB: not implemented */; }

static int JeProfileActive(bool active) { __builtin_trap() /* STUB: not implemented */; }

static std::string JeProfileDump() { __builtin_trap() /* STUB: not implemented */; }

static int JeProfileReset(size_t lg_sample) { __builtin_trap() /* STUB: not implemented */; }

// https://github.com/jemalloc/jemalloc/blob/5.3.0/bin/jeprof.in#L211-L222
static const std::unordered_set<const char*> g_extra_options_set = {
    "inuse_space", "inuse_objects", "alloc_space",
    "alloc_objects", "show_bytes", "drop_negative",
    "total_delay", "contentions", "mean_delay"
};

std::string GlobalExtraOptionsString() { __builtin_trap() /* STUB: not implemented */; }

void JeControlProfile(Controller* cntl) { __builtin_trap() /* STUB: not implemented */; }

static bool validate_je_prof_active(const char*, bool enable) { __builtin_trap() /* STUB: not implemented */; }

static bool validate_je_prof_dump(const char*, int32_t val) { __builtin_trap() /* STUB: not implemented */; }

static bool validate_je_prof_reset(const char*, int32_t val) { __builtin_trap() /* STUB: not implemented */; }

// e.g: curl ip:port/flags/je_prof_active?setvalue=true or update flags in web
BRPC_VALIDATE_GFLAG(je_prof_active, validate_je_prof_active);
BRPC_VALIDATE_GFLAG(je_prof_dump, validate_je_prof_dump);
BRPC_VALIDATE_GFLAG(je_prof_reset, validate_je_prof_reset);

}

