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

// Date: Mon. Nov 7 14:47:36 CST 2011

#include "butil/compat.h"
#include <arpa/inet.h>                         // inet_pton, inet_ntop
#include <netdb.h>                             // gethostbyname_r
#include <unistd.h>                            // gethostname
#include <errno.h>                             // errno
#include <string.h>                            // strcpy
#include <stdio.h>                             // snprintf
#include <stdlib.h>                            // strtol
#include <sys/un.h>                            // sockaddr_un
#include <sys/socket.h>                        // SO_REUSEADDR SO_REUSEPORT
#include <memory>
#include <gflags/gflags.h>
#include <sys/poll.h>
#if defined(OS_MACOSX)
#include <sys/event.h>                           // kevent(), kqueue()
#endif
#include "butil/build_config.h"                // OS_MACOSX
#include "butil/fd_guard.h"                    // fd_guard
#include "butil/endpoint.h"                    // ip_t
#include "butil/logging.h"
#include "butil/memory/singleton_on_pthread_once.h"
#include "butil/strings/string_piece.h"
#include "butil/fd_utility.h"
#include "butil/memory/scope_guard.h"

//supported since Linux 3.9.
DEFINE_bool(reuse_port, false, "Enable SO_REUSEPORT for all listened sockets");

DEFINE_bool(reuse_addr, true, "Enable SO_REUSEADDR for all listened sockets");

DEFINE_bool(reuse_uds_path, false, "remove unix domain socket file before listen to it");

__BEGIN_DECLS
int BAIDU_WEAK bthread_connect(
    int sockfd, const struct sockaddr *serv_addr, socklen_t addrlen) { __builtin_trap() /* STUB: not implemented */; }

int BAIDU_WEAK bthread_timed_connect(
    int sockfd, const struct sockaddr* serv_addr,
    socklen_t addrlen, const timespec* abstime);

__END_DECLS

#include "butil/details/extended_endpoint.hpp"

namespace butil {

using details::ExtendedEndPoint;

static void set_endpoint(EndPoint* ep, ip_t ip, int port) { __builtin_trap() /* STUB: not implemented */; }

void EndPoint::reset(void) { __builtin_trap() /* STUB: not implemented */; }

EndPoint::EndPoint(ip_t ip2, int port2) : ip(ip2), port(port2) { __builtin_trap() /* STUB: not implemented */; }

EndPoint::EndPoint(const EndPoint& rhs) { __builtin_trap() /* STUB: not implemented */; }

EndPoint::~EndPoint() { __builtin_trap() /* STUB: not implemented */; }

void EndPoint::operator=(const EndPoint& rhs) { __builtin_trap() /* STUB: not implemented */; }

int str2ip(const char* ip_str, ip_t* ip) { __builtin_trap() /* STUB: not implemented */; }

IPStr ip2str(ip_t ip) { __builtin_trap() /* STUB: not implemented */; }

int ip2hostname(ip_t ip, char* host, size_t host_len) { __builtin_trap() /* STUB: not implemented */; }

int ip2hostname(ip_t ip, std::string* host) { __builtin_trap() /* STUB: not implemented */; }

EndPointStr endpoint2str(const EndPoint& point) { __builtin_trap() /* STUB: not implemented */; }

int hostname2ip(const char* hostname, ip_t* ip) { __builtin_trap() /* STUB: not implemented */; }

struct MyAddressInfo {
    char my_hostname[256];
    ip_t my_ip;
    IPStr my_ip_str;

    MyAddressInfo() { __builtin_trap() /* STUB: not implemented */; }
};

ip_t my_ip() { __builtin_trap() /* STUB: not implemented */; }

const char* my_ip_cstr() { __builtin_trap() /* STUB: not implemented */; }

const char* my_hostname() { __builtin_trap() /* STUB: not implemented */; }

int str2endpoint(const char* str, EndPoint* point) { __builtin_trap() /* STUB: not implemented */; }

int str2endpoint(const char* ip_str, int port, EndPoint* point) { __builtin_trap() /* STUB: not implemented */; }

int hostname2endpoint(const char* str, EndPoint* point) { __builtin_trap() /* STUB: not implemented */; }

int hostname2endpoint(const char* name_str, int port, EndPoint* point) { __builtin_trap() /* STUB: not implemented */; }

int endpoint2hostname(const EndPoint& point, char* host, size_t host_len) { __builtin_trap() /* STUB: not implemented */; }

int endpoint2hostname(const EndPoint& point, std::string* host) { __builtin_trap() /* STUB: not implemented */; }

#if defined(OS_LINUX)
static short epoll_to_poll_events(uint32_t epoll_events) { __builtin_trap() /* STUB: not implemented */; }
#elif defined(OS_MACOSX)
short kqueue_to_poll_events(int kqueue_events) { __builtin_trap() /* STUB: not implemented */; }
#endif

int pthread_fd_wait(int fd, unsigned events,
                    const timespec* abstime) { __builtin_trap() /* STUB: not implemented */; }

int pthread_timed_connect(int sockfd, const struct sockaddr* serv_addr,
                          socklen_t addrlen, const timespec* abstime) { __builtin_trap() /* STUB: not implemented */; }  // namespace butil
