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


#include <ostream>
#include <vector>                           // std::vector
#include "butil/string_splitter.h"
#include "bvar/bvar.h"

#include "brpc/closure_guard.h"        // ClosureGuard
#include "brpc/controller.h"           // Controller
#include "brpc/errno.pb.h"
#include "brpc/server.h"
#include "brpc/builtin/common.h"
#include "brpc/builtin/vars_service.h"

namespace bvar {
DECLARE_bool(quote_vector);
}


namespace brpc {

// TODO(gejun): parameterize.
// This function returns the script to make bvar plot-able.
// The idea: flot graphs were attached to plot-able bvar as the next <div>
// when the html was generated. When user clicks a bvar, send a request to
// server to get the value series of the bvar. When the response comes back,
// plot and show the graph. Requests will be sent to server every 1 second
// until user clicks the bvar and hide the graph.
void PutVarsHeading(std::ostream& os, bool expand_all) { __builtin_trap() /* STUB: not implemented */; }

// We need the space before colon so that user does not have to remove
// trailing colon from $1
static const std::string VAR_SEP = " : ";

class VarsDumper : public bvar::Dumper {
public:
    explicit VarsDumper(butil::IOBufBuilder& os, bool use_html)
        : _os(os), _use_html(use_html) { __builtin_trap() /* STUB: not implemented */; }
    
    bool dump(const std::string& name, const butil::StringPiece& desc) { __builtin_trap() /* STUB: not implemented */; }

    void move_to(butil::IOBuf& buf) { __builtin_trap() /* STUB: not implemented */; }
    
private:
    DISALLOW_COPY_AND_ASSIGN(VarsDumper);
    
    butil::IOBufBuilder & _os;
    bool _use_html;
};

void VarsService::default_method(::google::protobuf::RpcController* cntl_base,
                                 const ::brpc::VarsRequest*,
                                 ::brpc::VarsResponse*,
                                 ::google::protobuf::Closure* done) { __builtin_trap() /* STUB: not implemented */; }

void VarsService::GetTabInfo(TabInfoList* info_list) const { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
