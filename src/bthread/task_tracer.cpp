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

#ifdef BRPC_BTHREAD_TRACER

#include <inttypes.h>
#include <signal.h>
#include <unistd.h>
#include <poll.h>
#include <pthread.h>
#include <iomanip>
#include <gflags/gflags.h>
#include "bthread/task_tracer.h"
#include "bthread/processor.h"
#include "bthread/task_group.h"
#include "butil/fd_utility.h"
#include "butil/memory/scope_guard.h"
#include "butil/reloadable_flags.h"
#include "absl/debugging/stacktrace.h"
#include "absl/debugging/symbolize.h"

namespace bthread {

DEFINE_uint32(signal_trace_timeout_ms, 50, "Timeout for signal trace in ms");
BUTIL_VALIDATE_GFLAG(signal_trace_timeout_ms, butil::PositiveInteger<uint32_t>);
// Note that SIGURG handler may be registered by some library such as cgo
// so let the signal number be configurable
DEFINE_int32(signal_number_for_trace, SIGURG,
             "signal number used for stack trace, default to SIGURG");

extern BAIDU_THREAD_LOCAL TaskMeta* pthread_fake_meta;

TaskTracer::SignalSync::~SignalSync() { __builtin_trap() /* STUB: not implemented */; }

bool TaskTracer::SignalSync::Init() { __builtin_trap() /* STUB: not implemented */; }

std::string TaskTracer::Result::OutputToString() const { __builtin_trap() /* STUB: not implemented */; }

void TaskTracer::Result::OutputToStream(std::ostream& os) const { __builtin_trap() /* STUB: not implemented */; }

bool TaskTracer::Init() { __builtin_trap() /* STUB: not implemented */; }

void TaskTracer::set_status(TaskStatus s, TaskMeta* m) { __builtin_trap() /* STUB: not implemented */; }

void TaskTracer::set_running_status(pthread_t worker_tid, TaskMeta* m) { __builtin_trap() /* STUB: not implemented */; }

bool TaskTracer::set_end_status_unsafe(TaskMeta* m) { __builtin_trap() /* STUB: not implemented */; }

std::string TaskTracer::Trace(bthread_t tid) { __builtin_trap() /* STUB: not implemented */; }

void TaskTracer::Trace(std::ostream& os, bthread_t tid) { __builtin_trap() /* STUB: not implemented */; }

void TaskTracer::WaitForTracing(TaskMeta* m) { __builtin_trap() /* STUB: not implemented */; }

TaskTracer::Result TaskTracer::TraceImpl(bthread_t tid) { __builtin_trap() /* STUB: not implemented */; }

// Instruct ASan to ignore this function.
BUTIL_ATTRIBUTE_NO_SANITIZE_ADDRESS
unw_cursor_t TaskTracer::MakeCursor(bthread_fcontext_t fcontext) { __builtin_trap() /* STUB: not implemented */; }

TaskTracer::Result TaskTracer::ContextTrace(bthread_fcontext_t fcontext) { __builtin_trap() /* STUB: not implemented */; }

TaskTracer::Result TaskTracer::TraceByLibunwind(unw_cursor_t& cursor) { __builtin_trap() /* STUB: not implemented */; }

bool TaskTracer::RegisterSignalHandler() { __builtin_trap() /* STUB: not implemented */; }

// Caution: This function should be async-signal-safety.
void TaskTracer::SignalHandler(int, siginfo_t* info, void* context) { __builtin_trap() /* STUB: not implemented */; }

TaskTracer::Result TaskTracer::SignalTrace(pthread_t worker_tid) { __builtin_trap() /* STUB: not implemented */; }

} // namespace bthread

#endif // BRPC_BTHREAD_TRACER
