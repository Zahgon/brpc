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

#if BRPC_WITH_RDMA

#include <dlfcn.h>                                // dlopen
#include <pthread.h>
#include <stdlib.h>
#include <vector>
#include <gflags/gflags.h>
#include "butil/containers/flat_map.h"            // butil::FlatMap
#include "butil/fd_guard.h"
#include "butil/fd_utility.h"                     // butil::make_non_blocking
#include "butil/logging.h"
#include "brpc/socket.h"
#include "brpc/rdma/block_pool.h"
#include "brpc/rdma/rdma_endpoint.h"
#include "brpc/rdma/rdma_helper.h"


namespace butil {
namespace iobuf {
// declared in iobuf.cpp
extern void* (*blockmem_allocate)(size_t);
extern void  (*blockmem_deallocate)(void*);
}
}

namespace brpc {
namespace rdma {

void* g_handle_ibverbs = NULL;
bool g_skip_rdma_init = false;

ibv_device** (*IbvGetDeviceList)(int*) = NULL;
void (*IbvFreeDeviceList)(ibv_device**) = NULL;
ibv_context* (*IbvOpenDevice)(ibv_device*) = NULL;
int (*IbvCloseDevice)(ibv_context*) = NULL;
const char* (*IbvGetDeviceName)(ibv_device*) = NULL;
int (*IbvForkInit)(void) = NULL;
int (*IbvQueryDevice)(ibv_context*, ibv_device_attr*) = NULL;
int (*IbvQueryPort)(ibv_context*, uint8_t, ibv_port_attr*) = NULL;
int (*IbvQueryGid)(ibv_context*, uint8_t, int, ibv_gid*) = NULL;
ibv_pd* (*IbvAllocPd)(ibv_context*) = NULL;
int (*IbvDeallocPd)(ibv_pd*) = NULL;
ibv_cq* (*IbvCreateCq)(ibv_context*, int, void*, ibv_comp_channel*, int) = NULL;
int (*IbvDestroyCq)(ibv_cq*) = NULL;
ibv_qp* (*IbvCreateQp)(ibv_pd*, ibv_qp_init_attr*) = NULL;
int (*IbvModifyQp)(ibv_qp*, ibv_qp_attr*, ibv_qp_attr_mask) = NULL;
int (*IbvQueryQp)(ibv_qp*, ibv_qp_attr*, ibv_qp_attr_mask, ibv_qp_init_attr*) = NULL;
int (*IbvDestroyQp)(ibv_qp*) = NULL;
ibv_comp_channel* (*IbvCreateCompChannel)(ibv_context*) = NULL;
int (*IbvDestroyCompChannel)(ibv_comp_channel*) = NULL;
ibv_mr* (*IbvRegMr)(ibv_pd*, void*, size_t, int) = NULL;
int (*IbvDeregMr)(ibv_mr*) = NULL;
int (*IbvGetCqEvent)(ibv_comp_channel*, ibv_cq**, void**) = NULL;
void (*IbvAckCqEvents)(ibv_cq*, unsigned int) = NULL;
int (*IbvGetAsyncEvent)(ibv_context*, ibv_async_event*) = NULL;
void (*IbvAckAsyncEvent)(ibv_async_event*) = NULL;
const char* (*IbvEventTypeStr)(ibv_event_type) = NULL;
int (*IbvQueryEce)(ibv_qp*, ibv_ece*) = NULL;
int (*IbvSetEce)(ibv_qp*, ibv_ece*) = NULL;

// NOTE:
// ibv_post_send, ibv_post_recv, ibv_poll_cq, ibv_req_notify_cq are all inline function
// defined in infiniband/verbs.h.

static int g_gid_tbl_len = 0;
static uint8_t g_gid_index = 0;
static ibv_gid g_gid;
static uint16_t g_lid;
static int g_max_sge = 0;
static uint8_t g_port_num = 1;

static int g_comp_vector_index = 0;

butil::atomic<bool> g_rdma_available(false);

DEFINE_int32(rdma_max_sge, 0, "Max SGE num in a WR");
DEFINE_string(rdma_device, "", "The name of the HCA device used "
                               "(Empty means using the first active device)");
DEFINE_int32(rdma_port, 1, "The port number to use. For RoCE, it is always 1.");
DEFINE_int32(rdma_gid_index, -1, "The GID index to use. -1 means using the last one.");

// static const size_t SYSFS_SIZE = 4096;
static ibv_device** g_devices = NULL;
static ibv_context* g_context = NULL;
static SocketId g_async_socket;
static ibv_pd* g_pd = NULL;
static std::vector<ibv_mr*>* g_mrs = NULL; // mr registered by brpc

static butil::FlatMap<void*, ibv_mr*>* g_user_mrs;  // mr registered by user
static butil::Mutex* g_user_mrs_lock = NULL;

// Store the original IOBuf memalloc and memdealloc functions
static void* (*g_mem_alloc)(size_t) = NULL;
static void (*g_mem_dealloc)(void*) = NULL;

namespace {
struct IbvDeviceDeleter {
    void operator()(ibv_device** device_list) { __builtin_trap() /* STUB: not implemented */; }
};

struct IbvContextDeleter {
    void operator() (ibv_context* context) { __builtin_trap() /* STUB: not implemented */; }
};
}  // namespace

static void GlobalRelease() { __builtin_trap() /* STUB: not implemented */; }

void* UserExtendBlockPool(void* region_base, size_t region_size,
                          int block_type) { __builtin_trap() /* STUB: not implemented */; }

uint32_t RdmaRegisterMemory(void* buf, size_t size) { __builtin_trap() /* STUB: not implemented */; }

static void* BlockAllocate(size_t len) { __builtin_trap() /* STUB: not implemented */; }

void BlockDeallocate(void* buf) { __builtin_trap() /* STUB: not implemented */; }

static void FindRdmaLid() { __builtin_trap() /* STUB: not implemented */; }

static bool FindRdmaGid(ibv_context* context) { __builtin_trap() /* STUB: not implemented */; }

static void OnRdmaAsyncEvent(Socket* m) { __builtin_trap() /* STUB: not implemented */; }

#define LoadSymbol(handle, func, symbol)                 \
    *(void**)(&func) = dlsym(handle, symbol);            \
    if (!func) {                                         \
        LOG(ERROR) << "Fail to find symbol: " << symbol; \
        return -1;                                       \
    }

// Soft-load an OPTIONAL symbol: if the symbol is missing (e.g. the
// installed libibverbs predates rdma-core v35 which introduced the ECE
// APIs), leave the function pointer NULL and continue instead of failing
// the whole RDMA initialization. Callers MUST null-check before use.
#define LoadSymbolOptional(handle, func, symbol) \
    *(void**)(&func) = dlsym(handle, symbol);    \
    LOG_IF(WARNING, func == NULL)                \
        << "Optional symbol not found (feature disabled): " << symbol;

static int ReadRdmaDynamicLib() { __builtin_trap() /* STUB: not implemented */; }

static inline void ExitWithError() { __builtin_trap() /* STUB: not implemented */; }

/**
 * @brief Open the RDMA device specified by FLAGS_rdma_device or the first
 * available device if FLAGS_rdma_device is empty. Also, number of available
 * devices are written to `*num_available_devices`
 *
 * @param num_total Total number returned by ibv_open_devices
 * @param num_available_devices Location to write num available
 * @return ibv_context* nullptr if no device available or device_name not match
 */
static ibv_context* OpenDevice(int num_total, int* num_available_devices) { __builtin_trap() /* STUB: not implemented */; }

static void GlobalRdmaInitializeOrDieImpl() { __builtin_trap() /* STUB: not implemented */; }

static pthread_once_t initialize_rdma_once = PTHREAD_ONCE_INIT;

void GlobalRdmaInitializeOrDie() { __builtin_trap() /* STUB: not implemented */; }

uint32_t RegisterMemoryForRdma(void* buf, size_t len) { __builtin_trap() /* STUB: not implemented */; }

void DeregisterMemoryForRdma(void* buf) { __builtin_trap() /* STUB: not implemented */; }

int GetRdmaMaxSge() { __builtin_trap() /* STUB: not implemented */; }

int GetRdmaCompVector() { __builtin_trap() /* STUB: not implemented */; }

ibv_context* GetRdmaContext() { __builtin_trap() /* STUB: not implemented */; }

ibv_pd* GetRdmaPd() { __builtin_trap() /* STUB: not implemented */; }

uint32_t GetLKey(void* buf) { __builtin_trap() /* STUB: not implemented */; }

ibv_gid GetRdmaGid() { __builtin_trap() /* STUB: not implemented */; }

uint16_t GetRdmaLid() { __builtin_trap() /* STUB: not implemented */; }

uint8_t GetRdmaGidIndex() { __builtin_trap() /* STUB: not implemented */; }

uint8_t GetRdmaPortNum() { __builtin_trap() /* STUB: not implemented */; }

bool IsRdmaAvailable() { __builtin_trap() /* STUB: not implemented */; }

void GlobalDisableRdma() { __builtin_trap() /* STUB: not implemented */; }

bool SupportedByRdma(std::string protocol) { __builtin_trap() /* STUB: not implemented */; }

bool InitPollingModeWithTag(bthread_tag_t tag,
                            std::function<void(void)> callback,
                            std::function<void(void)> init_fn,
                            std::function<void(void)> release_fn) { __builtin_trap() /* STUB: not implemented */; }

void ReleasePollingModeWithTag(bthread_tag_t tag) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace rdma
}  // namespace brpc

#else

#include <stdlib.h>
#include "butil/logging.h"

namespace brpc {
namespace rdma {
void GlobalRdmaInitializeOrDie() { __builtin_trap() /* STUB: not implemented */; }
}
}

#endif  // if BRPC_WITH_RDMA
