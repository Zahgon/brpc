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


#ifndef BRPC_BUILTIN_TABBED_H
#define BRPC_BUILTIN_TABBED_H

#include <string>
#include <vector>

namespace brpc {

// Contain the information for showing a tab.
struct TabInfo {
    std::string tab_name;
    std::string path;

    bool valid() const { __builtin_trap() /* STUB: not implemented */; }
};

// For appending TabInfo
class TabInfoList {
public:
    TabInfoList() { __builtin_trap() /* STUB: not implemented */; }
    TabInfo* add() { __builtin_trap() /* STUB: not implemented */; }
    size_t size() const { __builtin_trap() /* STUB: not implemented */; }
    const TabInfo& operator[](size_t i) const { __builtin_trap() /* STUB: not implemented */; }
    void resize(size_t newsize) { __builtin_trap() /* STUB: not implemented */; }
private:
    TabInfoList(const TabInfoList&);
    void operator=(const TabInfoList&);
    std::vector<TabInfo> _list;
};

// Inherit this class to show the service with one or more tabs.
// NOTE: tabbed services are not shown in /status.
// Example:
//   #include <brpc/builtin/common.h>
//   ...
//   void MySerivce::GetTabInfo(brpc::TabInfoList* info_list) const {
//     brpc::TabInfo* info = info_list->add();
//     info->tab_name = "my_tab";
//     info->path = "/MyService/MyMethod";
//   }
//   void MyService::MyMethod(::google::protobuf::RpcController* controller,
//                            const XXXRequest* request,
//                            XXXResponse* response,
//                            ::google::protobuf::Closure* done) {
//     ...
//     if (use_html) {
//       os << "<!DOCTYPE html><html><head>\n"
//          << "<script language=\"javascript\" type=\"text/javascript\" src=\"/js/jquery_min\"></script>\n"
//          << brpc::TabsHead() << "</head><body>";
//       cntl->server()->PrintTabsBody(os, "my_tab");
//     }
//     ...
//     if (use_html) {
//       os << "</body></html>";
//     }
//   }
// Note: don't forget the jquery.
class Tabbed {
public:
    virtual ~Tabbed() = default;
    virtual void GetTabInfo(TabInfoList* info_list) const = 0;
};

} // namespace brpc


#endif // BRPC_BUILTIN_TABBED_H
