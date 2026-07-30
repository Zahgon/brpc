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

// Date: Mon Jul 20 12:39:39 CST 2015

#include <com_log.h>
#include "butil/memory/singleton.h"
#include "butil/comlog_sink.h"
#include "butil/files/file_path.h"
#include "butil/fd_guard.h"
#include "butil/file_util.h"
#include "butil/endpoint.h"

namespace logging {
DECLARE_bool(log_year);
DECLARE_bool(log_hostname);

struct ComlogLayoutOptions {
    ComlogLayoutOptions() : shorter_log_level(true) { __builtin_trap() /* STUB: not implemented */; }
    
    bool shorter_log_level;
};

class ComlogLayout : public comspace::Layout {
public:
    explicit ComlogLayout(const ComlogLayoutOptions* options);
    ~ComlogLayout();
    int format(comspace::Event *evt);
private:
    ComlogLayoutOptions _options;
};

ComlogLayout::ComlogLayout(const ComlogLayoutOptions* options) { __builtin_trap() /* STUB: not implemented */; }

ComlogLayout::~ComlogLayout() { __builtin_trap() /* STUB: not implemented */; }

// Override Layout::format to have shorter prefixes. Patterns are just ignored.
int ComlogLayout::format(comspace::Event *evt) { __builtin_trap() /* STUB: not implemented */; }

ComlogSink* ComlogSink::GetInstance() { __builtin_trap() /* STUB: not implemented */; }

ComlogSinkOptions::ComlogSinkOptions()
    : async(false)
    , shorter_log_level(true)
    , log_dir("log")
    , max_log_length(2048)
    , print_vlog_as_warning(true)
    , split_type(COMLOG_SPLIT_TRUNCT)
    , cut_size_megabytes(2048)
    , quota_size(0)
    , cut_interval_minutes(60)
    , quota_day(0)
    , quota_hour(0)
    , quota_min(0)
    , enable_wf_device(false) { __builtin_trap() /* STUB: not implemented */; }

ComlogSink::ComlogSink() 
    : _init(false), _dev(NULL) { __builtin_trap() /* STUB: not implemented */; }

int ComlogSink::SetupFromConfig(const std::string& conf_path_str) { __builtin_trap() /* STUB: not implemented */; }

// This is definitely linux specific.
static std::string GetProcessName() { __builtin_trap() /* STUB: not implemented */; }

int ComlogSink::SetupDevice(com_device_t* dev, const char* type, const char* file, bool is_wf) { __builtin_trap() /* STUB: not implemented */; }

int ComlogSink::Setup(const ComlogSinkOptions* options) { __builtin_trap() /* STUB: not implemented */; }
        
void ComlogSink::Unload() { __builtin_trap() /* STUB: not implemented */; }

ComlogSink::~ComlogSink() { __builtin_trap() /* STUB: not implemented */; }

int const comlog_levels[LOG_NUM_SEVERITIES] = {
    COMLOG_TRACE, COMLOG_NOTICE, COMLOG_WARNING, COMLOG_FATAL, COMLOG_FATAL };

bool ComlogSink::OnLogMessage(int severity, const char* file, int line,
                              const butil::StringPiece& content) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace logging
