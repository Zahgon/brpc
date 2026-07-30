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

// Date: Wed Jul 29 23:25:43 CST 2015

#ifndef  BVAR_WINDOW_H
#define  BVAR_WINDOW_H

#include <limits>                                 // std::numeric_limits
#include <math.h>                                 // round
#include <gflags/gflags_declare.h>
#include "butil/logging.h"                         // LOG
#include "bvar/detail/sampler.h"
#include "bvar/detail/series.h"
#include "bvar/variable.h"

namespace bvar {

DECLARE_int32(bvar_dump_interval);

enum SeriesFrequency {
    SERIES_IN_WINDOW = 0,
    SERIES_IN_SECOND = 1
};

namespace detail {
// Just for constructor reusing of Window<>
template <typename R, SeriesFrequency series_freq>
class WindowBase : public Variable {
public:
    typedef typename R::value_type value_type;
    typedef typename R::sampler_type sampler_type;

    class SeriesSampler : public detail::Sampler {
    public:
        struct Op {
            explicit Op(R* var) : _var(var) { __builtin_trap() /* STUB: not implemented */; }
            void operator()(value_type& v1, const value_type& v2) const { __builtin_trap() /* STUB: not implemented */; }
        private:
            R* _var;
        };
        SeriesSampler(WindowBase* owner, R* var)
            : _owner(owner), _series(Op(var)) { __builtin_trap() /* STUB: not implemented */; }
        ~SeriesSampler() { __builtin_trap() /* STUB: not implemented */; }
        void take_sample() override { __builtin_trap() /* STUB: not implemented */; }
        void describe(std::ostream& os) { __builtin_trap() /* STUB: not implemented */; }
    private:
        WindowBase* _owner;
        detail::Series<value_type, Op> _series;
    };
    
    WindowBase(R* var, time_t window_size)
        : _var(var)
        , _window_size(window_size > 0 ? window_size : FLAGS_bvar_dump_interval)
        , _sampler(var->get_sampler())
        , _series_sampler(nullptr) { __builtin_trap() /* STUB: not implemented */; }
    
    ~WindowBase() { __builtin_trap() /* STUB: not implemented */; }

    bool get_span(time_t window_size, detail::Sample<value_type>* result) const { __builtin_trap() /* STUB: not implemented */; }

    bool get_span(detail::Sample<value_type>* result) const { __builtin_trap() /* STUB: not implemented */; }

    virtual value_type get_value(time_t window_size) const { __builtin_trap() /* STUB: not implemented */; }

    value_type get_value() const { __builtin_trap() /* STUB: not implemented */; }
    
    void describe(std::ostream& os, bool quote_string) const override { __builtin_trap() /* STUB: not implemented */; }
    
#ifdef BAIDU_INTERNAL
    void get_value(boost::any* value) const override { __builtin_trap() /* STUB: not implemented */; }
#endif

    time_t window_size() const { __builtin_trap() /* STUB: not implemented */; }

    int describe_series(std::ostream& os, const SeriesOptions& options) const override { __builtin_trap() /* STUB: not implemented */; }

    void get_samples(std::vector<value_type> *samples) const { __builtin_trap() /* STUB: not implemented */; }

protected:
    int expose_impl(const butil::StringPiece& prefix,
                    const butil::StringPiece& name,
                    DisplayFilter display_filter) override { __builtin_trap() /* STUB: not implemented */; }

    R* _var;
    time_t _window_size;
    sampler_type* _sampler;
    SeriesSampler* _series_sampler;
};

}  // namespace detail

// Get data within a time window.
// The time unit is 1 second fixed.
// Window relies on other bvar which should be constructed before this window
// and destructs after this window.

// R must:
// - have get_sampler() (not require thread-safe)
// - defined value_type and sampler_type
template <typename R, SeriesFrequency series_freq = SERIES_IN_WINDOW>
class Window : public detail::WindowBase<R, series_freq> {
    typedef detail::WindowBase<R, series_freq> Base;
    typedef typename R::value_type value_type;
    typedef typename R::sampler_type sampler_type;
public:
    // Different from PerSecond, we require window_size here because get_value
    // of Window is largely affected by window_size while PerSecond is not.
    Window(R* var, time_t window_size) : Base(var, window_size) { __builtin_trap() /* STUB: not implemented */; }
    Window(const butil::StringPiece& name, R* var, time_t window_size)
        : Base(var, window_size) { __builtin_trap() /* STUB: not implemented */; }
    Window(const butil::StringPiece& prefix,
           const butil::StringPiece& name, R* var, time_t window_size)
        : Base(var, window_size) { __builtin_trap() /* STUB: not implemented */; }
};

// Get data per second within a time window.
// The only difference between PerSecond and Window is that PerSecond divides
// the data by time duration.
template <typename R>
class PerSecond : public detail::WindowBase<R, SERIES_IN_SECOND> {
    typedef detail::WindowBase<R, SERIES_IN_SECOND> Base;
    typedef typename R::value_type value_type;
    typedef typename R::sampler_type sampler_type;
public:
    // If window_size is non-positive or absent, use FLAGS_bvar_dump_interval.
    PerSecond(R* var) : Base(var, -1) { __builtin_trap() /* STUB: not implemented */; }
    PerSecond(R* var, time_t window_size) : Base(var, window_size) { __builtin_trap() /* STUB: not implemented */; }
    PerSecond(const butil::StringPiece& name, R* var) : Base(var, -1) { __builtin_trap() /* STUB: not implemented */; }
    PerSecond(const butil::StringPiece& name, R* var, time_t window_size)
        : Base(var, window_size) { __builtin_trap() /* STUB: not implemented */; }
    PerSecond(const butil::StringPiece& prefix,
              const butil::StringPiece& name, R* var)
        : Base(var, -1) { __builtin_trap() /* STUB: not implemented */; }
    PerSecond(const butil::StringPiece& prefix,
              const butil::StringPiece& name, R* var, time_t window_size)
        : Base(var, window_size) { __builtin_trap() /* STUB: not implemented */; }

    value_type get_value(time_t window_size) const override { __builtin_trap() /* STUB: not implemented */; }

    value_type get_value() const { __builtin_trap() /* STUB: not implemented */; }
};

namespace adapter {

template <typename R>
class WindowExType {
public:
    typedef R var_type;
    typedef bvar::Window<var_type > window_type;
    typedef typename R::value_type value_type;
    struct WindowExVar {
        WindowExVar(time_t window_size) : window(&var, window_size) { __builtin_trap() /* STUB: not implemented */; }
        var_type var;
        window_type window;
    };
};

template <typename R>
class PerSecondExType {
public:
    typedef R var_type;
    typedef bvar::PerSecond<var_type > window_type;
    typedef typename R::value_type value_type;
    struct WindowExVar {
        WindowExVar(time_t window_size) : window(&var, window_size) { __builtin_trap() /* STUB: not implemented */; }
        var_type var;
        window_type window;
    };
};

template <typename R, typename WindowType>
class WindowExAdapter : public Variable{
public:
    typedef typename R::value_type value_type;
    typedef typename WindowType::WindowExVar WindowExVar;

    WindowExAdapter(time_t window_size)
        : _window_size(window_size > 0 ? window_size : FLAGS_bvar_dump_interval)
        , _window_ex_var(_window_size) { __builtin_trap() /* STUB: not implemented */; }

    value_type get_value() const { __builtin_trap() /* STUB: not implemented */; }

    template <typename ANT_TYPE>
    WindowExAdapter& operator<<(ANT_TYPE value) { __builtin_trap() /* STUB: not implemented */; }

    // Implement Variable::describe()
    void describe(std::ostream& os, bool quote_string) const { __builtin_trap() /* STUB: not implemented */; }

    virtual ~WindowExAdapter() { __builtin_trap() /* STUB: not implemented */; }

private:
    time_t      _window_size;
    WindowExVar _window_ex_var;
};

}  // namespace adapter

// Get data within a time window.
// The time unit is 1 second fixed.
// Window not relies on other bvar.

// R must:
// - window_size must be a constant
template <typename R, time_t window_size = 0>
class WindowEx : public adapter::WindowExAdapter<R, adapter::WindowExType<R> > {
public:
    typedef adapter::WindowExAdapter<R, adapter::WindowExType<R> > Base;

    WindowEx() : Base(window_size) { __builtin_trap() /* STUB: not implemented */; }

    WindowEx(const butil::StringPiece& name) : Base(window_size) { __builtin_trap() /* STUB: not implemented */; }

    WindowEx(const butil::StringPiece& prefix,
             const butil::StringPiece& name)
        : Base(window_size) { __builtin_trap() /* STUB: not implemented */; }
};

// Get data per second within a time window.
// The only difference between PerSecondEx and WindowEx is that PerSecondEx divides
// the data by time duration.

// R must:
// - window_size must be a constant
template <typename R, time_t window_size = 0>
class PerSecondEx : public adapter::WindowExAdapter<R, adapter::PerSecondExType<R> > {
public:
    typedef adapter::WindowExAdapter<R, adapter::PerSecondExType<R> > Base;

    PerSecondEx() : Base(window_size) { __builtin_trap() /* STUB: not implemented */; }

    PerSecondEx(const butil::StringPiece& name) : Base(window_size) { __builtin_trap() /* STUB: not implemented */; }

    PerSecondEx(const butil::StringPiece& prefix,
                const butil::StringPiece& name)
        : Base(window_size) { __builtin_trap() /* STUB: not implemented */; }
};

}  // namespace bvar

#endif  //BVAR_WINDOW_H
