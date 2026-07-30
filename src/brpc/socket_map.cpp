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
#include <map>
#include "bthread/bthread.h"
#include "butil/time.h"
#include "butil/scoped_lock.h"
#include "butil/logging.h"
#include "butil/debug/leak_annotations.h"
#include "brpc/log.h"
#include "brpc/protocol.h"
#include "brpc/input_messenger.h"
#include "brpc/reloadable_flags.h"
#include "brpc/socket_map.h"

namespace brpc {

DEFINE_int32(health_check_interval, 3, 
             "seconds between consecutive health-checkings");
// NOTE: Must be limited to positive to guarantee correctness of SocketMapRemove.
BRPC_VALIDATE_GFLAG(health_check_interval, PositiveInteger);

DEFINE_int32(idle_timeout_second, 30, 
             "Pooled connections without data transmission for so many "
             "seconds will be closed. No effect for non-positive values");
BRPC_VALIDATE_GFLAG(idle_timeout_second, PassValidate);

DEFINE_int32(defer_close_second, 0,
             "Defer close of connections for so many seconds even if the"
             " connection is not used by anyone. Close immediately for "
             "non-positive values.");
BRPC_VALIDATE_GFLAG(defer_close_second, PassValidate);

DEFINE_bool(defer_close_respect_idle, false,
            "When defer_close_second > 0, close a connection immediately when "
            "the last reference is removed and the socket has already been "
            "idle for longer than defer_close_second. Disabled by default for "
            "backward compatibility.");
BRPC_VALIDATE_GFLAG(defer_close_respect_idle, PassValidate);

DEFINE_bool(show_socketmap_in_vars, false,
            "[DEBUG] Describe SocketMaps in /vars");
BRPC_VALIDATE_GFLAG(show_socketmap_in_vars, PassValidate);

DEFINE_bool(reserve_one_idle_socket, false,
            "Reserve one idle socket for pooled connections when idle_timeout_second > 0");

static pthread_once_t g_socket_map_init = PTHREAD_ONCE_INIT;
static butil::static_atomic<SocketMap*> g_socket_map = BUTIL_STATIC_ATOMIC_INIT(NULL);

class GlobalSocketCreator : public SocketCreator {
public:
    int CreateSocket(const SocketOptions& opt, SocketId* id) override { __builtin_trap() /* STUB: not implemented */; }
};

static void CreateClientSideSocketMap() { __builtin_trap() /* STUB: not implemented */; }

SocketMap* get_client_side_socket_map() { __builtin_trap() /* STUB: not implemented */; }
SocketMap* get_or_new_client_side_socket_map() { __builtin_trap() /* STUB: not implemented */; }

int SocketMapInsert(const SocketMapKey& key, SocketId* id,
                    SocketOptions& opt) { __builtin_trap() /* STUB: not implemented */; }

int SocketMapFind(const SocketMapKey& key, SocketId* id) { __builtin_trap() /* STUB: not implemented */; }

void SocketMapRemove(const SocketMapKey& key) { __builtin_trap() /* STUB: not implemented */; }

void SocketMapList(std::vector<SocketId>* ids) { __builtin_trap() /* STUB: not implemented */; }

// ========== SocketMap impl. ============

SocketMapOptions::SocketMapOptions()
    : socket_creator(NULL)
    , suggested_map_size(1024)
    , idle_timeout_second_dynamic(NULL)
    , idle_timeout_second(0)
    , defer_close_second_dynamic(NULL)
    , defer_close_second(0)
    , defer_close_respect_idle_dynamic(NULL) { __builtin_trap() /* STUB: not implemented */; }

SocketMap::SocketMap()
    : _exposed_in_bvar(false)
    , _this_map_bvar(NULL)
    , _has_close_idle_thread(false) { __builtin_trap() /* STUB: not implemented */; }

SocketMap::~SocketMap() { __builtin_trap() /* STUB: not implemented */; }

int SocketMap::Init(const SocketMapOptions& options) { __builtin_trap() /* STUB: not implemented */; }

void SocketMap::Print(std::ostream& os) { __builtin_trap() /* STUB: not implemented */; }

void SocketMap::PrintSocketMap(std::ostream& os, void* arg) { __builtin_trap() /* STUB: not implemented */; }

void SocketMap::ShowSocketMapInBvarIfNeed() { __builtin_trap() /* STUB: not implemented */; }

int SocketMap::Insert(const SocketMapKey& key, SocketId* id,
                      SocketOptions& opt) { __builtin_trap() /* STUB: not implemented */; }

void SocketMap::Remove(const SocketMapKey& key, SocketId expected_id) { __builtin_trap() /* STUB: not implemented */; }

void SocketMap::RemoveInternal(const SocketMapKey& key,
                               SocketId expected_id,
                               bool remove_orphan) { __builtin_trap() /* STUB: not implemented */; }

void SocketMap::ReleaseReference(Socket* s) { __builtin_trap() /* STUB: not implemented */; }

int SocketMap::Find(const SocketMapKey& key, SocketId* id) { __builtin_trap() /* STUB: not implemented */; }

void SocketMap::List(std::vector<SocketId>* ids) { __builtin_trap() /* STUB: not implemented */; }

void SocketMap::List(std::vector<butil::EndPoint>* pts) { __builtin_trap() /* STUB: not implemented */; }

void SocketMap::ListOrphans(int64_t defer_us, std::vector<SocketMapKey>* out) { __builtin_trap() /* STUB: not implemented */; }

void* SocketMap::RunWatchConnections(void* arg) { __builtin_trap() /* STUB: not implemented */; }

void SocketMap::WatchConnections() { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
