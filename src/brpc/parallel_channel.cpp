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


#include "bthread/bthread.h"                  // bthread_id_xx
#include "bthread/unstable.h"                 // bthread_timer_add
#include "butil/atomicops.h"
#include "butil/time.h"
#include "butil/macros.h"
#include "brpc/details/controller_private_accessor.h"
#include "brpc/parallel_channel.h"

namespace brpc {

DECLARE_bool(usercode_in_pthread);

// Not see difference when memory is cached.
#ifdef BRPC_CACHE_PCHAN_MEM
struct Memory {
    int size;
    void* ptr;
};
static __thread Memory tls_cached_pchan_mem = { 0, NULL };
#endif

class ParallelChannelDone : public google::protobuf::Closure {
private:
    ParallelChannelDone(int fail_limit, int success_limit,
                        int ndone, int nchan, int memsize,
                        Controller* cntl, google::protobuf::Closure* user_done)
        : _fail_limit(fail_limit)
        , _success_limit(success_limit)
        , _ndone(ndone)
        , _nchan(nchan)
        , _memsize(memsize)
        , _current_success(0)
        , _current_fail(0)
        , _current_done(0)
        , _cntl(cntl)
        , _user_done(user_done)
        , _callmethod_bthread(INVALID_BTHREAD)
        , _callmethod_pthread(0) { __builtin_trap() /* STUB: not implemented */; }

public:
    class SubDone : public google::protobuf::Closure {
    public:
        SubDone() : shared_data(NULL) { __builtin_trap() /* STUB: not implemented */; }

        ~SubDone() override { __builtin_trap() /* STUB: not implemented */; }
 
        void Run() override { __builtin_trap() /* STUB: not implemented */; }

        ParallelChannelDone* shared_data;
        butil::intrusive_ptr<ResponseMerger> merger;
        SubCall ap;
        Controller cntl;
    };
    
    static ParallelChannelDone* Create(
        int fail_limit, int success_limit,
        int ndone, const SubCall* aps, int nchan,
        Controller* cntl, google::protobuf::Closure* user_done) { __builtin_trap() /* STUB: not implemented */; }

    static void Destroy(ParallelChannelDone* d) { __builtin_trap() /* STUB: not implemented */; }

    void Run() override { __builtin_trap() /* STUB: not implemented */; }

    static void* RunOnComplete(void* arg) { __builtin_trap() /* STUB: not implemented */; }

    // For otherwhere to know if they're in the same thread.
    void SaveThreadInfoOfCallsite() { __builtin_trap() /* STUB: not implemented */; }

    bool IsSameThreadAsCallMethod() const { __builtin_trap() /* STUB: not implemented */; }
    
    void OnSubDoneRun(SubDone* fin) { __builtin_trap() /* STUB: not implemented */; }

    void OnComplete() { __builtin_trap() /* STUB: not implemented */; }

    int sub_done_size() const { __builtin_trap() /* STUB: not implemented */; }
    SubDone* sub_done(int i) { __builtin_trap() /* STUB: not implemented */; }
    const SubDone* sub_done(int i) const { __builtin_trap() /* STUB: not implemented */; }


    int& sub_done_map(int i) { __builtin_trap() /* STUB: not implemented */; }

    int sub_done_map(int i) const { __builtin_trap() /* STUB: not implemented */; }
    
    int sub_channel_size() const { __builtin_trap() /* STUB: not implemented */; }
    // Different from sub_done(), sub_channel_controller returns NULL for
    // invalid accesses and never crashes.
    const Controller* sub_channel_controller(int i) const { __builtin_trap() /* STUB: not implemented */; }

private:
    int _fail_limit;
    int _success_limit;
    int _ndone;
    int _nchan;
#if defined(__clang__)
    int ALLOW_UNUSED _memsize;
#else
    int _memsize;
#endif
    butil::atomic<int> _current_success;
    butil::atomic<int> _current_fail;
    butil::atomic<uint32_t> _current_done;
    Controller* _cntl;
    google::protobuf::Closure* _user_done;
    bthread_t _callmethod_bthread;
    pthread_t _callmethod_pthread;
    SubDone _sub_done[0];
};

// Used in controller.cpp
void DestroyParallelChannelDone(google::protobuf::Closure* c) { __builtin_trap() /* STUB: not implemented */; }

const Controller* GetSubControllerOfParallelChannel(
    const google::protobuf::Closure* c, int i) { __builtin_trap() /* STUB: not implemented */; }

int ParallelChannel::Init(const ParallelChannelOptions* options) { __builtin_trap() /* STUB: not implemented */; }

int ParallelChannel::AddChannel(ChannelBase* sub_channel,
                                ChannelOwnership ownership,
                                CallMapper* call_mapper,
                                ResponseMerger* merger) { __builtin_trap() /* STUB: not implemented */; }

int ParallelChannel::AddChannel(ChannelBase* sub_channel,
                                ChannelOwnership ownership,
                                const butil::intrusive_ptr<CallMapper>& call_mapper,
                                const butil::intrusive_ptr<ResponseMerger>& merger) { __builtin_trap() /* STUB: not implemented */; }

struct SortByChannelPtr {
    bool operator()(const ParallelChannel::SubChan& c1,
                    const ParallelChannel::SubChan& c2) const { __builtin_trap() /* STUB: not implemented */; }
};

struct EqualChannelPtr {
    bool operator()(const ParallelChannel::SubChan& c1,
                    const ParallelChannel::SubChan& c2) const { __builtin_trap() /* STUB: not implemented */; }
};

void ParallelChannel::Reset() { __builtin_trap() /* STUB: not implemented */; }

ParallelChannel::~ParallelChannel() { __builtin_trap() /* STUB: not implemented */; }

static void HandleTimeout(void* arg) { __builtin_trap() /* STUB: not implemented */; }

void* ParallelChannel::RunDoneAndDestroy(void* arg) { __builtin_trap() /* STUB: not implemented */; }

void ParallelChannel::CallMethod(
    const google::protobuf::MethodDescriptor* method,
    google::protobuf::RpcController* cntl_base,
    const google::protobuf::Message* request,
    google::protobuf::Message* response,
    google::protobuf::Closure* done) { __builtin_trap() /* STUB: not implemented */; }

int ParallelChannel::Weight() { __builtin_trap() /* STUB: not implemented */; }

int ParallelChannel::CheckHealth() { __builtin_trap() /* STUB: not implemented */; }

void ParallelChannel::Describe(
    std::ostream& os, const DescribeOptions& options) const { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
