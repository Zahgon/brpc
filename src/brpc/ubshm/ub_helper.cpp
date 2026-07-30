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

#if BRPC_WITH_UBRING

#include <dlfcn.h>                                // dlopen
#include <pthread.h>
#include <cstdlib>
#include <vector>
#include <gflags/gflags.h>
#include "butil/logging.h"
#include "brpc/socket.h"
#include "brpc/ubshm/ub_endpoint.h"
#include "brpc/ubshm/ub_helper.h"
#include "brpc/ubshm/ub_ring_manager.h"

namespace brpc {
namespace ubring {

void* g_handle_ub = NULL;
bool g_skip_ub_init = false;

butil::atomic<bool> g_ub_available(false);

void GlobalRelease() { __builtin_trap() /* STUB: not implemented */; }

static inline void ExitWithError() { __builtin_trap() /* STUB: not implemented */; }

static void GlobalUBInitializeOrDieImpl() { __builtin_trap() /* STUB: not implemented */; }

static pthread_once_t initialize_ub_once = PTHREAD_ONCE_INIT;

void GlobalUBInitializeOrDie() { __builtin_trap() /* STUB: not implemented */; }

bool IsUBAvailable() { __builtin_trap() /* STUB: not implemented */; }

void GlobalDisableUb() { __builtin_trap() /* STUB: not implemented */; }

bool SupportedByUB(std::string protocol) { __builtin_trap() /* STUB: not implemented */; }

bool InitPollingModeWithTag(bthread_tag_t tag,
                            std::function<void(void)> callback,
                            std::function<void(void)> init_fn,
                            std::function<void(void)> release_fn) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace ubring
}  // namespace brpc

#else

#include <stdlib.h>
#include "butil/logging.h"

namespace brpc {
namespace ubring {
void GlobalUBInitializeOrDie() { __builtin_trap() /* STUB: not implemented */; }
}
}

#endif  // if BRPC_WITH_UBRING