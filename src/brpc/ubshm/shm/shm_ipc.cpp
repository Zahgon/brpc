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

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include "brpc/ubshm/common/common.h"
#include "brpc/ubshm/shm/shm_def.h"
#include "brpc/ubshm/shm/shm_ipc.h"

namespace brpc {
namespace ubring {
namespace {

RETURN_CODE ReserveIpcShm(int fd, const SHM *shm)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE CheckIpcShmSize(int fd, const SHM *shm)
{ __builtin_trap() /* STUB: not implemented */; }

}  // namespace

RETURN_CODE IpcShmLocalMalloc(SHM *shm)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE IpcShmMunmap(SHM *shm)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE IpcShmFree(SHM *shm)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE IpcShmLocalFree(SHM *shm)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE IpcShmRemoteMalloc(SHM *shm)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE IpcShmLocalMmap(SHM *shm, int prot)
{ __builtin_trap() /* STUB: not implemented */; }

RETURN_CODE IpcShmRemoteFree(SHM *shm)
{ __builtin_trap() /* STUB: not implemented */; }
}
}
