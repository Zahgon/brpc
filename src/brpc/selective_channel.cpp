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


#include <map>
#include <gflags/gflags.h>
#include "bthread/bthread.h"                         // bthread_id_xx
#include "brpc/socket.h"                             // SocketUser
#include "brpc/load_balancer.h"                      // LoadBalancer
#include "brpc/details/controller_private_accessor.h"        // RPCSender
#include "brpc/selective_channel.h"
#include "brpc/global.h"


namespace brpc {

DEFINE_int32(channel_check_interval, 1, 
             "seconds between consecutive health-checking of unaccessible"
             " sub channels inside SelectiveChannel");

namespace schan {

// This map is generally very small, std::map may be good enough.
typedef std::map<ChannelBase*, Socket*> ChannelToIdMap;

// Representing a sub channel.
class SubChannel : public SocketUser {
public:
    ChannelBase* chan;
    ChannelOwnership ownership;

    // internal channel is deleted after the fake Socket is SetFailed
    void BeforeRecycle(Socket*) { __builtin_trap() /* STUB: not implemented */; }

    int CheckHealth(Socket* ptr) { __builtin_trap() /* STUB: not implemented */; }

    void AfterRevived(Socket* ptr) { __builtin_trap() /* STUB: not implemented */; }
};

int GetSubChannelWeight(SocketUser* u) { __builtin_trap() /* STUB: not implemented */; }

// Load balance between fake sockets whose SocketUsers are sub channels.
class ChannelBalancer : public SharedLoadBalancer {
public:
    struct SelectOut {
        SelectOut() : need_feedback(false) { __builtin_trap() /* STUB: not implemented */; }

        ChannelBase* channel() { __builtin_trap() /* STUB: not implemented */; }
        
        SocketUniquePtr fake_sock;
        bool need_feedback;
    };
    
    ChannelBalancer() { __builtin_trap() /* STUB: not implemented */; }
    ~ChannelBalancer();
    int Init(const char* lb_name);
    int AddChannel(ChannelBase* sub_channel,
                   const SelectiveChannel::SubChannelOptions& subopt,
                   SelectiveChannel::ChannelHandle* handle);
    void RemoveAndDestroyChannel(const SelectiveChannel::ChannelHandle& handle);
    int SelectChannel(const LoadBalancer::SelectIn& in, SelectOut* out);
    int CheckHealth();
    void Describe(std::ostream& os, const DescribeOptions&);

private:
    butil::Mutex _mutex;
    // Find out duplicated sub channels.
    ChannelToIdMap _chan_map;
};

class SubDone;
class Sender;

struct Resource {
    Resource() : response(NULL), sub_done(NULL) { __builtin_trap() /* STUB: not implemented */; }
        
    google::protobuf::Message* response;
    SubDone* sub_done;
};

// The done to sub channels.
class SubDone : public google::protobuf::Closure {
public:
    explicit SubDone(Sender* owner)
        : _owner(owner)
        , _cid(INVALID_BTHREAD_ID)
        , _peer_id(INVALID_SOCKET_ID) { __builtin_trap() /* STUB: not implemented */; }
    ~SubDone() { __builtin_trap() /* STUB: not implemented */; }
    void Run();

    Sender* _owner;
    CallId _cid;
    SocketId _peer_id;
    Controller _cntl;
};

// The sender to intercept Controller::IssueRPC
class Sender : public RPCSender,
               public google::protobuf::Closure {
friend class SubDone;
public:
    Sender(Controller* cntl,
           const google::protobuf::Message* request,
           google::protobuf::Message* response,
           const butil::intrusive_ptr<SharedLoadBalancer>& lb,
           google::protobuf::Closure* user_done);
    ~Sender() { __builtin_trap() /* STUB: not implemented */; }
    int IssueRPC(int64_t start_realtime_us);
    Resource PopFree();
    bool PushFree(const Resource& r);
    const Controller* SubController(int index) const;
    void Run();
    void Clear();

private:
    Controller* _main_cntl;
    const google::protobuf::Message* _request;
    google::protobuf::Message* _response;
    butil::intrusive_ptr<SharedLoadBalancer> _lb;
    google::protobuf::Closure* _user_done;
    short _nfree;
    short _nalloc;
    bool _finished;
    Resource _free_resources[2];
    Resource _alloc_resources[2];
    SubDone _sub_done0;
};

// ===============================================

ChannelBalancer::~ChannelBalancer() { __builtin_trap() /* STUB: not implemented */; }

int ChannelBalancer::Init(const char* lb_name) { __builtin_trap() /* STUB: not implemented */; }

int ChannelBalancer::AddChannel(ChannelBase* sub_channel,
                                const SelectiveChannel::SubChannelOptions& subopt,
                                SelectiveChannel::ChannelHandle* handle) { __builtin_trap() /* STUB: not implemented */; }

void ChannelBalancer::RemoveAndDestroyChannel(const SelectiveChannel::ChannelHandle& handle) { __builtin_trap() /* STUB: not implemented */; }

inline int ChannelBalancer::SelectChannel(const LoadBalancer::SelectIn& in,
                                          SelectOut* out) { __builtin_trap() /* STUB: not implemented */; }

int ChannelBalancer::CheckHealth() { __builtin_trap() /* STUB: not implemented */; }

void ChannelBalancer::Describe(std::ostream& os,
                               const DescribeOptions& options) { __builtin_trap() /* STUB: not implemented */; }

// ===================================

Sender::Sender(Controller* cntl,
               const google::protobuf::Message* request,
               google::protobuf::Message* response,
               const butil::intrusive_ptr<SharedLoadBalancer>& lb,
               google::protobuf::Closure* user_done)
    : _main_cntl(cntl)
    , _request(request)
    , _response(response)
    , _lb(lb)
    , _user_done(user_done)
    , _nfree(0)
    , _nalloc(0)
    , _finished(false)
    , _sub_done0(this) { __builtin_trap() /* STUB: not implemented */; }

int Sender::IssueRPC(int64_t start_realtime_us) { __builtin_trap() /* STUB: not implemented */; }

void SubDone::Run() { __builtin_trap() /* STUB: not implemented */; }

void Sender::Run() { __builtin_trap() /* STUB: not implemented */; }

void Sender::Clear() { __builtin_trap() /* STUB: not implemented */; }

inline Resource Sender::PopFree() { __builtin_trap() /* STUB: not implemented */; }

inline bool Sender::PushFree(const Resource& r) { __builtin_trap() /* STUB: not implemented */; }

inline const Controller* Sender::SubController(int index) const { __builtin_trap() /* STUB: not implemented */; }

}  // namespace schan

const Controller* GetSubControllerOfSelectiveChannel(
    const RPCSender* sender, int index) { __builtin_trap() /* STUB: not implemented */; }

static void PassSerializeRequest(butil::IOBuf*, Controller*,
                                 const google::protobuf::Message*) { __builtin_trap() /* STUB: not implemented */; }

SelectiveChannel::SelectiveChannel() { __builtin_trap() /* STUB: not implemented */; }

SelectiveChannel::~SelectiveChannel() { __builtin_trap() /* STUB: not implemented */; }

int SelectiveChannel::Init(const char* lb_name, const ChannelOptions* options) { __builtin_trap() /* STUB: not implemented */; }

bool SelectiveChannel::initialized() const { __builtin_trap() /* STUB: not implemented */; }

int SelectiveChannel::AddChannel(ChannelBase* sub_channel,
                                 const SubChannelOptions& option,
                                 ChannelHandle* handle) { __builtin_trap() /* STUB: not implemented */; }

void SelectiveChannel::RemoveAndDestroyChannel(const ChannelHandle& handle) { __builtin_trap() /* STUB: not implemented */; }

void SelectiveChannel::CallMethod(
    const google::protobuf::MethodDescriptor* method,
    google::protobuf::RpcController* controller_base,
    const google::protobuf::Message* request,
    google::protobuf::Message* response,
    google::protobuf::Closure* user_done) { __builtin_trap() /* STUB: not implemented */; }

int SelectiveChannel::CheckHealth() { __builtin_trap() /* STUB: not implemented */; }

void SelectiveChannel::Describe(
    std::ostream& os, const DescribeOptions& options) const { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
