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

// Date 2014/09/22 11:57:43

#ifndef  BVAR_STATUS_H
#define  BVAR_STATUS_H

#include <string>                       // std::string
#include "butil/atomicops.h"
#include "butil/type_traits.h"
#include "butil/string_printf.h"
#include "butil/synchronization/lock.h"
#include "bvar/detail/is_atomical.h"
#include "bvar/variable.h"
#include "bvar/reducer.h"

namespace bvar {

// Display a rarely or periodically updated value.
// Usage:
//   bvar::Status<int> foo_count1(17);
//   foo_count1.expose("my_value");
//
//   bvar::Status<int> foo_count2;
//   foo_count2.set_value(17);
//   
//   bvar::Status<int> foo_count3("my_value", 17);
template <typename T, typename Enabler = void>
class Status : public Variable {
public:
    Status() { __builtin_trap() /* STUB: not implemented */; }
    Status(const T& value) : _value(value) { __builtin_trap() /* STUB: not implemented */; }
    Status(const butil::StringPiece& name, const T& value) : _value(value) { __builtin_trap() /* STUB: not implemented */; }
    Status(const butil::StringPiece& prefix,
           const butil::StringPiece& name, const T& value) : _value(value) { __builtin_trap() /* STUB: not implemented */; }
    // Calling hide() manually is a MUST required by Variable.
    ~Status() { __builtin_trap() /* STUB: not implemented */; }

    void describe(std::ostream& os, bool /*quote_string*/) const override { __builtin_trap() /* STUB: not implemented */; }
    
#ifdef BAIDU_INTERNAL
    void get_value(boost::any* value) const override { __builtin_trap() /* STUB: not implemented */; }
#endif

    T get_value() const { __builtin_trap() /* STUB: not implemented */; }

    void set_value(const T& value) { __builtin_trap() /* STUB: not implemented */; }

private:
    T _value;
    // We use lock rather than butil::atomic for generic values because
    // butil::atomic requires the type to be memcpy-able (POD basically)
    mutable butil::Lock _lock;
};

template <typename T>
class Status<T, typename butil::enable_if<detail::is_atomical<T>::value>::type>
    : public Variable {
public:
    struct PlaceHolderOp {
        void operator()(T&, const T&) const { __builtin_trap() /* STUB: not implemented */; }
    };
    class SeriesSampler : public detail::Sampler {
    public:
        typedef typename butil::conditional<
        true, detail::AddTo<T>, PlaceHolderOp>::type Op;
        explicit SeriesSampler(Status* owner)
            : _owner(owner), _series(Op()) { __builtin_trap() /* STUB: not implemented */; }
        void take_sample() { __builtin_trap() /* STUB: not implemented */; }
        void describe(std::ostream& os) { __builtin_trap() /* STUB: not implemented */; }
    private:
        Status* _owner;
        detail::Series<T, Op> _series;
    };

public:
    Status() : _series_sampler(nullptr) { __builtin_trap() /* STUB: not implemented */; }
    Status(const T& value) : _value(value), _series_sampler(nullptr) { __builtin_trap() /* STUB: not implemented */; }
    Status(const butil::StringPiece& name, const T& value)
        : _value(value), _series_sampler(nullptr) { __builtin_trap() /* STUB: not implemented */; }
    Status(const butil::StringPiece& prefix,
           const butil::StringPiece& name, const T& value)
        : _value(value), _series_sampler(nullptr) { __builtin_trap() /* STUB: not implemented */; }
    ~Status() { __builtin_trap() /* STUB: not implemented */; }

    void describe(std::ostream& os, bool /*quote_string*/) const override { __builtin_trap() /* STUB: not implemented */; }
    
#ifdef BAIDU_INTERNAL
    void get_value(boost::any* value) const override { __builtin_trap() /* STUB: not implemented */; }
#endif
    
    T get_value() const { __builtin_trap() /* STUB: not implemented */; }
    
    void set_value(const T& value) { __builtin_trap() /* STUB: not implemented */; }

    int describe_series(std::ostream& os, const SeriesOptions& options) const override { __builtin_trap() /* STUB: not implemented */; }

protected:
    int expose_impl(const butil::StringPiece& prefix,
                    const butil::StringPiece& name,
                    DisplayFilter display_filter) override { __builtin_trap() /* STUB: not implemented */; }

private:
    butil::atomic<T> _value;
    SeriesSampler* _series_sampler;
};

// Specialize for std::string, adding a printf-style set_value().
template <>
class Status<std::string, void> : public Variable {
public:
    Status() { __builtin_trap() /* STUB: not implemented */; }
    Status(const butil::StringPiece& name, const char* fmt, ...) { __builtin_trap() /* STUB: not implemented */; }
    Status(const butil::StringPiece& prefix,
           const butil::StringPiece& name, const char* fmt, ...) { __builtin_trap() /* STUB: not implemented */; }

    ~Status() { __builtin_trap() /* STUB: not implemented */; }

    void describe(std::ostream& os, bool quote_string) const override { __builtin_trap() /* STUB: not implemented */; }

    std::string get_value() const { __builtin_trap() /* STUB: not implemented */; }

#ifdef BAIDU_INTERNAL
    void get_value(boost::any* value) const override { __builtin_trap() /* STUB: not implemented */; }
#endif
    
    void set_value(const char* fmt, ...) { __builtin_trap() /* STUB: not implemented */; }

    void set_value(const std::string& s) { __builtin_trap() /* STUB: not implemented */; }

private:
    std::string _value;
    mutable butil::Lock _lock;
};

}  // namespace bvar

#endif  //BVAR_STATUS_H
