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
#include "brpc/ubshm/ub_ring.h"
#include "brpc/ubshm/ub_ring_manager.h"
#include "butil/logging.h"

namespace brpc {
namespace ubring {
DEFINE_int32(ubr_max_managed_num, 1024, "maximum number of managed ubring");
DEFINE_int32(tail_update_after_read, 8, "Position of the tail update after the read");

UbrMgr UBRingManager::g_ubr_mgr;
UbrLinkInfoMgr UBRingManager::g_link_info_mgr;
pthread_mutex_t UBRingManager::g_ubr_trx_mgr_mtx = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t UBRingManager::g_ubr_listener_mgr_mtx = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t UBRingManager::g_link_info_mgr_mtx = PTHREAD_MUTEX_INITIALIZER;

uint64_t g_ubr_trx_num = 0;
uint64_t g_ub_event_cnt = 0;
uint64_t g_ubr_listener_num = 0;

RETURN_CODE UBRingManager::GetUbrDealMsgMaxCnt(const uint32_t capacity, uint32_t *deal_msg_max_cnt) { __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRingManager::UbrMgrDefault()
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRingManager::UbrMgrInit() { __builtin_trap() /* STUB: not implemented */; }

void UBRingManager::UbrMgrFini() { __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRingManager::AcquireUbrTrxFromMgr(UbrTrx **trx) { __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRingManager::ReleaseUbrTrxFromMgr(UbrTrx *trx) { __builtin_trap() /* STUB: not implemented */; }

void UBRingManager::LinkInfoInit(void) { __builtin_trap() /* STUB: not implemented */; }

void UBRingManager::LinkInfoFini(void) { __builtin_trap() /* STUB: not implemented */; }

void UBRingManager::AcquireLinkInfoToMgr(const char *listener_name, UbrTrx *trx) { __builtin_trap() /* STUB: not implemented */; }

void UBRingManager::ReleaseLinkInfoFromMgr(UbrTrx *trx) { __builtin_trap() /* STUB: not implemented */; }

int32_t UBRingManager::UbEventCallback(const char *shm_name)
{ __builtin_trap() /* STUB: not implemented */; }
}
}
