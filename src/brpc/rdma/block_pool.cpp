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

#include <errno.h>
#include <stdlib.h>
#include <vector>
#include <gflags/gflags.h>
#include "butil/fast_rand.h"
#include "butil/iobuf.h"
#include "butil/object_pool.h"
#include "butil/thread_local.h"
#include "butil/memory/scope_guard.h"
#include "brpc/rdma/block_pool.h"

namespace brpc {
namespace rdma {

DEFINE_int32(rdma_memory_pool_initial_size_mb, 1024,
             "Initial size of memory pool for RDMA (MB)");
DEFINE_int32(rdma_memory_pool_increase_size_mb, 1024,
             "Increased size of memory pool for RDMA (MB)");
DEFINE_int32(rdma_memory_pool_max_regions, 3, "Max number of regions");
DEFINE_int32(rdma_memory_pool_buckets, 4, "Number of buckets to reduce race");
DEFINE_int32(rdma_memory_pool_tls_cache_num, 128, "Number of cached block in tls");
DEFINE_bool(rdma_memory_pool_user_specified_memory, false,
            "If true, the user must call UserExtendBlockPool() to extend "
            "memory. bRPC will not handle memory extension.");
DEFINE_string(rdma_recv_block_type, "default", "Default size type for recv WR: "
              "default(8KB - 32B)/large(64KB - 32B)/huge(2MB - 32B)");

static RegisterCallback g_cb = NULL;

// Number of bytes in 1MB
static const size_t BYTES_IN_MB = 1048576;

static const int BLOCK_DEFAULT = 0; // 8KB
static const int BLOCK_LARGE = 1;  // 64KB
static const int BLOCK_HUGE = 2;  // 2MB
static const int BLOCK_SIZE_COUNT = 3;
static size_t g_block_size[BLOCK_SIZE_COUNT] = { 8192, 65536, 2 * BYTES_IN_MB };

struct IdleNode {
    void* start;
    size_t len;
    IdleNode* next;
};

struct Region {
    Region() { __builtin_trap() /* STUB: not implemented */; }
    uintptr_t start;
    size_t size;
    uint32_t block_type;
    uint32_t id;  // lkey
};

static const int32_t RDMA_MEMORY_POOL_MIN_REGIONS = 1;
static const int32_t RDMA_MEMORY_POOL_MAX_REGIONS = 16;
static Region g_regions[RDMA_MEMORY_POOL_MAX_REGIONS];
static int g_region_num = 0;

static const int32_t RDMA_MEMORY_POOL_MIN_SIZE = 32;  // 16MB
static const int32_t RDMA_MEMORY_POOL_MAX_SIZE = 1048576;  // 1TB

static const int32_t RDMA_MEMORY_POOL_MIN_BUCKETS = 1;
static const int32_t RDMA_MEMORY_POOL_MAX_BUCKETS = 16;
static size_t g_buckets = 1;

static bool g_dump_enable = false;
static butil::Mutex* g_dump_mutex = NULL;

// Only for default block size
static __thread IdleNode* tls_idle_list = NULL;
static __thread size_t tls_idle_num = 0;
static __thread bool tls_inited = false;
static butil::Mutex* g_tls_info_mutex = NULL;
static size_t g_tls_info_cnt = 0;
static size_t* g_tls_info[1024];

// For each block size, there are some buckets of idle list to reduce race.
struct GlobalInfo {
    std::vector<IdleNode*> idle_list[BLOCK_SIZE_COUNT];
    std::vector<butil::Mutex*> lock[BLOCK_SIZE_COUNT];
    std::vector<size_t> idle_size[BLOCK_SIZE_COUNT];
    int region_num[BLOCK_SIZE_COUNT];
    butil::Mutex extend_lock;
    std::vector<IdleNode*> expansion_list[BLOCK_SIZE_COUNT];
    std::vector<size_t> expansion_size[BLOCK_SIZE_COUNT];
};
static GlobalInfo* g_info = NULL;

static inline Region* GetRegion(const void* buf) { __builtin_trap() /* STUB: not implemented */; }

uint32_t GetRegionId(const void* buf) { __builtin_trap() /* STUB: not implemented */; }

static void* ExtendBlockPoolImpl(void* region_base, size_t region_size, int block_type) { __builtin_trap() /* STUB: not implemented */; }

// Extend the block pool with a new region (with different region ID)
static void* ExtendBlockPool(size_t region_size, int block_type) { __builtin_trap() /* STUB: not implemented */; }

void* ExtendBlockPoolByUser(void* region_base, size_t region_size, int block_type) { __builtin_trap() /* STUB: not implemented */; }

bool InitBlockPool(RegisterCallback cb) { __builtin_trap() /* STUB: not implemented */; }

static void MoveExpansionList2EmptyIdleList(int block_type, size_t index) { __builtin_trap() /* STUB: not implemented */; }

static void* AllocBlockFrom(int block_type) { __builtin_trap() /* STUB: not implemented */; }

void* AllocBlock(size_t size) { __builtin_trap() /* STUB: not implemented */; }

void RecycleAll() { __builtin_trap() /* STUB: not implemented */; }

int DeallocBlock(void* buf) { __builtin_trap() /* STUB: not implemented */; }

size_t GetBlockSize(int type) { __builtin_trap() /* STUB: not implemented */; }

size_t GetRdmaBlockSize() { __builtin_trap() /* STUB: not implemented */; }

int GetRdmaBlockType() { __builtin_trap() /* STUB: not implemented */; }

void DumpMemoryPoolInfo(std::ostream& os) { __builtin_trap() /* STUB: not implemented */; }

// Just for UT
void DestroyBlockPool() { __builtin_trap() /* STUB: not implemented */; }

// Just for UT
int GetBlockType(void* buf) { __builtin_trap() /* STUB: not implemented */; }

// Just for UT
size_t GetGlobalLen(int block_type) { __builtin_trap() /* STUB: not implemented */; }

// Just for UT
size_t GetRegionNum() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace rdma
}  // namespace brpc

#endif  // if BRPC_WITH_RDMA
