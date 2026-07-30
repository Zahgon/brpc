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

// Date: 2014/09/22 19:04:47

#include <pthread.h>
#include <set>                                  // std::set
#include <fstream>                              // std::ifstream
#include <sstream>                              // std::ostringstream
#include <gflags/gflags.h>
#include "butil/macros.h"                        // BAIDU_CASSERT
#include "butil/containers/flat_map.h"           // butil::FlatMap
#include "butil/scoped_lock.h"                   // BAIDU_SCOPE_LOCK
#include "butil/string_splitter.h"               // butil::StringSplitter
#include "butil/errno.h"                         // berror
#include "butil/time.h"                          // milliseconds_from_now
#include "butil/file_util.h"                     // butil::FilePath
#include "butil/threading/platform_thread.h"
#include "butil/reloadable_flags.h"
#include "bvar/gflag.h"
#include "bvar/variable.h"
#include "bvar/mvariable.h"

namespace bvar {

DEFINE_bool(save_series, true,
            "Save values of last 60 seconds, last 60 minutes,"
            " last 24 hours and last 30 days for plotting");

DEFINE_bool(quote_vector, true,
            "Quote description of Vector<> to make it valid to noah");

// Remember abort request before bvar_abort_on_same_name is initialized.
bool s_bvar_may_abort = false;
static bool validate_bvar_abort_on_same_name(const char*, bool v) { __builtin_trap() /* STUB: not implemented */; }
DEFINE_bool(bvar_abort_on_same_name, false, "Abort when names of bvar are same");
BUTIL_VALIDATE_GFLAG(bvar_abort_on_same_name, validate_bvar_abort_on_same_name);


DEFINE_bool(bvar_log_dumpped,  false,
            "[For debugging] print dumpped info"
            " into logstream before call Dumpper");
BUTIL_VALIDATE_GFLAG(bvar_log_dumpped, butil::PassValidate);

const size_t SUB_MAP_COUNT = 32;  // must be power of 2
BAIDU_CASSERT(!(SUB_MAP_COUNT & (SUB_MAP_COUNT - 1)), must_be_power_of_2);

class VarEntry {
public:
    VarEntry() : var(nullptr), display_filter(DISPLAY_ON_ALL) { __builtin_trap() /* STUB: not implemented */; }

    Variable* var;
    DisplayFilter display_filter;
};

typedef butil::FlatMap<std::string, VarEntry> VarMap;

struct VarMapWithLock : public VarMap {
    pthread_mutex_t mutex;

    VarMapWithLock() { __builtin_trap() /* STUB: not implemented */; }
};

// We have to initialize global map on need because bvar is possibly used
// before main().
static pthread_once_t s_var_maps_once = PTHREAD_ONCE_INIT;
static VarMapWithLock* s_var_maps = nullptr;

static void init_var_maps() { __builtin_trap() /* STUB: not implemented */; }

inline size_t sub_map_index(const std::string& str) { __builtin_trap() /* STUB: not implemented */; }

inline VarMapWithLock* get_var_maps() { __builtin_trap() /* STUB: not implemented */; }

inline VarMapWithLock& get_var_map(const std::string& name) { __builtin_trap() /* STUB: not implemented */; }

Variable::~Variable() { __builtin_trap() /* STUB: not implemented */; }

int Variable::expose_impl(const butil::StringPiece& prefix,
                          const butil::StringPiece& name,
                          DisplayFilter display_filter) { __builtin_trap() /* STUB: not implemented */; }

bool Variable::is_hidden() const { __builtin_trap() /* STUB: not implemented */; }

bool Variable::hide() { __builtin_trap() /* STUB: not implemented */; }

void Variable::list_exposed(std::vector<std::string>* names,
                            DisplayFilter display_filter) { __builtin_trap() /* STUB: not implemented */; }

size_t Variable::count_exposed() { __builtin_trap() /* STUB: not implemented */; }

int Variable::describe_exposed(const std::string& name, std::ostream& os,
                               bool quote_string,
                               DisplayFilter display_filter) { __builtin_trap() /* STUB: not implemented */; }

std::string Variable::describe_exposed(const std::string& name,
                                       bool quote_string,
                                       DisplayFilter display_filter) { __builtin_trap() /* STUB: not implemented */; }

std::string Variable::get_description() const { __builtin_trap() /* STUB: not implemented */; }

#ifdef BAIDU_INTERNAL
void Variable::get_value(boost::any* value) const { __builtin_trap() /* STUB: not implemented */; }
#endif

int Variable::describe_series_exposed(const std::string& name,
                                      std::ostream& os,
                                      const SeriesOptions& options) { __builtin_trap() /* STUB: not implemented */; }

#ifdef BAIDU_INTERNAL
int Variable::get_exposed(const std::string& name, boost::any* value) { __builtin_trap() /* STUB: not implemented */; }
#endif

// TODO(gejun): This is copied from otherwhere, common it if possible.

// Underlying buffer to store logs. Comparing to using std::ostringstream
// directly, this utility exposes more low-level methods so that we avoid
// creation of std::string which allocates memory internally.
class CharArrayStreamBuf : public std::streambuf {
public:
    explicit CharArrayStreamBuf() : _data(nullptr), _size(0) { __builtin_trap() /* STUB: not implemented */; }
    ~CharArrayStreamBuf();

    int overflow(int ch) override;
    int sync() override;
    void reset();
    butil::StringPiece data() { __builtin_trap() /* STUB: not implemented */; }

private:
    char* _data;
    size_t _size;
};

CharArrayStreamBuf::~CharArrayStreamBuf() { __builtin_trap() /* STUB: not implemented */; }

int CharArrayStreamBuf::overflow(int ch) { __builtin_trap() /* STUB: not implemented */; }

int CharArrayStreamBuf::sync() { __builtin_trap() /* STUB: not implemented */; }

void CharArrayStreamBuf::reset() { __builtin_trap() /* STUB: not implemented */; }


// Written by Jack Handy
// <A href="mailto:jakkhandy@hotmail.com">jakkhandy@hotmail.com</A>
inline bool wildcmp(const char* wild, const char* str, char question_mark) { __builtin_trap() /* STUB: not implemented */; }

class WildcardMatcher {
public:
    WildcardMatcher(const std::string& wildcards,
                    char question_mark,
                    bool on_both_empty)
        : _question_mark(question_mark)
        , _on_both_empty(on_both_empty) { __builtin_trap() /* STUB: not implemented */; }
    
    bool match(const std::string& name) const { __builtin_trap() /* STUB: not implemented */; }

    const std::vector<std::string>& wildcards() const { __builtin_trap() /* STUB: not implemented */; }
    const std::set<std::string>& exact_names() const { __builtin_trap() /* STUB: not implemented */; }

private:
    char _question_mark;
    bool _on_both_empty;
    std::vector<std::string> _wcs;
    std::set<std::string> _exact;
};

DumpOptions::DumpOptions()
    : quote_string(true)
    , question_mark('?')
    , display_filter(DISPLAY_ON_PLAIN_TEXT)
{ __builtin_trap() /* STUB: not implemented */; }

int Variable::dump_exposed(Dumper* dumper, const DumpOptions* poptions) { __builtin_trap() /* STUB: not implemented */; }


// ============= export to files ==============

std::string read_command_name() { __builtin_trap() /* STUB: not implemented */; }

class FileDumper : public Dumper {
public:
    FileDumper(const std::string& filename, butil::StringPiece s/*prefix*/)
        : _filename(filename), _fp(nullptr) { __builtin_trap() /* STUB: not implemented */; }

    ~FileDumper() { __builtin_trap() /* STUB: not implemented */; }
    void close() { __builtin_trap() /* STUB: not implemented */; }

protected:
    bool dump_impl(const std::string& name, const butil::StringPiece& desc, const std::string& separator) { __builtin_trap() /* STUB: not implemented */; }
private:
    std::string _filename;
    FILE* _fp;
    std::string _prefix;
};

class CommonFileDumper : public FileDumper {
public:
    CommonFileDumper(const std::string& filename, butil::StringPiece prefix)
        : FileDumper(filename, prefix)
        , _separator(":") { __builtin_trap() /* STUB: not implemented */; }
    bool dump(const std::string& name, const butil::StringPiece& desc) { __builtin_trap() /* STUB: not implemented */; }
private:
    std::string _separator;
};

class PrometheusFileDumper : public FileDumper {
public:
    PrometheusFileDumper(const std::string& filename, butil::StringPiece prefix)
        : FileDumper(filename, prefix)
        , _separator(" ") { __builtin_trap() /* STUB: not implemented */; }
    bool dump(const std::string& name, const butil::StringPiece& desc) { __builtin_trap() /* STUB: not implemented */; }
private:
    std::string _separator;
};

class FileDumperGroup : public Dumper {
public:
    FileDumperGroup(std::string tabs, std::string filename, 
                     butil::StringPiece s/*prefix*/) { __builtin_trap() /* STUB: not implemented */; }
    ~FileDumperGroup() { __builtin_trap() /* STUB: not implemented */; }

    bool dump(const std::string& name, const butil::StringPiece& desc) override { __builtin_trap() /* STUB: not implemented */; }
private:
    std::vector<std::pair<FileDumper *, WildcardMatcher*> > dumpers;
};

static pthread_once_t dumping_thread_once = PTHREAD_ONCE_INIT;
static bool created_dumping_thread = false;
static pthread_mutex_t dump_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t dump_cond = PTHREAD_COND_INITIALIZER;

DEFINE_bool(bvar_dump, false,
            "Create a background thread dumping all bvar periodically, "
            "all bvar_dump_* flags are not effective when this flag is off");
DEFINE_int32(bvar_dump_interval, 10, "Seconds between consecutive dump");
DEFINE_string(bvar_dump_file, "monitor/bvar.<app>.data", "Dump bvar into this file");
DEFINE_string(bvar_dump_include, "", "Dump bvar matching these wildcards, "
              "separated by semicolon(;), empty means including all");
DEFINE_string(bvar_dump_exclude, "", "Dump bvar excluded from these wildcards, "
              "separated by semicolon(;), empty means no exclusion");
DEFINE_string(bvar_dump_prefix, "<app>", "Every dumped name starts with this prefix");
DEFINE_string(bvar_dump_tabs, "latency=*_latency*"
                              ";qps=*_qps*"
                              ";error=*_error*"
                              ";system=*process_*,*malloc_*,*kernel_*",
              "Dump bvar into different tabs according to the filters (separated by semicolon), "
              "format: *(tab_name=wildcards;)");

DEFINE_bool(mbvar_dump, false,
            "Create a background thread dumping(shares the same thread as bvar_dump) all mbvar periodically, "
            "all mbvar_dump_* flags are not effective when this flag is off");
DEFINE_string(mbvar_dump_file, "monitor/mbvar.<app>.data", "Dump mbvar into this file");
DEFINE_string(mbvar_dump_prefix, "<app>", "Every dumped name starts with this prefix");
DEFINE_string(mbvar_dump_format, "common", "Dump mbvar write format");

#if !defined(BVAR_NOT_LINK_DEFAULT_VARIABLES)
// Expose bvar-releated gflags so that they're collected by noah.
// Maybe useful when debugging process of monitoring.
static GFlag s_gflag_bvar_dump_interval("bvar_dump_interval");
#endif

// The background thread to export all bvar periodically.
static void* dumping_thread(void*) { __builtin_trap() /* STUB: not implemented */; }

static void launch_dumping_thread() { __builtin_trap() /* STUB: not implemented */; }

// Start dumping_thread for only once.
static bool enable_dumping_thread() { __builtin_trap() /* STUB: not implemented */; }

static bool validate_bvar_dump(const char*, bool enabled) { __builtin_trap() /* STUB: not implemented */; }
BUTIL_VALIDATE_GFLAG(bvar_dump, validate_bvar_dump);

// validators (to make these gflags reloadable in brpc)
static bool validate_bvar_dump_interval(const char*, int32_t v) { __builtin_trap() /* STUB: not implemented */; }
BUTIL_VALIDATE_GFLAG(bvar_dump_interval, validate_bvar_dump_interval);

static bool wakeup_dumping_thread(const char*, const std::string&) { __builtin_trap() /* STUB: not implemented */; }

const bool ALLOW_UNUSED dummy_bvar_dump_file = GFLAGS_NAMESPACE::RegisterFlagValidator(
    &FLAGS_bvar_dump_file, wakeup_dumping_thread);
const bool ALLOW_UNUSED dummy_bvar_dump_filter = GFLAGS_NAMESPACE::RegisterFlagValidator(
    &FLAGS_bvar_dump_include, wakeup_dumping_thread);
const bool ALLOW_UNUSED dummy_bvar_dump_exclude = GFLAGS_NAMESPACE::RegisterFlagValidator(
    &FLAGS_bvar_dump_exclude, wakeup_dumping_thread);
const bool ALLOW_UNUSED dummy_bvar_dump_prefix = GFLAGS_NAMESPACE::RegisterFlagValidator(
    &FLAGS_bvar_dump_prefix, wakeup_dumping_thread);
const bool ALLOW_UNUSED dummy_bvar_dump_tabs = GFLAGS_NAMESPACE::RegisterFlagValidator(
    &FLAGS_bvar_dump_tabs, wakeup_dumping_thread);

BUTIL_VALIDATE_GFLAG(mbvar_dump, validate_bvar_dump);
const bool ALLOW_UNUSED dummy_mbvar_dump_prefix = GFLAGS_NAMESPACE::RegisterFlagValidator(
    &FLAGS_mbvar_dump_prefix, wakeup_dumping_thread);
const bool ALLOW_UNUSED dump_mbvar_dump_file = GFLAGS_NAMESPACE::RegisterFlagValidator(
    &FLAGS_mbvar_dump_file, wakeup_dumping_thread);

static bool validate_mbvar_dump_format(const char*, const std::string& format) { __builtin_trap() /* STUB: not implemented */; }

const bool ALLOW_UNUSED dummy_mbvar_dump_format = GFLAGS_NAMESPACE::RegisterFlagValidator(
    &FLAGS_mbvar_dump_format, validate_mbvar_dump_format);

void to_underscored_name(std::string* name, const butil::StringPiece& src) { __builtin_trap() /* STUB: not implemented */; }

// UT don't need default variables.
#if !defined(BVAR_NOT_LINK_DEFAULT_VARIABLES)
// Without these, default_variables.o are stripped.
// At least working in gcc 4.8
extern int do_link_default_variables;
int dummy = do_link_default_variables;
#endif

}  // namespace bvar
