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


#include <gflags/gflags.h>
#include <fcntl.h>                    // O_CREAT
#include "butil/file_util.h"
#include "butil/raw_pack.h"
#include "butil/unique_ptr.h"
#include "butil/fast_rand.h"
#include "butil/files/file_enumerator.h"
#include "bvar/bvar.h"
#include "brpc/log.h"
#include "brpc/reloadable_flags.h"
#include "brpc/rpc_dump.h"
#include "brpc/protocol.h"

namespace bvar {
std::string read_command_name();
}

namespace brpc {

DECLARE_uint64(max_body_size);

#define DUMPED_FILE_PREFIX "requests"

// Layout of dumped files:
// <rpc_dump_dir>/<DUMPED_FILE_PREFIX>.yyyymmdd_hhmmss_uuuuus
// <rpc_dump_dir>/<DUMPED_FILE_PREFIX>.yyyymmdd_hhmmss_uuuuus
// ...
// <rpc_dump_dir>/<DUMPED_FILE_PREFIX>.yyyymmdd_hhmmss_uuuuus

DEFINE_bool(rpc_dump, false,
            "Dump requests into files so that they can replayed "
            "laterly. Flags prefixed with \"rpc_dump_\" are not effective "
            "until this flag is true");
DEFINE_string(rpc_dump_dir, "./rpc_data/rpc_dump/<app>",
              "The directory of dumped files, will be cleaned "
              "if it exists when this process starts");
DEFINE_int32(rpc_dump_max_files, 32,
             "Max number of dumped files in a directory. "
             "If new file is needed, oldest file is removed.");
DEFINE_int32(rpc_dump_max_requests_in_one_file, 1000,
             "Max number of requests in one dumped file");

BRPC_VALIDATE_GFLAG(rpc_dump, PassValidate);
BRPC_VALIDATE_GFLAG(rpc_dump_max_requests_in_one_file, PositiveInteger);
BRPC_VALIDATE_GFLAG(rpc_dump_max_files, PositiveInteger);

static const size_t UNWRITTEN_BUFSIZE = 1024 * 1024;
static const int64_t FLUSH_TIMEOUT = 2000000L; // 2s

class RpcDumpContext {
public:
    void SaveFlags();

    void SetRound(size_t round);
    
    void Dump(size_t round, SampledRequest*);
    
    static bool Serialize(butil::IOBuf& buf, SampledRequest* sample);
    
    RpcDumpContext()
        : _cur_req_count(0)
        , _cur_fd(-1)
        , _last_round(0)
        , _max_requests_in_one_file(0)
        , _max_files(0)
        , _sched_write_time(butil::gettimeofday_us() + FLUSH_TIMEOUT)
        , _last_file_time(0)
    { __builtin_trap() /* STUB: not implemented */; }
    ~RpcDumpContext() { __builtin_trap() /* STUB: not implemented */; }
    
private:
    std::string _command_name;
    int _cur_req_count; // written #req in current file
    int _cur_fd;        // fd of current file
    size_t _last_round;
    // save gflags which could be reloaded at anytime.
    int _max_requests_in_one_file;
    int _max_files;
    int64_t _sched_write_time;     // duetime of last write
    int64_t _last_file_time;  // time for the postfix of last file
    // the queue for remembering oldest file to remove.
    std::deque<std::string> _filenames;
    butil::FilePath _dir;
    // current filename, being here just to reuse memory.
    std::string _cur_filename;
    // buffering output to file so they can be written in batch.
    butil::IOBuf _unwritten_buf;
};

bvar::CollectorSpeedLimit g_rpc_dump_sl = BVAR_COLLECTOR_SPEED_LIMIT_INITIALIZER;
static RpcDumpContext* g_rpc_dump_ctx = NULL;

void SampledRequest::dump_and_destroy(size_t round) { __builtin_trap() /* STUB: not implemented */; }

void SampledRequest::destroy() { __builtin_trap() /* STUB: not implemented */; }

// Save gflags which could be reloaded at anytime.
void RpcDumpContext::SaveFlags() { __builtin_trap() /* STUB: not implemented */; }

// Dump a request.
void RpcDumpContext::Dump(size_t round, SampledRequest* sample) { __builtin_trap() /* STUB: not implemented */; }

bool RpcDumpContext::Serialize(butil::IOBuf& buf, SampledRequest* sample) { __builtin_trap() /* STUB: not implemented */; }

SampleIterator::SampleIterator(const butil::StringPiece& dir)
    : _cur_fd(-1)
    , _enum(NULL)
    , _dir(std::string(dir.data(), dir.size())) { __builtin_trap() /* STUB: not implemented */; }

SampleIterator::~SampleIterator() { __builtin_trap() /* STUB: not implemented */; }

SampledRequest* SampleIterator::Next() { __builtin_trap() /* STUB: not implemented */; }

SampledRequest* SampleIterator::Pop(butil::IOBuf& buf, bool* format_error) { __builtin_trap() /* STUB: not implemented */; }

#undef DUMPED_FILE_PREFIX

} // namespace brpc
