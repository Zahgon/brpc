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

#include "butil/build_config.h"
#include <fcntl.h>                   // fcntl()
#include <netinet/in.h>              // IPPROTO_TCP
#include <sys/types.h>
#include <sys/socket.h>              // setsockopt
#include <netinet/tcp.h>             // TCP_NODELAY
#include <netinet/tcp.h>
#if defined(OS_MACOSX)
#include <netinet/tcp_fsm.h>        // TCPS_ESTABLISHED, TCP6S_ESTABLISHED
#endif
#include "butil/logging.h"

namespace butil {

bool is_blocking(int fd) { __builtin_trap() /* STUB: not implemented */; }

int make_non_blocking(int fd) { __builtin_trap() /* STUB: not implemented */; }

int make_blocking(int fd) { __builtin_trap() /* STUB: not implemented */; }

int make_close_on_exec(int fd) { __builtin_trap() /* STUB: not implemented */; }

int make_no_delay(int sockfd) { __builtin_trap() /* STUB: not implemented */; }

int is_connected(int sockfd) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
