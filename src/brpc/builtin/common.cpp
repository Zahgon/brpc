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


#include <iomanip>
#include <sys/time.h>
#include <fcntl.h>                           // O_RDONLY
#include <gflags/gflags.h>
#include "butil/logging.h"
#include "butil/fd_guard.h"                  // fd_guard
#include "butil/file_util.h"                 // butil::FilePath
#include "butil/third_party/murmurhash3/murmurhash3.h"
#include "butil/process_util.h"              // ReadCommandLine
#include "brpc/server.h"
#include "brpc/builtin/common.h"

namespace brpc {

DEFINE_string(rpc_profiling_dir, "./rpc_data/profiling",
              "For storing profiling results.");

bool UseHTML(const HttpHeader& header) { __builtin_trap() /* STUB: not implemented */; }

// Written by Jack Handy
// <A href="mailto:jakkhandy@hotmail.com">jakkhandy@hotmail.com</A>
inline bool url_wildcmp(const char* wild, const char* str) { __builtin_trap() /* STUB: not implemented */; }

bool MatchAnyWildcard(const std::string& name,
                      const std::vector<std::string>& wildcards) { __builtin_trap() /* STUB: not implemented */; }

void PrintRealDateTime(std::ostream& os, int64_t tm) { __builtin_trap() /* STUB: not implemented */; }

void PrintRealDateTime(std::ostream& os, int64_t tm,
                       bool ignore_microseconds) { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const PrintedAsDateTime& d) { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const Path& link) { __builtin_trap() /* STUB: not implemented */; }

const butil::EndPoint *Path::LOCAL = (butil::EndPoint *)0x01;

void AppendFileName(std::string* dir, const std::string& filename) { __builtin_trap() /* STUB: not implemented */; }

const char* gridtable_style() { __builtin_trap() /* STUB: not implemented */; }

const char* TabsHead() { __builtin_trap() /* STUB: not implemented */; }

const char* logo() { __builtin_trap() /* STUB: not implemented */; }

const char* ProfilingType2String(ProfilingType t) { __builtin_trap() /* STUB: not implemented */; }

int FileChecksum(const char* file_path, unsigned char* checksum) { __builtin_trap() /* STUB: not implemented */; }

static pthread_once_t create_program_name_once = PTHREAD_ONCE_INIT;
static const char* s_program_name = "unknown";
static char s_cmdline[256];
static void CreateProgramName() { __builtin_trap() /* STUB: not implemented */; }

const char* GetProgramName() { __builtin_trap() /* STUB: not implemented */; }

static pthread_once_t create_program_path_once = PTHREAD_ONCE_INIT;
static const char* s_program_path = "unknown";
static char s_program_exec_path[PATH_MAX];
static void CreateProgramPath() { __builtin_trap() /* STUB: not implemented */; }

const char* GetProgramPath() { __builtin_trap() /* STUB: not implemented */; }


static pthread_once_t compute_program_checksum_once = PTHREAD_ONCE_INIT;
static char s_program_checksum[33];
static const char s_alphabet[] = "0123456789abcdef";
static void ComputeProgramCHECKSUM() { __builtin_trap() /* STUB: not implemented */; }
const char* GetProgramChecksum() { __builtin_trap() /* STUB: not implemented */; }

bool SupportGzip(Controller* cntl) { __builtin_trap() /* STUB: not implemented */; }

void Time2GMT(time_t t, char* buf, size_t size) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
