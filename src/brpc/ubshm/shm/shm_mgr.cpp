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
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include "brpc/ubshm/common/common.h"
#include "brpc/ubshm/shm/shm_ipc.h"
#include "brpc/ubshm/shm/shm_ubs.h"
#include "brpc/ubshm/shm/shm_mgr.h"

namespace brpc {
namespace ubring {
DEFINE_int32(ub_shm_type, 1, "shm type: 1-ipc; 2-ub_ring");
static SHM_TYPE g_shm_type;

static bool CheckInputShmParam(SHM *shm) { __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE ShmMgrInit(void) { __builtin_trap() /* STUB: not implemented */; }

void ShmMgrFini(void) { __builtin_trap() /* STUB: not implemented */; }

void SetShmType(SHM_TYPE type) { __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE ShmLocalMalloc(SHM *shm) { __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE ShmLocalCalloc(SHM *shm) { __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE ShmLocalFree(SHM *shm) { __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE ShmRemoteMalloc(SHM *shm) { __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE ShmRemoteFree(SHM *shm) { __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE ShmLocalMmap(SHM *shm, int prot) { __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE ShmMunmap(SHM *shm) { __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE ShmFree(SHM *shm) { __builtin_trap() /* STUB: not implemented */; }
}
}
