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

// Date: 2021/11/17 14:37:53

#include <gflags/gflags.h>
#include <gflags/gflags_declare.h>
#include "butil/logging.h"                       // LOG
#include "butil/errno.h"                         // berror
#include "butil/containers/flat_map.h"           // butil::FlatMap
#include "butil/scoped_lock.h"                   // BAIDU_SCOPE_LOCK
#include "butil/file_util.h"                     // butil::FilePath
#include "butil/reloadable_flags.h"
#include "bvar/variable.h"
#include "bvar/mvariable.h"

namespace bvar {

DECLARE_bool(bvar_abort_on_same_name);

extern bool s_bvar_may_abort;

static bool validator_bvar_max_multi_dimension_metric_number(const char*, int32_t v) { __builtin_trap() /* STUB: not implemented */; }

DEFINE_int32(bvar_max_multi_dimension_metric_number, 1024, "Max number of multi dimension");
BUTIL_VALIDATE_GFLAG(bvar_max_multi_dimension_metric_number,
                     validator_bvar_max_multi_dimension_metric_number);

static bool validator_bvar_max_dump_multi_dimension_metric_number(const char*, int32_t v) { __builtin_trap() /* STUB: not implemented */; }
DEFINE_int32(bvar_max_dump_multi_dimension_metric_number, 1024,
             "Max number of multi dimension metric number to dump by prometheus rpc service");
BUTIL_VALIDATE_GFLAG(bvar_max_dump_multi_dimension_metric_number,
                     validator_bvar_max_dump_multi_dimension_metric_number);

static bool validator_max_multi_dimension_stats_count(const char*, uint32_t v) { __builtin_trap() /* STUB: not implemented */; }
DEFINE_uint32(max_multi_dimension_stats_count, 20000, "Max stats count of a multi dimension metric.");
BUTIL_VALIDATE_GFLAG(max_multi_dimension_stats_count,
                     validator_max_multi_dimension_stats_count);

class MVarEntry {
public:
    MVarEntry() : var(nullptr) { __builtin_trap() /* STUB: not implemented */; }

    MVariableBase* var;
};

typedef butil::FlatMap<std::string, MVarEntry> MVarMap;

struct MVarMapWithLock : public MVarMap {
    pthread_mutex_t mutex;

    MVarMapWithLock() { __builtin_trap() /* STUB: not implemented */; }
};

// We have to initialize global map on need because bvar is possibly used
// before main().
static pthread_once_t s_mvar_map_once = PTHREAD_ONCE_INIT;
static MVarMapWithLock* s_mvar_map = nullptr;

static void init_mvar_map() { __builtin_trap() /* STUB: not implemented */; }

inline MVarMapWithLock& get_mvar_map() { __builtin_trap() /* STUB: not implemented */; }

MVariableBase::~MVariableBase() { __builtin_trap() /* STUB: not implemented */; }

std::string MVariableBase::get_description() { __builtin_trap() /* STUB: not implemented */; }

int MVariableBase::describe_exposed(const std::string& name,
                                std::ostream& os) { __builtin_trap() /* STUB: not implemented */; }

std::string MVariableBase::describe_exposed(const std::string& name) { __builtin_trap() /* STUB: not implemented */; }

int MVariableBase::expose_impl(const butil::StringPiece& prefix,
                               const butil::StringPiece& name) { __builtin_trap() /* STUB: not implemented */; }

bool MVariableBase::hide() { __builtin_trap() /* STUB: not implemented */; }

#ifdef UNIT_TEST
void MVariableBase::hide_all() { __builtin_trap() /* STUB: not implemented */; }
#endif // end UNIT_TEST

size_t MVariableBase::count_exposed() { __builtin_trap() /* STUB: not implemented */; }

void MVariableBase::list_exposed(std::vector<std::string>* names) { __builtin_trap() /* STUB: not implemented */; }

size_t MVariableBase::dump_exposed(Dumper* dumper, const DumpOptions* options) { __builtin_trap() /* STUB: not implemented */; }

} // namespace bvar
