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

// Date: Tue Jul 28 18:15:57 CST 2015

#ifndef  BVAR_DETAIL_SERIES_H
#define  BVAR_DETAIL_SERIES_H

#include <math.h>                       // round
#include <ostream>
#include "butil/scoped_lock.h"           // BAIDU_SCOPED_LOCK
#include "butil/type_traits.h"
#include "bvar/vector.h"
#include "bvar/detail/call_op_returning_void.h"
#include "butil/string_splitter.h"

namespace bvar {
namespace detail {

template <typename T, typename Op, typename Enabler = void>
struct DivideOnAddition {
    static void inplace_divide(T& /*obj*/, const Op&, int /*number*/) { __builtin_trap() /* STUB: not implemented */; }
};

template <typename T, typename Op>
struct ProbablyAddtition {
    ProbablyAddtition(const Op& op) { __builtin_trap() /* STUB: not implemented */; }
    operator bool() const { __builtin_trap() /* STUB: not implemented */; }
private:
    bool _ok;
};

template <typename T, typename Op>
struct DivideOnAddition<T, Op, typename butil::enable_if<
                                   butil::is_integral<T>::value>::type> {
    static void inplace_divide(T& obj, const Op& op, int number) { __builtin_trap() /* STUB: not implemented */; }
};

template <typename T, typename Op>
struct DivideOnAddition<T, Op, typename butil::enable_if<
                                   butil::is_floating_point<T>::value>::type> {
    static void inplace_divide(T& obj, const Op& op, int number) { __builtin_trap() /* STUB: not implemented */; }
};

template <typename T, size_t N, typename Op>
struct DivideOnAddition<Vector<T,N>, Op, typename butil::enable_if<
                                             butil::is_integral<T>::value>::type> {
    static void inplace_divide(Vector<T, N>& obj, const Op& op, int number) { __builtin_trap() /* STUB: not implemented */; }
};

template <typename T, size_t N, typename Op>
struct DivideOnAddition<Vector<T,N>, Op, typename butil::enable_if<
                                   butil::is_floating_point<T>::value>::type> {
    static void inplace_divide(Vector<T,N>& obj, const Op& op, int number) { __builtin_trap() /* STUB: not implemented */; }
};

template <typename T, typename Op>
class SeriesBase {
public:
    explicit SeriesBase(const Op& op)
        : _op(op)
        , _nsecond(0)
        , _nminute(0)
        , _nhour(0)
        , _nday(0) { __builtin_trap() /* STUB: not implemented */; }
    ~SeriesBase() { __builtin_trap() /* STUB: not implemented */; }

    void append(const T& value) { __builtin_trap() /* STUB: not implemented */; }

private:
    void append_second(const T& value, const Op& op);
    void append_minute(const T& value, const Op& op);
    void append_hour(const T& value, const Op& op);
    void append_day(const T& value);

    struct Data {
    public:
        Data() { __builtin_trap() /* STUB: not implemented */; }
        
        T& second(int index) { __builtin_trap() /* STUB: not implemented */; }
        const T& second(int index) const { __builtin_trap() /* STUB: not implemented */; }

        T& minute(int index) { __builtin_trap() /* STUB: not implemented */; }
        const T& minute(int index) const { __builtin_trap() /* STUB: not implemented */; }

        T& hour(int index) { __builtin_trap() /* STUB: not implemented */; }
        const T& hour(int index) const { __builtin_trap() /* STUB: not implemented */; }

        T& day(int index) { __builtin_trap() /* STUB: not implemented */; }
        const T& day(int index) const { __builtin_trap() /* STUB: not implemented */; }
    private:
        T _array[60 + 60 + 24 + 30];
    };

protected:
    Op _op;
    mutable pthread_mutex_t _mutex;
    char _nsecond;
    char _nminute;
    char _nhour;
    char _nday;
    Data _data;
};

template <typename T, typename Op>
void SeriesBase<T, Op>::append_second(const T& value, const Op& op) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename Op>
void SeriesBase<T, Op>::append_minute(const T& value, const Op& op) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename Op>
void SeriesBase<T, Op>::append_hour(const T& value, const Op& op) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename Op>
void SeriesBase<T, Op>::append_day(const T& value) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename Op>
class Series : public SeriesBase<T, Op> {
    typedef SeriesBase<T, Op> Base;
public:
    explicit Series(const Op& op) : Base(op) { __builtin_trap() /* STUB: not implemented */; }
    void describe(std::ostream& os, const std::string* vector_names) const;
};

template <typename T, size_t N, typename Op>
class Series<Vector<T,N>, Op> : public SeriesBase<Vector<T,N>, Op> {
    typedef SeriesBase<Vector<T,N>, Op> Base;
public:
    explicit Series(const Op& op) : Base(op) { __builtin_trap() /* STUB: not implemented */; }
    void describe(std::ostream& os, const std::string* vector_names) const;
};

template <typename T, typename Op>
void Series<T, Op>::describe(std::ostream& os,
                             const std::string* vector_names) const { __builtin_trap() /* STUB: not implemented */; }

template <typename T, size_t N, typename Op>
void Series<Vector<T,N>, Op>::describe(std::ostream& os,
                                       const std::string* vector_names) const { __builtin_trap() /* STUB: not implemented */; }

}  // namespace detail
}  // namespace bvar

#endif  // BVAR_DETAIL_SERIES_H
