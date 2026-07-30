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

#include <string>                               // std::string
#include <iostream>
#include <gflags/gflags.h>
#include "butil/macros.h"
#include "butil/logging.h"                       // LOG
#include "butil/scoped_lock.h"
#include "butil/endpoint.h"
#include "butil/base64.h"
#include "bthread/bthread.h"                    // bthread_usleep
#include "brpc/log.h"
#include "brpc/reloadable_flags.h"
#include "brpc/details/http_message.h"

namespace brpc {

DEFINE_bool(allow_chunked_length, false,
            "Allow both Transfer-Encoding and Content-Length headers are present.");
DEFINE_bool(allow_http_1_1_request_without_host, true,
            "Allow HTTP/1.1 request without host which violates the HTTP/1.1 specification.");
DEFINE_bool(http_verbose, false,
            "[DEBUG] Print EVERY http request/response");
DEFINE_int32(http_verbose_max_body_length, 512,
             "[DEBUG] Max body length printed when -http_verbose is on");
DECLARE_int64(socket_max_unwritten_bytes);
DECLARE_uint64(max_body_size);

// Implement callbacks for http parser

int HttpMessage::on_message_begin(http_parser *parser) { __builtin_trap() /* STUB: not implemented */; }

// For request
int HttpMessage::on_url(http_parser *parser, 
                        const char *at, const size_t length) { __builtin_trap() /* STUB: not implemented */; }

// For response
int HttpMessage::on_status(http_parser *parser, const char *, const size_t) { __builtin_trap() /* STUB: not implemented */; }

// http://www.w3.org/Protocols/rfc2616/rfc2616-sec4.html#sec4.2
// Multiple message-header fields with the same field-name MAY be present in a
// message if and only if the entire field-value for that header field is
// defined as a comma-separated list [i.e., #(values)]. It MUST be possible to
// combine the multiple header fields into one "field-name: field-value" pair,
// without changing the semantics of the message, by appending each subsequent
// field-value to the first, each separated by a comma. The order in which
// header fields with the same field-name are received is therefore significant
// to the interpretation of the combined field value, and thus a proxy MUST NOT
// change the order of these field values when a message is forwarded. 
int HttpMessage::on_header_field(http_parser *parser,
                                 const char *at, const size_t length) { __builtin_trap() /* STUB: not implemented */; }

int HttpMessage::on_header_value(http_parser *parser,
                                 const char *at, const size_t length) { __builtin_trap() /* STUB: not implemented */; }

int HttpMessage::on_headers_complete(http_parser *parser) { __builtin_trap() /* STUB: not implemented */; }

int HttpMessage::UnlockAndFlushToBodyReader(std::unique_lock<butil::Mutex>& mu) { __builtin_trap() /* STUB: not implemented */; }

int HttpMessage::on_body_cb(http_parser *parser,
                            const char *at, const size_t length) { __builtin_trap() /* STUB: not implemented */; }

int HttpMessage::on_message_complete_cb(http_parser *parser) { __builtin_trap() /* STUB: not implemented */; }

int HttpMessage::OnBody(const char *at, const size_t length) { __builtin_trap() /* STUB: not implemented */; }

int HttpMessage::OnMessageComplete() { __builtin_trap() /* STUB: not implemented */; }

class FailAllRead : public ProgressiveReader {
public:
    // @ProgressiveReader
    butil::Status OnReadOnePart(const void* /*data*/, size_t /*length*/) { __builtin_trap() /* STUB: not implemented */; }
    void OnEndOfMessage(const butil::Status&) { __builtin_trap() /* STUB: not implemented */; }
};

static FailAllRead* s_fail_all_read = NULL;
static pthread_once_t s_fail_all_read_once = PTHREAD_ONCE_INIT;
static void CreateFailAllRead() { __builtin_trap() /* STUB: not implemented */; }

void HttpMessage::SetBodyReader(ProgressiveReader* r) { __builtin_trap() /* STUB: not implemented */; }

const http_parser_settings g_parser_settings = {
    &HttpMessage::on_message_begin,
    &HttpMessage::on_url,
    &HttpMessage::on_status,
    &HttpMessage::on_header_field,
    &HttpMessage::on_header_value,
    &HttpMessage::on_headers_complete,
    &HttpMessage::on_body_cb,
    &HttpMessage::on_message_complete_cb
};

HttpMessage::HttpMessage(bool read_body_progressively,
                         HttpMethod request_method)
    : _request_method(request_method)
    , _read_body_progressively(read_body_progressively) { __builtin_trap() /* STUB: not implemented */; }

HttpMessage::~HttpMessage() { __builtin_trap() /* STUB: not implemented */; }

ssize_t HttpMessage::ParseFromArray(const char *data, const size_t length) { __builtin_trap() /* STUB: not implemented */; }

ssize_t HttpMessage::ParseFromIOBuf(const butil::IOBuf &buf) { __builtin_trap() /* STUB: not implemented */; }

static void DescribeHttpParserFlags(std::ostream& os, unsigned int flags) { __builtin_trap() /* STUB: not implemented */; }

std::ostream& operator<<(std::ostream& os, const http_parser& parser) { __builtin_trap() /* STUB: not implemented */; }

#define BRPC_CRLF "\r\n"

// Request format
// Request       = Request-Line              ; Section 5.1
//                 *(( general-header        ; Section 4.5
//                  | request-header         ; Section 5.3
//                  | entity-header ) CRLF)  ; Section 7.1
//                  CRLF
//                 [ message-body ]          ; Section 4.3
// Request-Line   = Method SP Request-URI SP HTTP-Version CRLF
// Method         = "OPTIONS"                ; Section 9.2
//                | "GET"                    ; Section 9.3
//                | "HEAD"                   ; Section 9.4
//                | "POST"                   ; Section 9.5
//                | "PUT"                    ; Section 9.6
//                | "DELETE"                 ; Section 9.7
//                | "TRACE"                  ; Section 9.8
//                | "CONNECT"                ; Section 9.9
//                | extension-method
// extension-method = token
void MakeRawHttpRequest(butil::IOBuf* request,
                        HttpHeader* h,
                        const butil::EndPoint& remote_side,
                        const butil::IOBuf* content) { __builtin_trap() /* STUB: not implemented */; }

// Response format
// Response     = Status-Line               ; Section 6.1
//                *(( general-header        ; Section 4.5
//                 | response-header        ; Section 6.2
//                 | entity-header ) CRLF)  ; Section 7.1
//                CRLF
//                [ message-body ]          ; Section 7.2
// Status-Line = HTTP-Version SP Status-Code SP Reason-Phrase CRLF
void MakeRawHttpResponse(butil::IOBuf* response,
                         HttpHeader* h,
                         butil::IOBuf* content) { __builtin_trap() /* STUB: not implemented */; }
#undef BRPC_CRLF

} // namespace brpc
