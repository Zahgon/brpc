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


#include "brpc/http_status_code.h"     // HTTP_STATUS_*
#include "brpc/http_header.h"


namespace brpc {

const char* HttpHeader::SET_COOKIE = "set-cookie";
const char* HttpHeader::COOKIE = "cookie";
const char* HttpHeader::CONTENT_TYPE = "content-type";

HttpHeader::HttpHeader() 
    : _status_code(HTTP_STATUS_OK)
    , _method(HTTP_METHOD_GET)
    , _version(1, 1)
    , _first_set_cookie(NULL) { __builtin_trap() /* STUB: not implemented */; }

void HttpHeader::Swap(HttpHeader &rhs) { __builtin_trap() /* STUB: not implemented */; }

void HttpHeader::Clear() { __builtin_trap() /* STUB: not implemented */; }

const std::string* HttpHeader::GetHeader(const char* key) const { __builtin_trap() /* STUB: not implemented */; }

const std::string* HttpHeader::GetHeader(const std::string& key) const { __builtin_trap() /* STUB: not implemented */; }

std::vector<const std::string*> HttpHeader::GetAllSetCookieHeader() const { __builtin_trap() /* STUB: not implemented */; }

std::vector<const std::string*>
HttpHeader::GetMultiLineHeaders(const std::string& key) const { __builtin_trap() /* STUB: not implemented */; }

void HttpHeader::SetHeader(const std::string& key,
                           const std::string& value) { __builtin_trap() /* STUB: not implemented */; }

void HttpHeader::RemoveHeader(const char* key) { __builtin_trap() /* STUB: not implemented */; }

void HttpHeader::AppendHeader(const std::string& key,
    const butil::StringPiece& value) { __builtin_trap() /* STUB: not implemented */; }

const char* HttpHeader::reason_phrase() const { __builtin_trap() /* STUB: not implemented */; }
    
void HttpHeader::set_status_code(int status_code) { __builtin_trap() /* STUB: not implemented */; }

std::string& HttpHeader::GetOrAddHeader(const std::string& key) { __builtin_trap() /* STUB: not implemented */; }

std::string& HttpHeader::AddHeader(const std::string& key) { __builtin_trap() /* STUB: not implemented */; }

const HttpHeader& DefaultHttpHeader() { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
