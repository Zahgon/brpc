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

#ifndef BRPC_UB_RING_H
#define BRPC_UB_RING_H

#include <sys/stat.h>
#include <sys/file.h>
#include "butil/macros.h"
#include "butil/reader_writer.h"
#include "brpc/ubshm/ubr_trx.h"
#include "brpc/ubshm/shm/shm_mgr.h"
#include "brpc/ubshm/timer/timer_mgr.h"

namespace brpc {
namespace ubring {
DECLARE_int32(ub_flying_io_timeout);
extern uint32_t g_sleep_time[UBR_TASK_STEP_NUM];

class UBRing : public butil::IReader {
public:
    UBRing();
    ~UBRing();
    DISALLOW_COPY_AND_ASSIGN(UBRing);
    
    ssize_t ReadV(const iovec* iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }

    RETURN_CODE UbrTrxMapShm(SHM *local_shm, SHM *remote_shm);

    RETURN_CODE UbrTrxClose();

    RETURN_CODE UbrAddCloseTimer();

    RETURN_CODE UbrAddTimer();

    static void *UbrTrxCloseCallback(void *args);

    RETURN_CODE UbrAddHBTimer();

    static void *UbrTrxHBCallback(void *args);

    static RETURN_CODE UbrPassiveClearTrx(UbrTrx *trx, int fd, PASSIVE_DISC_TYPE type);

    static RETURN_CODE UbrAddAsynClearTimer(UbrTrx *trx);

    static void *UbrAsynClearCallback(void *args);

    int UbrTrxSend(const void *buf, uint32_t buf_len);

    int UbrTrxRecv(void *buf, uint32_t buf_len);

    int UbrTrxRecvBlockMode(uint8_t *dest, uint32_t buf_len);

    ssize_t UbrTrxWritev(const struct iovec *iov, int iovcnt);
    ssize_t UbrTrxReadv(const struct iovec *iov, int iovcnt);
    ssize_t UbrTrxReadvBlockMode(const struct iovec *iov, int iovcnt);

    RETURN_CODE IsUbrTrxReadable(uint32_t ep_event);

    RETURN_CODE IsUbrTrxWriteable(uint32_t ep_event);

    RETURN_CODE UbrSetTimeout(UbrTaskStep task_type, int timeout);

    static RETURN_CODE UbrTrxFreeShm(UbrTrx *trx);

    RETURN_CODE UbrUnlinkLocalShm();

    void PrewriteUbrTx(UbrTx *tx);
    void PrewriteUbrRx(UbrRx *rx);

    static inline void UbrSetSleepTask(UbrTaskStep task_type)
    { __builtin_trap() /* STUB: not implemented */; }

    static inline RETURN_CODE CheckTrxConnectParam(const char *listener_name, const char *local_name)
    { __builtin_trap() /* STUB: not implemented */; }

    int UbrAllocateServerShm(SHM* remote_trx_shm, SHM* local_trx_shm);

    int UbrMapRemoteShm(SHM *local_trx_shm, const char *local_name);

    int UbrAllocateLocalShm(SHM *local_trx_shm, const char *shm_name);

    RETURN_CODE UbrMapRemoteShmAddTimer(SHM *local_trx_shm, const char *local_name);

    static inline RETURN_CODE CheckTrxSendPreCheck(UbrTrx *trx)
    { __builtin_trap() /* STUB: not implemented */; }
    static RETURN_CODE CheckTrxRecvParam(UbrTrx *trx, const void *buf, uint32_t buf_len)
    { __builtin_trap() /* STUB: not implemented */; }

    static inline RETURN_CODE CheckTrxRecvPreCheck(UbrTrx *trx)
    { __builtin_trap() /* STUB: not implemented */; }

    static inline void UpdateDataQTail(UbrTrx *trx)
    { __builtin_trap() /* STUB: not implemented */; }

    static RETURN_CODE UbrTrxCallbackCheck(UbrTrx *trx)
    { __builtin_trap() /* STUB: not implemented */; }

private:
    RETURN_CODE UbrTrxMapLocalShm(SHM *local_shm);
    RETURN_CODE UbrTrxMapRemoteShm(SHM *remote_shm);
    RETURN_CODE ApplyAndMapLocalShm(SHM *local_trx_shm, const char *local_name);
    RETURN_CODE ApplyAndMapRemoteShm(SHM *remote_trx_shm);
    static RETURN_CODE UbrTrxCloseCheck(UbrTrx *trx);
    void ReleaseFileLock(int lock_fd);
    ssize_t StartReadv(UbrTrx *trx, const struct iovec *iov, int iovcnt, size_t remain_buf_len);
    void PreWriteAddr(uint8_t *addr, size_t len);
    RETURN_CODE WritevHasEnoughSpace(size_t buf_len);
    RETURN_CODE UbrServerTrxInit(SHM *local_shm, SHM *remote_shm);
    static RETURN_CODE UbrClearResourceCheck(UbrTrx *trx, uint64_t start_time, UbrCloseType close_type);
    static RETURN_CODE ClearTrxResource(UbrTrx *trx, uint64_t start_time, UbrCloseType close_type, int op=0);

    UbrTrx* _trx{nullptr};
};
}
}

#endif //BRPC_UB_RING_H