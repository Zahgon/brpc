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

#define _GNU_SOURCE
#include <stdlib.h>
#include <assert.h>
#include <errno.h>
#include <dlfcn.h>
#include <time.h>
#include <gflags/gflags.h>
#include "brpc/ubshm/timer/timer_mgr.h"
#include "brpc/ubshm/common/thread_lock.h"
#include "brpc/ubshm/common/common.h"
#include "brpc/ubshm/shm/shm_def.h"
#include "brpc/ubshm/ub_ring_manager.h"
#include "brpc/ubshm/ubs_mem/ubs_mem.h"
#include "brpc/ubshm/ubs_mem/ubs_mem_def.h"
#ifdef UT
#include "ubs_mem.h"
#endif
#include "shm_ubs.h"

namespace brpc {
namespace ubring {
#define UBRING_MK_UBSM(ret, fn, args) ret (*fn) args = NULL
#include "brpc/ubshm/ubs_mem/declare_shm_ubs.h"
#define SHM_RIGHT_MODE 0666
#define UBRING_REGION_NAME_PREFIX "UbrONE2ALLRegion"
DEFINE_uint32(node_location, 1, "Location of the ub machine.");
DEFINE_bool(shm_wr_delay_comp, true, "Indicates whether to enable the write relay."
            "0: relay; 1: non-relay.");
DEFINE_int32(ub_flying_io_timeout, 5, "Waiting time for stopping data"
            "sending and receiving when the link is disconnected.");
char g_region_name[MAX_REGION_NAME_DESC_LENGTH] = {0};
int g_shm_timer_fd = 0;
ShmList *g_shm_list = NULL;
static RETURN_CODE UbsShmInterfacesLoad(void);
char hostname[MAX_HOST_NAME_DESC_LENGTH];

RETURN_CODE UbsShmInterfacesLoad(void)
{ __builtin_trap() /* STUB: not implemented */; }

static RETURN_CODE CreateUbsShmRegion(const char *region_name)
{ __builtin_trap() /* STUB: not implemented */; }

static uint64_t AquireFlagIfWrDelayComp(const uint64_t flag)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UbsShmLocalMalloc(SHM *shm)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UbsShmMunmap(SHM *shm)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UbsShmFree(SHM *shm)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UbsShmLocalFree(SHM *shm)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UbsShmRemoteMalloc(SHM *shm)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UbsShmLocalMmap(SHM *shm, int prot)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UbsShmRemoteFree(SHM *shm)
{ __builtin_trap() /* STUB: not implemented */; }

void UbsMemLoggerPrint(int level, const char *msg)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UbsShmInit(void)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UbsShmFini(void)
{ __builtin_trap() /* STUB: not implemented */; }

static void DeleteShmToList(ShmList* shm_list)
{ __builtin_trap() /* STUB: not implemented */; }

void *UbsShmCallback(void* args)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UbsShmAddTimer(ShmList *shm_list)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE InitShmTimer(ShmList **shm_list)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE DestroyShmTimer(ShmList *shm_list)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE IsExistInShmList(ShmList *shm_list, const SHM *shm)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE AddShmToList(ShmList *shm_list, SHM *shm)
{ __builtin_trap() /* STUB: not implemented */; }
}
}