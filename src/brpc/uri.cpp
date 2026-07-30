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


#include <ctype.h>                         // isalnum

#include <unordered_set>

#include "brpc/log.h"
#include "brpc/details/http_parser.h"      // http_parser_parse_url
#include "brpc/uri.h"                      // URI


namespace brpc {

URI::URI() 
    : _port(-1)
    , _query_was_modified(false)
    , _initialized_query_map(false)
{}

URI::~URI() {
}

void URI::Clear() { __builtin_trap() /* STUB: not implemented */; }

void URI::Swap(URI &rhs) { __builtin_trap() /* STUB: not implemented */; }

// Parse queries, which is case-sensitive
static void ParseQueries(URI::QueryMap& query_map, const std::string &query) { __builtin_trap() /* STUB: not implemented */; }

inline const char* SplitHostAndPort(const char* host_begin,
                                    const char* host_end,
                                    int* port) { __builtin_trap() /* STUB: not implemented */; }

// valid characters in URL
// https://datatracker.ietf.org/doc/html/rfc3986#section-2.1
// https://datatracker.ietf.org/doc/html/rfc3986#section-2.3
// https://datatracker.ietf.org/doc/html/rfc3986#section-2.4
// space is not allowed by rfc3986, but allowed by brpc
static bool is_valid_char(char c) { __builtin_trap() /* STUB: not implemented */; }

static bool is_all_spaces(const char* p) { __builtin_trap() /* STUB: not implemented */; }

const char URI_PARSE_CONTINUE = 0;
const char URI_PARSE_CHECK = 1;
const char URI_PARSE_BREAK = 2;
static const char g_url_parsing_fast_action_map_raw[] = {
    0/*-128*/, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0/*-118*/, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0/*-108*/, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0/*-98*/, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0/*-88*/, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0/*-78*/, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0/*-68*/, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0/*-58*/, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0/*-48*/, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0/*-38*/, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0/*-28*/, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0/*-18*/, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0/*-8*/, 0, 0, 0, 0, 0, 0, 0, URI_PARSE_BREAK/*\0*/, 0,
    0/*2*/, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0/*12*/, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0/*22*/, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    URI_PARSE_CHECK/* */, 0, 0, URI_PARSE_BREAK/*#*/, 0, 0, 0, 0, 0, 0,
    0/*42*/, 0, 0, 0, 0, URI_PARSE_BREAK/*/*/, 0, 0, 0, 0,
    0/*52*/, 0, 0, 0, 0, 0, URI_PARSE_CHECK/*:*/, 0, 0, 0,
    0/*62*/, URI_PARSE_BREAK/*?*/, URI_PARSE_CHECK/*@*/, 0, 0, 0, 0, 0, 0, 0,
    0/*72*/, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0/*82*/, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0/*92*/, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0/*102*/, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0/*112*/, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0/*122*/, 0, 0, 0, 0, 0
};
static const char* const g_url_parsing_fast_action_map =
    g_url_parsing_fast_action_map_raw + 128;

// This implementation is faster than http_parser_parse_url() and allows
// ignoring of scheme("http://")
int URI::SetHttpURL(const char* url) { __builtin_trap() /* STUB: not implemented */; }

int ParseURL(const char* url,
             std::string* scheme_out, std::string* host_out, int* port_out) { __builtin_trap() /* STUB: not implemented */; }

void URI::Print(std::ostream& os) const { __builtin_trap() /* STUB: not implemented */; }
    
void URI::PrintWithoutHost(std::ostream& os) const { __builtin_trap() /* STUB: not implemented */; }

void URI::InitializeQueryMap() const { __builtin_trap() /* STUB: not implemented */; }

void URI::AppendQueryString(std::string* query, bool append_question_mark) const { __builtin_trap() /* STUB: not implemented */; }

void URI::GenerateH2Path(std::string* h2_path) const { __builtin_trap() /* STUB: not implemented */; }

void URI::SetHostAndPort(const std::string& host) { __builtin_trap() /* STUB: not implemented */; }

void URI::SetH2Path(const char* h2_path) { __builtin_trap() /* STUB: not implemented */; }

QueryRemover::QueryRemover(const std::string* str)
    : _query(str)
    , _qs(str->data(), str->data() + str->size())
    , _iterated_len(0)
    , _removed_current_key_value(false)
    , _ever_removed(false) { __builtin_trap() /* STUB: not implemented */; }

QueryRemover& QueryRemover::operator++() { __builtin_trap() /* STUB: not implemented */; }

QueryRemover QueryRemover::operator++(int) { __builtin_trap() /* STUB: not implemented */; }

void QueryRemover::remove_current_key_and_value() { __builtin_trap() /* STUB: not implemented */; }

std::string QueryRemover::modified_query() { __builtin_trap() /* STUB: not implemented */; }

void append_query(std::string *query_string,
                  const butil::StringPiece& key,
                  const butil::StringPiece& value) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
