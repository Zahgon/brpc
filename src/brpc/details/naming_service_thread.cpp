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


#include <set>
#include <pthread.h>
#include <gflags/gflags.h>
#include "bthread/butex.h"
#include "butil/scoped_lock.h"
#include "butil/logging.h"
#include "brpc/log.h"
#include "brpc/socket_map.h"
#include "brpc/details/naming_service_thread.h"


namespace brpc {

struct NSKey {
    std::string protocol;
    std::string service_name;
    ChannelSignature channel_signature;

    NSKey(const std::string& prot_in,
          const std::string& service_in,
          const ChannelSignature& sig)
        : protocol(prot_in), service_name(service_in), channel_signature(sig) { __builtin_trap() /* STUB: not implemented */; }
};
struct NSKeyHasher {
    size_t operator()(const NSKey& nskey) const { __builtin_trap() /* STUB: not implemented */; }
};
inline bool operator==(const NSKey& k1, const NSKey& k2) { __builtin_trap() /* STUB: not implemented */; }

typedef butil::FlatMap<NSKey, NamingServiceThread*, NSKeyHasher> NamingServiceMap;
// Construct on demand to make the code work before main()
static NamingServiceMap* g_nsthread_map = NULL;
static pthread_mutex_t g_nsthread_map_mutex = PTHREAD_MUTEX_INITIALIZER;

NamingServiceThread::Actions::Actions(NamingServiceThread* owner)
    : _owner(owner)
    , _wait_id(INVALID_BTHREAD_ID)
    , _has_wait_error(false)
    , _wait_error(0) { __builtin_trap() /* STUB: not implemented */; }

NamingServiceThread::Actions::~Actions() { __builtin_trap() /* STUB: not implemented */; }

void NamingServiceThread::Actions::AddServers(
    const std::vector<ServerNode>&) { __builtin_trap() /* STUB: not implemented */; }

void NamingServiceThread::Actions::RemoveServers(
    const std::vector<ServerNode>&) { __builtin_trap() /* STUB: not implemented */; }

void NamingServiceThread::Actions::ResetServers(
        const std::vector<ServerNode>& servers) { __builtin_trap() /* STUB: not implemented */; }

void NamingServiceThread::Actions::EndWait(int error_code) { __builtin_trap() /* STUB: not implemented */; }

int NamingServiceThread::Actions::WaitForFirstBatchOfServers() { __builtin_trap() /* STUB: not implemented */; }

NamingServiceThread::NamingServiceThread()
    : _tid(0)
    , _ns(NULL)
    , _actions(this) { __builtin_trap() /* STUB: not implemented */; }

NamingServiceThread::~NamingServiceThread() { __builtin_trap() /* STUB: not implemented */; }

void* NamingServiceThread::RunThis(void* arg) { __builtin_trap() /* STUB: not implemented */; }

int NamingServiceThread::Start(NamingService* naming_service,
                               const std::string& protocol,
                               const std::string& service_name,
                               const GetNamingServiceThreadOptions* opt_in) { __builtin_trap() /* STUB: not implemented */; }

int NamingServiceThread::WaitForFirstBatchOfServers() { __builtin_trap() /* STUB: not implemented */; }

void NamingServiceThread::EndWait(int error_code) { __builtin_trap() /* STUB: not implemented */; }

void NamingServiceThread::ServerNodeWithId2ServerId(
    const std::vector<ServerNodeWithId>& src,
    std::vector<ServerId>* dst, const NamingServiceFilter* filter) { __builtin_trap() /* STUB: not implemented */; }

int NamingServiceThread::AddWatcher(NamingServiceWatcher* watcher,
                                    const NamingServiceFilter* filter) { __builtin_trap() /* STUB: not implemented */; }
    
int NamingServiceThread::RemoveWatcher(NamingServiceWatcher* watcher) { __builtin_trap() /* STUB: not implemented */; }

void NamingServiceThread::Run() { __builtin_trap() /* STUB: not implemented */; }

static const size_t MAX_PROTOCOL_LEN = 31;

static const char* ParseNamingServiceUrl(const char* url, char* protocol) { __builtin_trap() /* STUB: not implemented */; }

int GetNamingServiceThread(
    butil::intrusive_ptr<NamingServiceThread>* nsthread_out,
    const char* url,
    const GetNamingServiceThreadOptions* options) { __builtin_trap() /* STUB: not implemented */; }

void NamingServiceThread::Describe(std::ostream& os,
                                   const DescribeOptions& options) const { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const NamingServiceThread& nsthr) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
