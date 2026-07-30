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

// Date: 2012-10-08 23:53:50

#include "butil/logging.h"

#include <gflags/gflags.h>
DEFINE_bool(log_as_json, false, "Print log as a valid JSON");
DEFINE_bool(escape_log, false, "Escape log content before printing");

#if !BRPC_WITH_GLOG

#if defined(OS_WIN)
#include <io.h>
#include <windows.h>
typedef HANDLE FileHandle;
typedef HANDLE MutexHandle;
// Windows warns on using write().  It prefers _write().
#define write(fd, buf, count) _write(fd, buf, static_cast<unsigned int>(count))
// Windows doesn't define STDERR_FILENO.  Define it here.
#define STDERR_FILENO 2
#elif defined(OS_MACOSX)
#include <mach/mach.h>
#include <mach/mach_time.h>
#include <mach-o/dyld.h>
#elif defined(OS_POSIX)
#if defined(OS_NACL) || defined(OS_LINUX)
#include <sys/time.h> // timespec doesn't seem to be in <time.h>
#else
#include <sys/syscall.h>
#endif
#include <time.h>
#endif
#if defined(OS_POSIX)
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#define MAX_PATH PATH_MAX
typedef FILE* FileHandle;
typedef pthread_mutex_t* MutexHandle;
#endif

#include <algorithm>
#include <cstring>
#include <ctime>
#include <iomanip>
#include <ostream>
#include <string>

#include "butil/file_util.h"
#include "butil/debug/alias.h"
#include "butil/debug/debugger.h"
#include "butil/debug/stack_trace.h"
#include "butil/debug/leak_annotations.h"
#include "butil/posix/eintr_wrapper.h"
#include "butil/strings/string_util.h"
#include "butil/strings/stringprintf.h"
#include "butil/strings/utf_string_conversions.h"
#include "butil/synchronization/condition_variable.h"
#include "butil/threading/platform_thread.h"
#include "butil/threading/simple_thread.h"
#include "butil/object_pool.h"

#if defined(OS_POSIX)
#include "butil/errno.h"
#include "butil/fd_guard.h"
#endif
#if defined(OS_LINUX)
#include <fcntl.h>
#endif

#if defined(OS_ANDROID)
#include <android/log.h>
#endif

#include <map>
#include <vector>
#include <deque>
#include <limits>
#include "butil/atomicops.h"
#include "butil/thread_local.h"
#include "butil/scoped_lock.h"                        // BAIDU_SCOPED_LOCK
#include "butil/string_splitter.h"
#include "butil/time.h"
#include "butil/containers/doubly_buffered_data.h"
#include "butil/memory/singleton.h"
#include "butil/endpoint.h"
#include "butil/reloadable_flags.h"
#ifdef BAIDU_INTERNAL
#include "butil/comlog_sink.h"
#endif

extern "C" {
uint64_t BAIDU_WEAK bthread_self();
typedef struct {
    uint32_t index;    // index in KeyTable
    uint32_t version;  // ABA avoidance
} bthread_key_t;
int BAIDU_WEAK bthread_key_create(bthread_key_t* key,
                                  void (*destructor)(void* data));
int BAIDU_WEAK bthread_setspecific(bthread_key_t key, void* data);
void* BAIDU_WEAK bthread_getspecific(bthread_key_t key);
}

namespace logging {

DEFINE_bool(crash_on_fatal_log, false,
            "Crash process when a FATAL log is printed");
BUTIL_VALIDATE_GFLAG(crash_on_fatal_log, butil::PassValidate);

DEFINE_bool(print_stack_on_check, true,
            "Print the stack trace when a CHECK was failed");
BUTIL_VALIDATE_GFLAG(print_stack_on_check, butil::PassValidate);

DEFINE_int32(v, 0, "Show all VLOG(m) messages for m <= this."
             " Overridable by --vmodule.");
DEFINE_string(vmodule, "", "per-module verbose level."
              " Argument is a comma-separated list of MODULE_NAME=LOG_LEVEL."
              " MODULE_NAME is a glob pattern, matched against the filename base"
              " (that is, name ignoring .cpp/.h)."
              " LOG_LEVEL overrides any value given by --v.");

DEFINE_bool(log_pid, false, "Log process id");

DEFINE_bool(log_bid, true, "Log bthread id");

DEFINE_int32(minloglevel, 0, "Any log at or above this level will be "
             "displayed. Anything below this level will be silently ignored. "
             "0=INFO 1=NOTICE 2=WARNING 3=ERROR 4=FATAL");
BUTIL_VALIDATE_GFLAG(minloglevel, butil::NonNegativeInteger);

DEFINE_bool(log_hostname, false, "Add host after pid in each log so"
            " that we know where logs came from when using aggregation tools"
            " like ELK.");

DEFINE_bool(log_year, false, "Log year in datetime part in each log");

DEFINE_bool(log_func_name, false, "[DEPRECATED]Log function name in each log. "
                                  "Now DefaultLogSink logs function names by default. "
                                  "Customized LogSink can also log function names through "
                                  "corresponding OnLogMessage.");

DEFINE_bool(async_log, false, "Use async log");

DEFINE_bool(async_log_in_background_always, false, "Async log written in background always.");

DEFINE_int32(max_async_log_queue_size, 100000, "Max async log size. "
             "If current log count of async log > max_async_log_size, "
             "Use sync log to protect process.");

DEFINE_int32(sleep_to_flush_async_log_s, 0,
             "If the value > 0, sleep before atexit to flush async log");

namespace {

LoggingDestination logging_destination = LOG_DEFAULT;

// For BLOG_ERROR and above, always print to stderr.
const int kAlwaysPrintErrorLevel = BLOG_ERROR;

// Which log file to use? This is initialized by InitLogging or
// will be lazily initialized to the default value when it is
// first needed.
#if defined(OS_WIN)
typedef std::wstring PathString;
#else
typedef std::string PathString;
#endif
PathString* log_file_name = NULL;

// this file is lazily opened and the handle may be NULL
FileHandle log_file = NULL;

// Should we pop up fatal debug messages in a dialog?
bool show_error_dialogs = false;

// An assert handler override specified by the client to be called instead of
// the debug message dialog and process termination.
LogAssertHandler log_assert_handler = NULL;

BAIDU_VOLATILE_THREAD_LOCAL(int32_t, tls_log_pid, 0);
BAIDU_VOLATILE_THREAD_LOCAL(butil::PlatformThreadId, tls_log_tid, 0);

// Helper functions to wrap platform differences.

int32_t CurrentProcessId() {
#if defined(OS_WIN)
    return GetCurrentProcessId();
#elif defined(OS_POSIX)
    return getpid();
#endif
}

void DeleteFilePath(const PathString& log_name) { __builtin_trap() /* STUB: not implemented */; }

#if defined(OS_LINUX)
static PathString GetProcessName() { __builtin_trap() /* STUB: not implemented */; }
#endif

PathString GetDefaultLogFile() { __builtin_trap() /* STUB: not implemented */; }

// This class acts as a wrapper for locking the logging files.
// LoggingLock::Init() should be called from the main thread before any logging
// is done. Then whenever logging, be sure to have a local LoggingLock
// instance on the stack. This will ensure that the lock is unlocked upon
// exiting the frame.
// LoggingLocks can not be nested.
class LoggingLock {
public:
    LoggingLock() { __builtin_trap() /* STUB: not implemented */; }

    ~LoggingLock() { __builtin_trap() /* STUB: not implemented */; }

    static void Init(LogLockingState lock_log, const LogChar* new_log_file) { __builtin_trap() /* STUB: not implemented */; }

private:
    static void LockLogging() { __builtin_trap() /* STUB: not implemented */; }

    static void UnlockLogging() { __builtin_trap() /* STUB: not implemented */; }

    // The lock is used if log file locking is false. It helps us avoid problems
    // with multiple threads writing to the log file at the same time.
    static butil::Mutex* log_lock;

    // When we don't use a lock, we are using a global mutex. We need to do this
    // because LockFileEx is not thread safe.
#if defined(OS_WIN)
    static MutexHandle log_mutex;
#elif defined(OS_POSIX)
    static pthread_mutex_t log_mutex;
#endif

    static bool initialized;
    static LogLockingState lock_log_file;
};

// static
bool LoggingLock::initialized = false;
// static
butil::Mutex* LoggingLock::log_lock = NULL;
// static
LogLockingState LoggingLock::lock_log_file = LOCK_LOG_FILE;

#if defined(OS_WIN)
// static
MutexHandle LoggingLock::log_mutex = NULL;
#elif defined(OS_POSIX)
pthread_mutex_t LoggingLock::log_mutex = PTHREAD_MUTEX_INITIALIZER;
#endif

// Called by logging functions to ensure that debug_file is initialized
// and can be used for writing. Returns false if the file could not be
// initialized. debug_file will be NULL in this case.
bool InitializeLogFileHandle() { __builtin_trap() /* STUB: not implemented */; }

void CloseFile(FileHandle log) { __builtin_trap() /* STUB: not implemented */; }

void CloseLogFileUnlocked() { __builtin_trap() /* STUB: not implemented */; }

void Log2File(const std::string& log) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace

#if defined(OS_LINUX) || defined(OS_MACOSX)
typedef timeval TimeVal;
#else
struct TimeVal {
    time_t tv_sec;
};
#endif

TimeVal GetTimestamp() { __builtin_trap() /* STUB: not implemented */; }

struct BAIDU_CACHELINE_ALIGNMENT LogInfo {
    ~LogInfo() = default;
    void clear() {
        file.clear();
        func.clear();
        content.clear();
    }

    std::string file;
    std::string func;
    std::string content;
    TimeVal timestamp{};
    int severity{0};
    int line{0};
    // If `raw' is false, content has been a complete log.
    // If raw is true, a complete log consists of all properties of LogInfo.
    bool raw{false};
};

struct BAIDU_CACHELINE_ALIGNMENT LogRequest {
    static LogRequest* const UNCONNECTED;

    LogRequest* next{NULL};
    LogInfo log_info;
};

LogRequest* const LogRequest::UNCONNECTED = (LogRequest*)(intptr_t)-1;

class AsyncLogger : public butil::SimpleThread {
public:
    static AsyncLogger* GetInstance();

    void Log(const LogInfo& log_info);
    void Log(LogInfo&& log_info);
    void StopAndJoin();

private:
friend struct DefaultSingletonTraits<AsyncLogger>;

    static LogRequest _stop_req;

    AsyncLogger();
    ~AsyncLogger() override;

    static void AtExit() { __builtin_trap() /* STUB: not implemented */; }

    void LogImpl(LogRequest* log_req);

    void Run() override;

    void LogTask(LogRequest* req);

    bool IsLogComplete(LogRequest* old_head);

    void DoLog(LogRequest* req);
    void DoLog(const LogInfo& log_info);

    butil::atomic<LogRequest*> _log_head;
    butil::Mutex _mutex;
    butil::ConditionVariable _cond;
    LogRequest* _current_log_request;
    butil::atomic<int32_t> _log_request_count;
    butil::atomic<bool> _stop;
};

AsyncLogger* AsyncLogger::GetInstance() { __builtin_trap() /* STUB: not implemented */; }

AsyncLogger::AsyncLogger()
    : butil::SimpleThread("async_log_thread")
    , _log_head(NULL)
    , _cond(&_mutex)
    , _current_log_request(NULL)
    , _stop(false) { __builtin_trap() /* STUB: not implemented */; }

AsyncLogger::~AsyncLogger() { __builtin_trap() /* STUB: not implemented */; }

std::string LogInfoToLogStr(int severity, butil::StringPiece file,
                            int line, butil::StringPiece func,
                            butil::StringPiece content) { __builtin_trap() /* STUB: not implemented */; }

std::string LogInfo2LogStr(const LogInfo& log_info) { __builtin_trap() /* STUB: not implemented */; }

void AsyncLogger::Log(const LogInfo& log_info) { __builtin_trap() /* STUB: not implemented */; }

void AsyncLogger::Log(LogInfo&& log_info) { __builtin_trap() /* STUB: not implemented */; }

void AsyncLogger::LogImpl(LogRequest* log_req) { __builtin_trap() /* STUB: not implemented */; }

void AsyncLogger::StopAndJoin() { __builtin_trap() /* STUB: not implemented */; }

void AsyncLogger::Run() { __builtin_trap() /* STUB: not implemented */; }

void AsyncLogger::LogTask(LogRequest* req) { __builtin_trap() /* STUB: not implemented */; }

bool AsyncLogger::IsLogComplete(LogRequest* old_head) { __builtin_trap() /* STUB: not implemented */; }

void AsyncLogger::DoLog(LogRequest* req) { __builtin_trap() /* STUB: not implemented */; }

void AsyncLogger::DoLog(const LogInfo& log_info) { __builtin_trap() /* STUB: not implemented */; }

LoggingSettings::LoggingSettings()
    : logging_dest(LOG_DEFAULT),
      log_file(NULL),
      lock_log(LOCK_LOG_FILE),
      delete_old(APPEND_TO_OLD_LOG_FILE) { __builtin_trap() /* STUB: not implemented */; }

bool BaseInitLoggingImpl(const LoggingSettings& settings) { __builtin_trap() /* STUB: not implemented */; }

void SetMinLogLevel(int level) { __builtin_trap() /* STUB: not implemented */; }

int GetMinLogLevel() { __builtin_trap() /* STUB: not implemented */; }

void SetShowErrorDialogs(bool enable_dialogs) { __builtin_trap() /* STUB: not implemented */; }

void SetLogAssertHandler(LogAssertHandler handler) { __builtin_trap() /* STUB: not implemented */; }

const char* const log_severity_names[LOG_NUM_SEVERITIES] = {
    "INFO", "NOTICE", "WARNING", "ERROR", "FATAL" };

static void PrintLogSeverity(std::ostream& os, int severity) { __builtin_trap() /* STUB: not implemented */; }

void PrintLogPrefix(std::ostream& os, int severity,
                    butil::StringPiece file, int line,
                    butil::StringPiece func, TimeVal tv) { __builtin_trap() /* STUB: not implemented */; }

void PrintLogPrefix(std::ostream& os, int severity,
                    const char* file, int line) { __builtin_trap() /* STUB: not implemented */; }

static void PrintLogPrefixAsJSON(std::ostream& os, int severity,
                                 butil::StringPiece file,
                                 butil::StringPiece func,
                                 int line, TimeVal tv) { __builtin_trap() /* STUB: not implemented */; }

void EscapeJson(std::ostream& os, const butil::StringPiece& s) { __builtin_trap() /* STUB: not implemented */; }

inline void OutputLog(std::ostream& os, const butil::StringPiece& s) { __builtin_trap() /* STUB: not implemented */; }

void PrintLog(std::ostream& os, int severity, const char* file, int line,
              const char* func, const butil::StringPiece& content) { __builtin_trap() /* STUB: not implemented */; }

void PrintLog(std::ostream& os,
              int severity, const char* file, int line,
              const butil::StringPiece& content) { __builtin_trap() /* STUB: not implemented */; }

// A log message handler that gets notified of every log message we process.
class DoublyBufferedLogSink : public butil::DoublyBufferedData<LogSink*> {
public:
    DoublyBufferedLogSink() { __builtin_trap() /* STUB: not implemented */; }
    static DoublyBufferedLogSink* GetInstance();
private:
friend struct DefaultSingletonTraits<DoublyBufferedLogSink>;
    DISALLOW_COPY_AND_ASSIGN(DoublyBufferedLogSink);
};

DoublyBufferedLogSink* DoublyBufferedLogSink::GetInstance() { __builtin_trap() /* STUB: not implemented */; }

struct SetLogSinkFn {
    LogSink* new_sink;
    LogSink* old_sink;

    bool operator()(LogSink*& ptr) { __builtin_trap() /* STUB: not implemented */; }
};

LogSink* SetLogSink(LogSink* sink) { __builtin_trap() /* STUB: not implemented */; }

// MSVC doesn't like complex extern templates and DLLs.
#if !defined(COMPILER_MSVC)
// Explicit instantiations for commonly used comparisons.
template std::string* MakeCheckOpString<int, int>(
    const int&, const int&, const char* names);
template std::string* MakeCheckOpString<unsigned long, unsigned long>(
    const unsigned long&, const unsigned long&, const char* names);
template std::string* MakeCheckOpString<unsigned long, unsigned int>(
    const unsigned long&, const unsigned int&, const char* names);
template std::string* MakeCheckOpString<unsigned int, unsigned long>(
    const unsigned int&, const unsigned long&, const char* names);
template std::string* MakeCheckOpString<std::string, std::string>(
    const std::string&, const std::string&, const char* name);
#endif

#if !defined(NDEBUG)
// Displays a message box to the user with the error message in it.
// Used for fatal messages, where we close the app simultaneously.
// This is for developers only; we don't use this in circumstances
// (like release builds) where users could see it, since users don't
// understand these messages anyway.
void DisplayDebugMessageInDialog(const std::string& str) { __builtin_trap() /* STUB: not implemented */; }
#endif  // !defined(NDEBUG)


bool StringSink::OnLogMessage(int severity, const char* file, int line,
                              const butil::StringPiece& content) { __builtin_trap() /* STUB: not implemented */; }

bool StringSink::OnLogMessage(int severity, const char* file,
                              int line, const char* func,
                              const butil::StringPiece& content) { __builtin_trap() /* STUB: not implemented */; }

CharArrayStreamBuf::~CharArrayStreamBuf() { __builtin_trap() /* STUB: not implemented */; }

int CharArrayStreamBuf::overflow(int ch) { __builtin_trap() /* STUB: not implemented */; }

int CharArrayStreamBuf::sync() { __builtin_trap() /* STUB: not implemented */; }

void CharArrayStreamBuf::reset() { __builtin_trap() /* STUB: not implemented */; }

LogStream& LogStream::SetPosition(const LogChar* file, int line,
                                  LogSeverity severity) { __builtin_trap() /* STUB: not implemented */; }

LogStream& LogStream::SetPosition(const LogChar* file, int line,
                                  const LogChar* func,
                                  LogSeverity severity) { __builtin_trap() /* STUB: not implemented */; }

#if defined(__GNUC__)
static bthread_key_t stream_bkey;
static pthread_key_t stream_pkey;
static pthread_once_t create_stream_key_once = PTHREAD_ONCE_INIT;
inline bool is_bthread_linked() { __builtin_trap() /* STUB: not implemented */; }
static void destroy_tls_streams(void* data) { __builtin_trap() /* STUB: not implemented */; }
static void create_stream_key_or_die() { __builtin_trap() /* STUB: not implemented */; }
static LogStream** get_tls_stream_array() { __builtin_trap() /* STUB: not implemented */; }

static LogStream** get_or_new_tls_stream_array() { __builtin_trap() /* STUB: not implemented */; }

inline LogStream* CreateLogStream(const LogChar* file,
                                  int line,
                                  const LogChar* func,
                                  LogSeverity severity) { __builtin_trap() /* STUB: not implemented */; }

inline LogStream* CreateLogStream(const LogChar* file,
                                  int line,
                                  LogSeverity severity) { __builtin_trap() /* STUB: not implemented */; }

inline void DestroyLogStream(LogStream* stream) { __builtin_trap() /* STUB: not implemented */; }

#else

inline LogStream* CreateLogStream(const LogChar* file, int line,
                                  LogSeverity severity) { __builtin_trap() /* STUB: not implemented */; }


inline LogStream* CreateLogStream(const LogChar* file, int line,
                                  const LogChar* func,
                                  LogSeverity severity) { __builtin_trap() /* STUB: not implemented */; }

inline void DestroyLogStream(LogStream* stream) { __builtin_trap() /* STUB: not implemented */; }

#endif  // __GNUC__

class DefaultLogSink : public LogSink {
public:
    static DefaultLogSink* GetInstance() { __builtin_trap() /* STUB: not implemented */; }

    bool OnLogMessage(int severity, const char* file, int line,
                      const butil::StringPiece& content) override { __builtin_trap() /* STUB: not implemented */; }

    bool OnLogMessage(int severity, const char* file,
                      int line, const char* func,
                      const butil::StringPiece& content) override { __builtin_trap() /* STUB: not implemented */; }
private:
    DefaultLogSink() = default;
    ~DefaultLogSink() override = default;
friend struct DefaultSingletonTraits<DefaultLogSink>;
};

void LogStream::FlushWithoutReset() { __builtin_trap() /* STUB: not implemented */; }

LogMessage::LogMessage(const char* file, int line, LogSeverity severity)
    : LogMessage(file, line, "", severity) { __builtin_trap() /* STUB: not implemented */; }

LogMessage::LogMessage(const char* file, int line,
                       const char* func, LogSeverity severity) { __builtin_trap() /* STUB: not implemented */; }

LogMessage::LogMessage(const char* file, int line, std::string* result)
    : LogMessage(file, line, "", result) { __builtin_trap() /* STUB: not implemented */; }

LogMessage::LogMessage(const char* file, int line,
                       const char* func, std::string* result) { __builtin_trap() /* STUB: not implemented */; }

LogMessage::LogMessage(const char* file, int line, LogSeverity severity,
                       std::string* result)
   : LogMessage(file, line, "", severity, result) { __builtin_trap() /* STUB: not implemented */; }

LogMessage::LogMessage(const char* file, int line, const char* func,
                       LogSeverity severity, std::string* result) { __builtin_trap() /* STUB: not implemented */; }

LogMessage::~LogMessage() { __builtin_trap() /* STUB: not implemented */; }

#if defined(OS_WIN)
// This has already been defined in the header, but defining it again as DWORD
// ensures that the type used in the header is equivalent to DWORD. If not,
// the redefinition is a compile error.
typedef DWORD SystemErrorCode;
#endif

SystemErrorCode GetLastSystemErrorCode() { __builtin_trap() /* STUB: not implemented */; }

void SetLastSystemErrorCode(SystemErrorCode err) { __builtin_trap() /* STUB: not implemented */; }

#if defined(OS_WIN)
BUTIL_EXPORT std::string SystemErrorCodeToString(SystemErrorCode error_code) { __builtin_trap() /* STUB: not implemented */; }
#elif defined(OS_POSIX)
BUTIL_EXPORT std::string SystemErrorCodeToString(SystemErrorCode error_code) { __builtin_trap() /* STUB: not implemented */; }
#else
#error Not implemented
#endif


#if defined(OS_WIN)
Win32ErrorLogMessage::Win32ErrorLogMessage(const char* file,
                                           int line,
                                           LogSeverity severity,
                                           SystemErrorCode err)
   : Win32ErrorLogMessage(file, line, "", severity, err) { __builtin_trap() /* STUB: not implemented */; }

Win32ErrorLogMessage::Win32ErrorLogMessage(const char* file,
                                           int line,
                                           const char* func,
                                           LogSeverity severity,
                                           SystemErrorCode err)
    : err_(err)
    , log_message_(file, line, func, severity) { __builtin_trap() /* STUB: not implemented */; }

Win32ErrorLogMessage::~Win32ErrorLogMessage() { __builtin_trap() /* STUB: not implemented */; }
#elif defined(OS_POSIX)
ErrnoLogMessage::ErrnoLogMessage(const char* file,
                                 int line,
                                 LogSeverity severity,
                                 SystemErrorCode err)
    : ErrnoLogMessage(file, line, "", severity, err) { __builtin_trap() /* STUB: not implemented */; }

ErrnoLogMessage::ErrnoLogMessage(const char* file,
                                 int line,
                                 const char* func,
                                 LogSeverity severity,
                                 SystemErrorCode err)
    : err_(err)
    , log_message_(file, line, func, severity) { __builtin_trap() /* STUB: not implemented */; }

ErrnoLogMessage::~ErrnoLogMessage() { __builtin_trap() /* STUB: not implemented */; }
#endif  // OS_WIN

void CloseLogFile() { __builtin_trap() /* STUB: not implemented */; }

void RawLog(int level, const char* message) { __builtin_trap() /* STUB: not implemented */; }

// This was defined at the beginning of this file.
#undef write

#if defined(OS_WIN)
std::wstring GetLogFileFullPath() { __builtin_trap() /* STUB: not implemented */; }
#endif


// ----------- VLOG stuff -----------------
struct VLogSite;
struct VModuleList;

extern const int VLOG_UNINITIALIZED = std::numeric_limits<int>::max();

static pthread_mutex_t vlog_site_list_mutex = PTHREAD_MUTEX_INITIALIZER;
static VLogSite* vlog_site_list = NULL;
static VModuleList* vmodule_list = NULL;

static pthread_mutex_t reset_vmodule_and_v_mutex = PTHREAD_MUTEX_INITIALIZER;

static const int64_t DELAY_DELETION_SEC = 10;
static std::deque<std::pair<VModuleList*, int64_t> >*
deleting_vmodule_list = NULL;

struct VLogSite {
    VLogSite(const char* filename, int required_v, int line_no)
        : _next(0), _v(0), _required_v(required_v), _line_no(line_no) { __builtin_trap() /* STUB: not implemented */; }

    // The consume/release fence makes the iteration outside lock see
    // newly added VLogSite correctly.
    VLogSite* next() { __builtin_trap() /* STUB: not implemented */; }
    const VLogSite* next() const
    { __builtin_trap() /* STUB: not implemented */; }
    void set_next(VLogSite* next)
    { __builtin_trap() /* STUB: not implemented */; }

    int v() const { __builtin_trap() /* STUB: not implemented */; }
    int& v() { __builtin_trap() /* STUB: not implemented */; }

    int required_v() const { __builtin_trap() /* STUB: not implemented */; }
    int line_no() const { __builtin_trap() /* STUB: not implemented */; }

    const std::string& module() const { __builtin_trap() /* STUB: not implemented */; }
    const std::string& full_module() const { __builtin_trap() /* STUB: not implemented */; }
    
private:
    // Next site in the list. NULL means no next.
    butil::subtle::AtomicWord _next;

    // --vmodule > --v
    int _v;
    
    // vlog is on iff _v >= _required_v
    int _required_v;

    // line nubmer of the vlog.
    int _line_no;
    
    // Lowered, dirname & extname removed.
    std::string _module;
    // Lowered, extname removed. Empty when it equals to _module.
    std::string _full_module;
};

// Written by Jack Handy
// <A href="mailto:jakkhandy@hotmail.com">jakkhandy@hotmail.com</A>
bool wildcmp(const char* wild, const char* str) { __builtin_trap() /* STUB: not implemented */; }

struct VModuleList {
    VModuleList() { __builtin_trap() /* STUB: not implemented */; }

    int init(const char* vmodules) { __builtin_trap() /* STUB: not implemented */; }

    bool find_verbose_level(const std::string& module,
                            const std::string& full_module, int* v) const { __builtin_trap() /* STUB: not implemented */; }

    void print(std::ostream& os) const { __builtin_trap() /* STUB: not implemented */; }

private:
    std::map<std::string, int> _exact_names;
    std::vector<std::pair<std::string, int> > _wild_names;
};

// [ The idea ] 
// Each callsite creates a VLogSite and inserts the site into singly-linked
// vlog_site_list. To keep the critical area small, we use optimistic
// locking : Assign local site w/o locking, then insert the site into
// global list w/ locking, if local_module_list != global_vmodule_list or
// local_default_v != FLAGS_v, repeat the assigment.
// An important property of vlog_site_list is that: It does not remove sites.
// When we need to iterate the list, we don't have to hold the lock. What we
// do is to get the head of the list inside lock and iterate the list w/o
// lock. If new sites is inserted during the iteration, it should see and
// use the updated vmodule_list and FLAGS_v, nothing will be missed.

static int vlog_site_list_add(VLogSite* site,
                              VModuleList** expected_module_list,
                              int* expected_default_v) { __builtin_trap() /* STUB: not implemented */; }

bool add_vlog_site(const int** v, const char* filename, int line_no,
                   int required_v) { __builtin_trap() /* STUB: not implemented */; }

void print_vlog_sites(VLogSitePrinter* printer) { __builtin_trap() /* STUB: not implemented */; }

// [Thread-safe] Reset FLAGS_vmodule.
static int on_reset_vmodule(const char* vmodule) { __builtin_trap() /* STUB: not implemented */; }

static bool validate_vmodule(const char*, const std::string& vmodule) { __builtin_trap() /* STUB: not implemented */; }

const bool ALLOW_UNUSED validate_vmodule_dummy = GFLAGS_NAMESPACE::RegisterFlagValidator(
    &FLAGS_vmodule, &validate_vmodule);

// [Thread-safe] Reset FLAGS_v.
static void on_reset_verbose(int default_v) { __builtin_trap() /* STUB: not implemented */; }

static bool validate_v(const char*, int32_t v) { __builtin_trap() /* STUB: not implemented */; }
BUTIL_VALIDATE_GFLAG(v, validate_v);

}  // namespace logging

std::ostream& operator<<(std::ostream& out, const wchar_t* wstr) { __builtin_trap() /* STUB: not implemented */; }

#endif  // BRPC_WITH_GLOG
