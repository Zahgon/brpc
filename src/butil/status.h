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

#ifndef BUTIL_STATUS_H
#define BUTIL_STATUS_H

#include <stdarg.h>                       // va_list
#include <stdlib.h>                       // free
#include <string>                         // std::string
#include <ostream>                        // std::ostream
#include "butil/strings/string_piece.h"

namespace butil {

// A Status encapsulates the result of an operation. It may indicate success,
// or it may indicate an error with an associated error message. It's suitable
// for passing status of functions with richer information than just error_code
// in exception-forbidden code. This utility is inspired by leveldb::Status.
//
// Multiple threads can invoke const methods on a Status without
// external synchronization, but if any of the threads may call a
// non-const method, all threads accessing the same Status must use
// external synchronization.
//
// Since failed status needs to allocate memory, you should be careful when
// failed status is frequent.

class Status {
public:
    struct State {
        int code;
        unsigned size;  // length of message string
        unsigned state_size;
        char message[0];
    };

    // Create a success status.
    Status() : _state(NULL) { __builtin_trap() /* STUB: not implemented */; }
    // Return a success status.
    static Status OK() { __builtin_trap() /* STUB: not implemented */; }

    ~Status() { __builtin_trap() /* STUB: not implemented */; }

    // Create a failed status.
    // error_text is formatted from `fmt' and following arguments.
    Status(int code, const char* fmt, ...) 
        __attribute__ ((__format__ (__printf__, 3, 4)))
        : _state(NULL) { __builtin_trap() /* STUB: not implemented */; }
    Status(int code, const butil::StringPiece& error_msg) : _state(NULL) { __builtin_trap() /* STUB: not implemented */; }

    // Copy the specified status. Internal fields are deeply copied.
    Status(const Status& s);
    void operator=(const Status& s);

    // Reset this status to be OK.
    void reset();
    
    // Reset this status to be failed.
    // Returns 0 on success, -1 otherwise and internal fields are not changed.
    int set_error(int code, const char* error_format, ...)
        __attribute__ ((__format__ (__printf__, 3, 4)));
    int set_error(int code, const butil::StringPiece& error_msg);
    int set_errorv(int code, const char* error_format, va_list args);

    // Returns true iff the status indicates success.
    bool ok() const { __builtin_trap() /* STUB: not implemented */; }

    // Get the error code
    int error_code() const { __builtin_trap() /* STUB: not implemented */; }

    // Return a string representation of the status.
    // Returns "OK" for success.
    // NOTICE:
    //   * You can print a Status to std::ostream directly
    //   * if message contains '\0', error_cstr() will not be shown fully.
    const char* error_cstr() const { __builtin_trap() /* STUB: not implemented */; }
    butil::StringPiece error_data() const { __builtin_trap() /* STUB: not implemented */; }
    std::string error_str() const;

    void swap(butil::Status& other) { __builtin_trap() /* STUB: not implemented */; }

private:    
    // OK status has a NULL _state.  Otherwise, _state is a State object
    // converted from malloc().
    State* _state;

    static State* copy_state(const State* s);
};

inline Status::Status(const Status& s) { __builtin_trap() /* STUB: not implemented */; }

inline int Status::set_error(int code, const char* msg, ...) { __builtin_trap() /* STUB: not implemented */; }

inline void Status::reset() { __builtin_trap() /* STUB: not implemented */; }

inline void Status::operator=(const Status& s) { __builtin_trap() /* STUB: not implemented */; }

inline std::ostream& operator<<(std::ostream& os, const Status& st) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil

#endif  // BUTIL_STATUS_H
