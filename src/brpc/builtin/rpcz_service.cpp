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


#include <ostream>
#include <iomanip>
#include <gflags/gflags.h>
#include "butil/string_printf.h"
#include "butil/string_splitter.h"
#include "butil/macros.h"
#include "butil/time.h"
#include "brpc/closure_guard.h"        // ClosureGuard
#include "brpc/controller.h"           // Controller
#include "brpc/builtin/common.h"
#include "brpc/server.h"
#include "brpc/errno.pb.h"
#include "brpc/span.h"
#include "brpc/builtin/rpcz_service.h"


namespace brpc {

// Defined in span.cpp
bool has_span_db();

DEFINE_bool(enable_rpcz, false, "Turn on rpcz");
BRPC_VALIDATE_GFLAG(enable_rpcz, PassValidate);

DEFINE_bool(rpcz_hex_log_id, false, "Show log_id in hexadecimal");
BRPC_VALIDATE_GFLAG(rpcz_hex_log_id, PassValidate);

struct Hex {
    explicit Hex(uint64_t val) : _val(val) { __builtin_trap() /* STUB: not implemented */; }
    uint64_t _val;
};

inline std::ostream& operator<<(std::ostream& os, const Hex& h) { __builtin_trap() /* STUB: not implemented */; }

void RpczService::enable(::google::protobuf::RpcController* cntl_base,
                         const ::brpc::RpczRequest*,
                         ::brpc::RpczResponse*,
                         ::google::protobuf::Closure* done) { __builtin_trap() /* STUB: not implemented */; }

void RpczService::disable(::google::protobuf::RpcController* cntl_base,
                          const ::brpc::RpczRequest*,
                          ::brpc::RpczResponse*,
                          ::google::protobuf::Closure* done) { __builtin_trap() /* STUB: not implemented */; }

void RpczService::hex_log_id(::google::protobuf::RpcController* cntl_base,
                             const ::brpc::RpczRequest*,
                             ::brpc::RpczResponse*,
                             ::google::protobuf::Closure* done) { __builtin_trap() /* STUB: not implemented */; }

void RpczService::dec_log_id(::google::protobuf::RpcController* cntl_base,
                             const ::brpc::RpczRequest*,
                             ::brpc::RpczResponse*,
                             ::google::protobuf::Closure* done) { __builtin_trap() /* STUB: not implemented */; }

void RpczService::stats(::google::protobuf::RpcController* cntl_base,
                        const ::brpc::RpczRequest*,
                        ::brpc::RpczResponse*,
                        ::google::protobuf::Closure* done) { __builtin_trap() /* STUB: not implemented */; }

inline void PrintRealTime(std::ostream& os, int64_t tm) { __builtin_trap() /* STUB: not implemented */; }

static void PrintElapse(std::ostream& os, int64_t cur_time,
                        int64_t* last_time) { __builtin_trap() /* STUB: not implemented */; }

static void PrintAnnotations(
    std::ostream& os, int64_t cur_time, int64_t* last_time,
    SpanInfoExtractor** extractors, int num_extr, const RpczSpan* span) { __builtin_trap() /* STUB: not implemented */; }

static bool PrintAnnotationsAndRealTimeSpan(
    std::ostream& os, int64_t cur_time, int64_t* last_time,
    SpanInfoExtractor** extr, int num_extr, const RpczSpan* span) { __builtin_trap() /* STUB: not implemented */; }

inline int64_t GetStartRealTime(const RpczSpan& span) { __builtin_trap() /* STUB: not implemented */; }

struct CompareByStartRealTime {
    bool operator()(const RpczSpan& s1, const RpczSpan& s2) const { __builtin_trap() /* STUB: not implemented */; }
};

static butil::ip_t loopback_ip = butil::IP_ANY;
static int ALLOW_UNUSED init_loopback_ip_dummy = butil::str2ip("127.0.0.1", &loopback_ip);

static void PrintClientSpan(
    std::ostream& os, const RpczSpan& span,
    int64_t* last_time, SpanInfoExtractor* server_extr, bool use_html) { __builtin_trap() /* STUB: not implemented */; }

static void PrintClientSpan(std::ostream& os,const RpczSpan& span,
                            bool use_html) { __builtin_trap() /* STUB: not implemented */; }

static void PrintBthreadSpan(std::ostream& os, const RpczSpan& span, int64_t* last_time,
                             SpanInfoExtractor* server_extr, bool use_html) { __builtin_trap() /* STUB: not implemented */; }

static void PrintServerSpan(std::ostream& os, const RpczSpan& span,
                            bool use_html) { __builtin_trap() /* STUB: not implemented */; }

class RpczSpanFilter : public SpanFilter {
public:
    RpczSpanFilter()
        : _min_latency(std::numeric_limits<int64_t>::min())
        , _min_request_size(std::numeric_limits<int>::min())
        , _min_response_size(std::numeric_limits<int>::min())
        , _log_id(0)
        , _check_log_id(false)
        , _check_error_code(false)
        , _error_code(0)
    { __builtin_trap() /* STUB: not implemented */; }

    void CheckLatency(int64_t min_latency) { __builtin_trap() /* STUB: not implemented */; }

    void CheckRequest(int64_t min_request_size) { __builtin_trap() /* STUB: not implemented */; }

    void CheckResponse(int64_t min_response_size) { __builtin_trap() /* STUB: not implemented */; }

    void CheckLogId(uint64_t log_id) { __builtin_trap() /* STUB: not implemented */; }

    void CheckErrorCode(int error_code) { __builtin_trap() /* STUB: not implemented */; }
    
    bool Keep(const BriefSpan& span) { __builtin_trap() /* STUB: not implemented */; }

private:
    int64_t _min_latency;
    int _min_request_size;
    int _min_response_size;
    uint64_t _log_id;
    bool _check_log_id;
    bool _check_error_code;
    int _error_code;
};

static int64_t ParseDateTime(const std::string& time_str) { __builtin_trap() /* STUB: not implemented */; }

static bool ParseUint64(const std::string* str, uint64_t* val) { __builtin_trap() /* STUB: not implemented */; }

void RpczService::default_method(::google::protobuf::RpcController* cntl_base,
                                 const ::brpc::RpczRequest*,
                                 ::brpc::RpczResponse*,
                                 ::google::protobuf::Closure* done) { __builtin_trap() /* STUB: not implemented */; }

void RpczService::GetTabInfo(TabInfoList* info_list) const { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
