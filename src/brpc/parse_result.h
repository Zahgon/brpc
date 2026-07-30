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


#ifndef BRPC_PARSE_RESULT_H
#define BRPC_PARSE_RESULT_H

#include <stddef.h>

namespace brpc {

enum ParseError {
    PARSE_OK = 0,
    PARSE_ERROR_TRY_OTHERS,
    PARSE_ERROR_NOT_ENOUGH_DATA,
    PARSE_ERROR_TOO_BIG_DATA,
    PARSE_ERROR_NO_RESOURCE,
    PARSE_ERROR_ABSOLUTELY_WRONG,
};

inline const char* ParseErrorToString(ParseError e) { __builtin_trap() /* STUB: not implemented */; }

class InputMessageBase;

// A specialized Maybe<> type to represent a parsing result.
class ParseResult {
public:
    // Create a failed parsing result.
    explicit ParseResult(ParseError err)
        : _msg(NULL), _err(err), _user_desc(NULL) { __builtin_trap() /* STUB: not implemented */; }
    // The `user_desc' must be string constant or always valid.
    explicit ParseResult(ParseError err, const char* user_desc)
        : _msg(NULL), _err(err), _user_desc(user_desc) { __builtin_trap() /* STUB: not implemented */; }
    // Create a successful parsing result.
    explicit ParseResult(InputMessageBase* msg)
        : _msg(msg), _err(PARSE_OK), _user_desc(NULL) { __builtin_trap() /* STUB: not implemented */; }
    
    // Return PARSE_OK when the result is successful.
    ParseError error() const { __builtin_trap() /* STUB: not implemented */; }
    const char* error_str() const
    { __builtin_trap() /* STUB: not implemented */; }
    bool is_ok() const { __builtin_trap() /* STUB: not implemented */; }

    // definitely NULL when result is failed.
    InputMessageBase* message() const { __builtin_trap() /* STUB: not implemented */; }
 
private:
    InputMessageBase* _msg;
    ParseError _err;
    const char* _user_desc;
};

// Wrap ParseError/message into ParseResult.
// You can also call ctor of ParseError directly.
inline ParseResult MakeParseError(ParseError err) { __builtin_trap() /* STUB: not implemented */; }
// The `user_desc' must be string constant or always valid.
inline ParseResult MakeParseError(ParseError err, const char* user_desc) { __builtin_trap() /* STUB: not implemented */; }
inline ParseResult MakeMessage(InputMessageBase* msg) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc


#endif  // BRPC_PARSE_RESULT_H
