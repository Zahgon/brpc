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

// Date: 2010/05/29

#include <sys/stat.h>
#include "butil/build_config.h"              // OS_MACOSX
#include "butil/files/file_watcher.h"

namespace butil {

static const FileWatcher::Timestamp NON_EXIST_TS =
    static_cast<FileWatcher::Timestamp>(-1);

FileWatcher::FileWatcher() : _last_ts(NON_EXIST_TS) { __builtin_trap() /* STUB: not implemented */; }

int FileWatcher::init(const char* file_path) { __builtin_trap() /* STUB: not implemented */; }

int FileWatcher::init_from_not_exist(const char* file_path) { __builtin_trap() /* STUB: not implemented */; }

FileWatcher::Change FileWatcher::check(Timestamp* new_timestamp) const { __builtin_trap() /* STUB: not implemented */; }

FileWatcher::Change FileWatcher::check_and_consume(Timestamp* last_timestamp) { __builtin_trap() /* STUB: not implemented */; }

void FileWatcher::restore(Timestamp timestamp) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
