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

#include <errno.h>
#include <iostream>
#include <gflags/gflags.h>
#include <unistd.h>
#include <ctime>
#include "bthread/bthread.h"
#include "butil/logging.h"
#include "brpc/ubshm/ub_ring.h"
#include "brpc/ubshm/ub_ring_manager.h"
#include "brpc/ubshm/shm/shm_ipc.h"

namespace brpc {
namespace ubring {
uint32_t g_sleep_time[UBR_TASK_STEP_NUM] = {0};
#define TIME_COVERSION 1000
DEFINE_int32(ub_disconnect_timeout, 5, "Ubshm disconnection timeout.");
DEFINE_int32(ub_connect_timeout, 1, "Ubshm connection timeout.");
DEFINE_int32(ub_hb_timer_interval, 5, "Heartbeat timer interval.");
DEFINE_int32(ub_hb_retry_cnt, 10, "Heartbeat retry times.");
DEFINE_int32(ub_event_queue_timer_interval, 100, "Interval of the disconnection timer.");

UBRing::UBRing()
{ __builtin_trap() /* STUB: not implemented */; }
UBRing::~UBRing()
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRing::UbrTrxMapShm(SHM *local_shm, SHM *remote_shm)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRing::UbrTrxClose() { __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRing::UbrAddCloseTimer() { __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRing::UbrAddTimer() { __builtin_trap() /* STUB: not implemented */; }

void* UBRing::UbrTrxCloseCallback(void* args) { __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRing::UbrAddHBTimer() { __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRing::UbrPassiveClearTrx(UbrTrx *trx, int fd, PASSIVE_DISC_TYPE type) { __builtin_trap() /* STUB: not implemented */; }

void* UBRing::UbrTrxHBCallback(void* args) { __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRing::UbrAddAsynClearTimer(UbrTrx *trx) { __builtin_trap() /* STUB: not implemented */; }

void *UBRing::UbrAsynClearCallback(void *args)
{ __builtin_trap() /* STUB: not implemented */; }

int UBRing::UbrTrxSend(const void *buf, uint32_t buf_len)
{ __builtin_trap() /* STUB: not implemented */; }

int UBRing::UbrTrxRecv(void *buf, uint32_t buf_len)
{ __builtin_trap() /* STUB: not implemented */; }

int UBRing::UbrTrxRecvBlockMode(uint8_t *dest, uint32_t buf_len)
{ __builtin_trap() /* STUB: not implemented */; }

ssize_t UBRing::UbrTrxWritev(const struct iovec *iov, int iovcnt)
{ __builtin_trap() /* STUB: not implemented */; }

ssize_t UBRing::UbrTrxReadv(const struct iovec *iov, int iovcnt)
{ __builtin_trap() /* STUB: not implemented */; }

ssize_t UBRing::UbrTrxReadvBlockMode(const struct iovec *iov, int iovcnt)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRing::IsUbrTrxReadable(uint32_t ep_event)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRing::IsUbrTrxWriteable(uint32_t ep_event)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRing::UbrSetTimeout(UbrTaskStep task_type, int timeout)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRing::UbrTrxFreeShm(UbrTrx *trx)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRing::UbrUnlinkLocalShm()
{ __builtin_trap() /* STUB: not implemented */; }

void UBRing::PreWriteAddr(uint8_t *addr, size_t len)
{ __builtin_trap() /* STUB: not implemented */; }

void UBRing::PrewriteUbrTx(UbrTx *tx)
{ __builtin_trap() /* STUB: not implemented */; }

void UBRing::PrewriteUbrRx(UbrRx *rx)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRing::UbrTrxMapLocalShm(SHM *local_shm)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRing::UbrTrxMapRemoteShm(SHM *remote_shm)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRing::UbrServerTrxInit(SHM *local_shm, SHM *remote_shm)
{ __builtin_trap() /* STUB: not implemented */; }

int UBRing::UbrAllocateServerShm(SHM* remote_trx_shm, SHM* local_trx_shm) { __builtin_trap() /* STUB: not implemented */; }

int UBRing::UbrAllocateLocalShm(SHM *local_trx_shm, const char *shm_name)
{ __builtin_trap() /* STUB: not implemented */; }

int UBRing::UbrMapRemoteShm(SHM *local_trx_shm, const char *local_name)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRing::UbrMapRemoteShmAddTimer(SHM *local_trx_shm, const char *local_name)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRing::ApplyAndMapLocalShm(SHM *local_trx_shm, const char *local_name)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRing::ApplyAndMapRemoteShm(SHM *remote_trx_shm)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRing::WritevHasEnoughSpace(size_t buf_len)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRing::UbrClearResourceCheck(UbrTrx *trx, uint64_t start_time, UbrCloseType close_type)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRing::ClearTrxResource(UbrTrx *trx, uint64_t start_time, UbrCloseType close_type, int op)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE UBRing::UbrTrxCloseCheck(UbrTrx *trx)
{ __builtin_trap() /* STUB: not implemented */; }

ssize_t UBRing::StartReadv(UbrTrx *trx, const struct iovec *iov, int iovcnt, size_t remain_buf_len)
{ __builtin_trap() /* STUB: not implemented */; }
}  // namespace ubring
}  // namespace brpc
