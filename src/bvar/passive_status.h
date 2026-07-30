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

#ifndef  BVAR_PASSIVE_STATUS_H
#define  BVAR_PASSIVE_STATUS_H

#include "bvar/variable.h"
#include "bvar/reducer.h"

namespace bvar {

// Display a updated-by-need value. This is done by passing in an user callback
// which is called to produce the value.
// Example:
//   int print_number(void* arg) {
//      ...
//      return 5;
//   }
//
//   // number1 : 5
//   bvar::PassiveStatus<int> status1("number1", print_number, arg);
//
//   // foo_number2 : 5
//   bvar::PassiveStatus<int> status2("Foo", "number2", print_number, arg);
template <typename Tp>
class PassiveStatus : public Variable {
public:
    typedef Tp value_type;
    typedef detail::ReducerSampler<PassiveStatus, Tp, detail::AddTo<Tp>,
                                   detail::MinusFrom<Tp> > sampler_type;
    struct PlaceHolderOp {
        void operator()(Tp&, const Tp&) const { __builtin_trap() /* STUB: not implemented */; }
    };
    static const bool ADDITIVE = (butil::is_integral<Tp>::value ||
                                  butil::is_floating_point<Tp>::value ||
                                  is_vector<Tp>::value);
    class SeriesSampler : public detail::Sampler {
    public:
        typedef typename butil::conditional<
        ADDITIVE, detail::AddTo<Tp>, PlaceHolderOp>::type Op;
        explicit SeriesSampler(PassiveStatus* owner)
            : _owner(owner), _vector_names(nullptr), _series(Op()) { __builtin_trap() /* STUB: not implemented */; }
        ~SeriesSampler() { __builtin_trap() /* STUB: not implemented */; }
        void take_sample() override { __builtin_trap() /* STUB: not implemented */; }
        void describe(std::ostream& os) { __builtin_trap() /* STUB: not implemented */; }
        void set_vector_names(const std::string& names) { __builtin_trap() /* STUB: not implemented */; }
    private:
        PassiveStatus* _owner;
        std::string* _vector_names;
        detail::Series<Tp, Op> _series;
    };

public:
    // NOTE: You must be very careful about lifetime of `arg' which should be
    // valid during lifetime of PassiveStatus.
    PassiveStatus(const butil::StringPiece& name,
                  Tp (*getfn)(void*), void* arg)
        : _getfn(getfn)
        , _arg(arg)
        , _sampler(nullptr)
        , _series_sampler(nullptr) { __builtin_trap() /* STUB: not implemented */; }
    
    PassiveStatus(const butil::StringPiece& prefix,
                  const butil::StringPiece& name,
                  Tp (*getfn)(void*), void* arg)
        : _getfn(getfn)
        , _arg(arg)
        , _sampler(nullptr)
        , _series_sampler(nullptr) { __builtin_trap() /* STUB: not implemented */; }
    
    PassiveStatus(Tp (*getfn)(void*), void* arg) 
        : _getfn(getfn)
        , _arg(arg)
        , _sampler(nullptr)
        , _series_sampler(nullptr) { __builtin_trap() /* STUB: not implemented */; }

    ~PassiveStatus() { __builtin_trap() /* STUB: not implemented */; }
    
    int set_vector_names(const std::string& names) { __builtin_trap() /* STUB: not implemented */; }

    void describe(std::ostream& os, bool /*quote_string*/) const override { __builtin_trap() /* STUB: not implemented */; }

#ifdef BAIDU_INTERNAL
    void get_value(boost::any* value) const override { __builtin_trap() /* STUB: not implemented */; }
#endif
    
    Tp get_value() const { __builtin_trap() /* STUB: not implemented */; }
    
    sampler_type* get_sampler() { __builtin_trap() /* STUB: not implemented */; }

    detail::AddTo<Tp> op() const { __builtin_trap() /* STUB: not implemented */; }
    detail::MinusFrom<Tp> inv_op() const { __builtin_trap() /* STUB: not implemented */; }

    int describe_series(std::ostream& os, const SeriesOptions& options) const override { __builtin_trap() /* STUB: not implemented */; }

    Tp reset() { __builtin_trap() /* STUB: not implemented */; }

protected:
    int expose_impl(const butil::StringPiece& prefix,
                    const butil::StringPiece& name,
                    DisplayFilter display_filter) override { __builtin_trap() /* STUB: not implemented */; }

private:
    Tp (*_getfn)(void*);
    void* _arg;
    sampler_type* _sampler;
    SeriesSampler* _series_sampler;
};

// ccover g++ may complain about ADDITIVE is undefined unless it's 
// explicitly declared here.
template <typename Tp> const bool PassiveStatus<Tp>::ADDITIVE;

// Specialize std::string for using std::ostream& as a more friendly
// interface for user's callback.
template <>
class PassiveStatus<std::string> : public Variable {
public:
    // NOTE: You must be very careful about lifetime of `arg' which should be
    // valid during lifetime of PassiveStatus.
    PassiveStatus(const butil::StringPiece& name,
                  void (*print)(std::ostream&, void*), void* arg)
        : _print(print), _arg(arg) { __builtin_trap() /* STUB: not implemented */; }

    PassiveStatus(const butil::StringPiece& prefix,
                  const butil::StringPiece& name,
                  void (*print)(std::ostream&, void*), void* arg)
        : _print(print), _arg(arg) { __builtin_trap() /* STUB: not implemented */; }

    PassiveStatus(void (*print)(std::ostream&, void*), void* arg) 
        : _print(print), _arg(arg) { __builtin_trap() /* STUB: not implemented */; }

    ~PassiveStatus() { __builtin_trap() /* STUB: not implemented */; }

    void describe(std::ostream& os, bool quote_string) const override { __builtin_trap() /* STUB: not implemented */; }

private:
    void (*_print)(std::ostream&, void*);
    void* _arg;
};

template <typename Tp>
class BasicPassiveStatus : public PassiveStatus<Tp> {
public:
    BasicPassiveStatus(const butil::StringPiece& name,
                       Tp (*getfn)(void*), void* arg)
        : PassiveStatus<Tp>(name, getfn, arg) { __builtin_trap() /* STUB: not implemented */; }
    
    BasicPassiveStatus(const butil::StringPiece& prefix,
                       const butil::StringPiece& name,
                       Tp (*getfn)(void*), void* arg)
        : PassiveStatus<Tp>(prefix, name, getfn, arg) { __builtin_trap() /* STUB: not implemented */; }

    BasicPassiveStatus(Tp (*getfn)(void*), void* arg)
        : PassiveStatus<Tp>(getfn, arg) { __builtin_trap() /* STUB: not implemented */; }
};

template <>
class BasicPassiveStatus<std::string> : public PassiveStatus<std::string> {
public:
    BasicPassiveStatus(const butil::StringPiece& name,
                       void (*print)(std::ostream&, void*), void* arg)
        : PassiveStatus<std::string>(name, print, arg) { __builtin_trap() /* STUB: not implemented */; }
    
    BasicPassiveStatus(const butil::StringPiece& prefix,
                       const butil::StringPiece& name,
                       void (*print)(std::ostream&, void*), void* arg)
        : PassiveStatus<std::string>(prefix, name, print, arg) { __builtin_trap() /* STUB: not implemented */; }

    BasicPassiveStatus(void (*print)(std::ostream&, void*), void* arg)
        : PassiveStatus<std::string>(print, arg) { __builtin_trap() /* STUB: not implemented */; }
};


}  // namespace bvar

#endif  //BVAR_PASSIVE_STATUS_H
