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


#include <pthread.h>
#include "brpc/builtin/sorttable_js.h"


namespace brpc {

static pthread_once_t s_sorttable_buf_once = PTHREAD_ONCE_INIT; 
static butil::IOBuf* s_sorttable_buf = NULL;
static void InitSortTableBuf() { __builtin_trap() /* STUB: not implemented */; }
const butil::IOBuf& sorttable_js_iobuf() { __builtin_trap() /* STUB: not implemented */; }

/*
  SortTable
  version 2
  7th April 2007
  Stuart Langridge, http://www.kryogenix.org/code/browser/sorttable/

  Instructions:
  Download this file
  Add <script src=\"sorttable.js\"></script> to your HTML
  Add class=\"sortable\" to any table you'd like to make sortable
  Click on the headers to sort

  Thanks to many, many people for contributions and suggestions.
  Licenced as X11: http://www.kryogenix.org/code/browser/licence.html
  This basically means: do what you want with it.
*/

const char* sorttable_js() { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
