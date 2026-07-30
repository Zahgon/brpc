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

// Date: Thu Nov 22 13:57:56 CST 2012

#include <inttypes.h>
#include "butil/iobuf.h"
#include "butil/binary_printer.h"

namespace butil {

static char s_binary_char_map[] = {
    '0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
    'A', 'B', 'C', 'D', 'E', 'F'
};

template <typename Appender>
class BinaryCharPrinter {
public:
    static const size_t BUF_SIZE = 127;
    explicit BinaryCharPrinter(Appender* a) : _n(0), _appender(a) { __builtin_trap() /* STUB: not implemented */; }
    ~BinaryCharPrinter() { __builtin_trap() /* STUB: not implemented */; }
    void PushChar(unsigned char c);
    void Flush();
private:
    uint32_t _n;
    Appender* _appender;
    char _buf[BUF_SIZE];
};

template <typename Appender>
void BinaryCharPrinter<Appender>::Flush() { __builtin_trap() /* STUB: not implemented */; }

template <typename Appender>
void BinaryCharPrinter<Appender>::PushChar(unsigned char c) { __builtin_trap() /* STUB: not implemented */; }

class OStreamAppender {
public:
    OStreamAppender(std::ostream& os) : _os(&os) { __builtin_trap() /* STUB: not implemented */; }
    void Append(const char* b, size_t n) { __builtin_trap() /* STUB: not implemented */; }
private:
    std::ostream* _os;
};

class StringAppender {
public:
    StringAppender(std::string* str) : _str(str) { __builtin_trap() /* STUB: not implemented */; }
    void Append(const char* b, size_t n) { __builtin_trap() /* STUB: not implemented */; }
private:
    std::string* _str;
};

template <typename Appender>
static void PrintIOBuf(Appender* appender, const IOBuf& b, size_t max_length) { __builtin_trap() /* STUB: not implemented */; }

template <typename Appender>
static void PrintString(Appender* appender, const StringPiece& s, size_t max_length) { __builtin_trap() /* STUB: not implemented */; }

void ToPrintable::Print(std::ostream& os) const { __builtin_trap() /* STUB: not implemented */; }

std::string ToPrintableString(const IOBuf& data, size_t max_length) { __builtin_trap() /* STUB: not implemented */; }

std::string ToPrintableString(const StringPiece& data, size_t max_length) { __builtin_trap() /* STUB: not implemented */; }

std::string ToPrintableString(const void* data, size_t n, size_t max_length) { __builtin_trap() /* STUB: not implemented */; }

} // namespace butil
