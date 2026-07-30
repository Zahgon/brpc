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


#include <netinet/in.h>
#include <functional>
#include <gflags/gflags.h>
#include <leveldb/db.h>
#include <leveldb/comparator.h>
#include "bthread/bthread.h"
#include "butil/scoped_lock.h"
#include "butil/thread_local.h"
#include "butil/string_printf.h"
#include "butil/time.h"
#include "butil/logging.h"
#include "butil/object_pool.h"
#include "butil/fast_rand.h"
#include "butil/file_util.h"
#include "butil/files/file_enumerator.h"
#include "brpc/shared_object.h"
#include "brpc/reloadable_flags.h"
#include "brpc/span.h"

#define BRPC_SPAN_INFO_SEP "\1"

namespace brpc {

// Callback for creating a new bthread span when creating a new bthread.
// This is called by bthread layer when BTHREAD_INHERIT_SPAN flag is set.
// Returns a heap-allocated weak_ptr<Span>* as void*, or NULL if span creation fails.
void* CreateBthreadSpanAsVoid() { __builtin_trap() /* STUB: not implemented */; }

void DestroyRpczParentSpan(void* ptr) { __builtin_trap() /* STUB: not implemented */; }

void EndBthreadSpan() { __builtin_trap() /* STUB: not implemented */; }

void SetTlsParentSpan(std::shared_ptr<Span> span) { __builtin_trap() /* STUB: not implemented */; }

std::shared_ptr<Span> GetTlsParentSpan() { __builtin_trap() /* STUB: not implemented */; }

void ClearTlsParentSpan() { __builtin_trap() /* STUB: not implemented */; }

bool HasTlsParentSpan() { __builtin_trap() /* STUB: not implemented */; }


void SpanDeleter::operator()(Span* r) const { __builtin_trap() /* STUB: not implemented */; }

const int64_t SPAN_DELETE_INTERVAL_US = 10000000L/*10s*/;

DEFINE_string(rpcz_database_dir, "./rpc_data/rpcz",
              "For storing requests/contexts collected by rpcz.");

// TODO: collected per second is customizable.
// const int32_t MAX_RPCZ_MAX_SPAN_PER_SECOND = 10000;
// DEFINE_int32(rpcz_max_span_per_second, MAX_RPCZ_MAX_SPAN_PER_SECOND,
//              "Index so many spans per second at most");
// static bool validate_rpcz_max_span_per_second(const char*, int32_t val) {
//     return (val >= 1 && val <= MAX_RPCZ_MAX_SPAN_PER_SECOND);
// }
// BRPC_VALIDATE_GFLAG(rpcz_max_span_per_second,
//                          validate_rpcz_max_span_per_second);

DEFINE_int32(rpcz_keep_span_seconds, 3600,
             "Keep spans for at most so many seconds");
BRPC_VALIDATE_GFLAG(rpcz_keep_span_seconds, PositiveInteger);

DEFINE_bool(rpcz_keep_span_db, false, "Don't remove DB of rpcz at program's exit");

DEFINE_int64(rpcz_save_span_min_latency_us, 0, "The minimum latency microseconds of span saved");
BRPC_VALIDATE_GFLAG(rpcz_save_span_min_latency_us, NonNegativeInteger);

struct IdGen {
    bool init;
    uint16_t seq;
    uint64_t current_random;
    butil::FastRandSeed seed;
};

static __thread IdGen tls_trace_id_gen = { false, 0, 0, { { 0, 0 } } };
static __thread IdGen tls_span_id_gen = { false, 0, 0, { { 0, 0 } } };

inline uint64_t UpdateTLSRandom64(IdGen* g) { __builtin_trap() /* STUB: not implemented */; }

inline uint64_t GenerateSpanId() { __builtin_trap() /* STUB: not implemented */; }

inline uint64_t GenerateTraceId() { __builtin_trap() /* STUB: not implemented */; }

Span::Span(Forbidden) { __builtin_trap() /* STUB: not implemented */; }

Span::~Span() { __builtin_trap() /* STUB: not implemented */; }

std::shared_ptr<Span> Span::CreateClientSpan(const std::string& full_method_name,
                                             int64_t base_real_us) { __builtin_trap() /* STUB: not implemented */; }

std::shared_ptr<Span> Span::CreateBthreadSpan(const std::string& full_method_name,
                                              int64_t base_real_us) { __builtin_trap() /* STUB: not implemented */; }

inline const std::string& unknown_span_name() { __builtin_trap() /* STUB: not implemented */; }

std::shared_ptr<Span> Span::CreateServerSpan(
    const std::string& full_method_name,
    uint64_t trace_id, uint64_t span_id, uint64_t parent_span_id,
    int64_t base_real_us) { __builtin_trap() /* STUB: not implemented */; }

std::shared_ptr<Span> Span::CreateServerSpan(
    uint64_t trace_id, uint64_t span_id, uint64_t parent_span_id,
    int64_t base_real_us) { __builtin_trap() /* STUB: not implemented */; }

void Span::ResetServerSpanName(const std::string& full_method_name) { __builtin_trap() /* STUB: not implemented */; }

void Span::submit(int64_t cpuwide_us) { __builtin_trap() /* STUB: not implemented */; }

void Span::Annotate(const char* fmt, ...) { __builtin_trap() /* STUB: not implemented */; }

void Span::Annotate(const char* fmt, va_list args) { __builtin_trap() /* STUB: not implemented */; }

void Span::Annotate(const std::string& info) { __builtin_trap() /* STUB: not implemented */; }

void Span::AnnotateCStr(const char* info, size_t length) { __builtin_trap() /* STUB: not implemented */; }

size_t Span::CountClientSpans() const { __builtin_trap() /* STUB: not implemented */; }

int64_t Span::GetStartRealTimeUs() const { __builtin_trap() /* STUB: not implemented */; }

int64_t Span::GetEndRealTimeUs() const { __builtin_trap() /* STUB: not implemented */; }

SpanInfoExtractor::SpanInfoExtractor(const char* info)
    : _sp(info, *BRPC_SPAN_INFO_SEP) { __builtin_trap() /* STUB: not implemented */; }

bool SpanInfoExtractor::PopAnnotation(
    int64_t before_this_time, int64_t* time, std::string* annotation) { __builtin_trap() /* STUB: not implemented */; }

bool CanAnnotateSpan() { __builtin_trap() /* STUB: not implemented */; }

void AnnotateSpan(const char* fmt, ...) { __builtin_trap() /* STUB: not implemented */; }

void AnnotateSpanEx(std::shared_ptr<Span> span, const char* fmt, ...) { __builtin_trap() /* STUB: not implemented */; }

class SpanDB : public SharedObject {
public:
    leveldb::DB* id_db;
    leveldb::DB* time_db;
    std::string id_db_name;
    std::string time_db_name;

    SpanDB() : id_db(NULL), time_db(NULL) { __builtin_trap() /* STUB: not implemented */; }
    static SpanDB* Open();
    leveldb::Status Index(std::shared_ptr<const Span> span, std::string* value_buf);
    leveldb::Status RemoveSpansBefore(int64_t tm);

private:
    static void Swap(SpanDB& db1, SpanDB& db2) { __builtin_trap() /* STUB: not implemented */; }

    ~SpanDB() { __builtin_trap() /* STUB: not implemented */; }
};

static bool started_span_indexing = false;
static pthread_once_t start_span_indexing_once = PTHREAD_ONCE_INIT;
static int64_t g_last_time_key = 0;
static int64_t g_last_delete_tm = 0;

// Following variables are monitored by builtin services, thus non-static.
static pthread_mutex_t g_span_db_mutex = PTHREAD_MUTEX_INITIALIZER;
static bool g_span_ending = false;  // don't open span again if this var is true.
// Can't use intrusive_ptr which has ctor/dtor issues.
static SpanDB* g_span_db = NULL;
bool has_span_db() { __builtin_trap() /* STUB: not implemented */; }
bvar::CollectorSpeedLimit g_span_sl = BVAR_COLLECTOR_SPEED_LIMIT_INITIALIZER;
static bvar::DisplaySamplingRatio s_display_sampling_ratio(
    "rpcz_sampling_ratio", &g_span_sl);

struct SpanEarlier {
    bool operator()(const bvar::Collected* c1, const bvar::Collected* c2) const { __builtin_trap() /* STUB: not implemented */; }
};
class SpanPreprocessor : public bvar::CollectorPreprocessor {
public:
    void process(std::vector<bvar::Collected*> & list) { __builtin_trap() /* STUB: not implemented */; }
};
static SpanPreprocessor* g_span_prep = NULL;

bvar::CollectorSpeedLimit* Span::speed_limit() { __builtin_trap() /* STUB: not implemented */; }

bvar::CollectorPreprocessor* Span::preprocessor() { __builtin_trap() /* STUB: not implemented */; }

static void ResetSpanDB(SpanDB* db) { __builtin_trap() /* STUB: not implemented */; }

static void RemoveSpanDB() { __builtin_trap() /* STUB: not implemented */; }

static void StartSpanIndexing() { __builtin_trap() /* STUB: not implemented */; }

static int StartIndexingIfNeeded() { __builtin_trap() /* STUB: not implemented */; }

inline int GetSpanDB(butil::intrusive_ptr<SpanDB>* db) { __builtin_trap() /* STUB: not implemented */; }

void Span::Submit(std::shared_ptr<Span> span, int64_t cpuwide_time_us) { __builtin_trap() /* STUB: not implemented */; }

static void Span2Proto(const Span* span, RpczSpan* out) { __builtin_trap() /* STUB: not implemented */; }

inline void ToBigEndian(uint64_t n, uint32_t* buf) { __builtin_trap() /* STUB: not implemented */; }

inline uint64_t ToLittleEndian(const uint32_t* buf) { __builtin_trap() /* STUB: not implemented */; }

SpanDB* SpanDB::Open() { __builtin_trap() /* STUB: not implemented */; }

leveldb::Status SpanDB::Index(std::shared_ptr<const Span> span, std::string* value_buf) { __builtin_trap() /* STUB: not implemented */; }

// NOTE: may take more than 100ms
leveldb::Status SpanDB::RemoveSpansBefore(int64_t tm) { __builtin_trap() /* STUB: not implemented */; }

// Write span into leveldb.
void Span::dump_to_db() { __builtin_trap() /* STUB: not implemented */; }

// ========== SpanContainer ============

// Destroy the span container without persisting to database.
// This is called in abnormal scenarios:
// 1. When the pending sample queue is full (to prevent memory explosion)
// 2. When grab_thread hasn't run for too long (system overload)
// In these cases, we discard the span quickly without expensive I/O.
void SpanContainer::destroy() { __builtin_trap() /* STUB: not implemented */; }

// The round parameter is required by bvar::Collected interface but unused here.
// Other implementations (e.g., SampledRequest in rpc_dump.cpp) use it to detect
// new batches and trigger per-round operations like reloading gflags or switching
// output files. SpanContainer doesn't need batch-level operations since it writes
// directly to leveldb without buffering or configuration reloading.
void SpanContainer::dump_and_destroy(size_t round) { __builtin_trap() /* STUB: not implemented */; }

void SpanContainer::submit(int64_t cpuwide_us) { __builtin_trap() /* STUB: not implemented */; }

bvar::CollectorSpeedLimit* SpanContainer::speed_limit() { __builtin_trap() /* STUB: not implemented */; }

// =====================================

int FindSpan(uint64_t trace_id, uint64_t span_id, RpczSpan* response) { __builtin_trap() /* STUB: not implemented */; }

void FindSpans(uint64_t trace_id, std::deque<RpczSpan>* out) { __builtin_trap() /* STUB: not implemented */; }

void ListSpans(int64_t starting_realtime, size_t max_scan,
               std::deque<BriefSpan>* out, SpanFilter* filter) { __builtin_trap() /* STUB: not implemented */; }

void DescribeSpanDB(std::ostream& os) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
