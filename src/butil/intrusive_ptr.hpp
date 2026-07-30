#ifndef BUTIL_INTRUSIVE_PTR_HPP
#define BUTIL_INTRUSIVE_PTR_HPP

//  Copyright (c) 2001, 2002 Peter Dimov
//
// Distributed under the Boost Software License, Version 1.0. (See
// accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
//  See http://www.boost.org/libs/smart_ptr/intrusive_ptr.html for documentation.
//
//  intrusive_ptr
//
//  A smart pointer that uses intrusive reference counting.
//
//  Relies on unqualified calls to
//  
//      void intrusive_ptr_add_ref(T * p);
//      void intrusive_ptr_release(T * p);
//
//          (p != 0)
//
//  The object is responsible for destroying itself.

#include <functional>
#include <cstddef>
#include <ostream>
#include "butil/build_config.h"
#include "butil/containers/hash_tables.h"

namespace butil {

namespace detail {

// NOTE: sp_convertible is different from butil::is_convertible
// (in butil/type_traits.h) that it converts pointers only. Using
// butil::is_convertible results in ctor/dtor issues.
template< class Y, class T > struct sp_convertible {
    typedef char (&yes) [1];
    typedef char (&no)  [2];

    static yes f( T* );
    static no  f( ... );

    enum _vt { value = sizeof((f)(static_cast<Y*>(0))) == sizeof(yes) };
};
template< class Y, class T > struct sp_convertible<Y, T[]> {
    enum _vt { value = false };
};
template< class Y, class T > struct sp_convertible<Y[], T[]> {
    enum _vt { value = sp_convertible<Y[1], T[1]>::value };
};
template<class Y, std::size_t N, class T> struct sp_convertible<Y[N], T[]> {
    enum _vt { value = sp_convertible<Y[1], T[1]>::value };
};

struct sp_empty {};
template< bool > struct sp_enable_if_convertible_impl;
template<> struct sp_enable_if_convertible_impl<true> { typedef sp_empty type; };
template<> struct sp_enable_if_convertible_impl<false> {};
template< class Y, class T > struct sp_enable_if_convertible
    : public sp_enable_if_convertible_impl<sp_convertible<Y, T>::value> {};

} // namespace detail

template<class T> class intrusive_ptr {
private:
    typedef intrusive_ptr this_type;
public:
    typedef T element_type;
    intrusive_ptr() BAIDU_NOEXCEPT : px(0) { __builtin_trap() /* STUB: not implemented */; }

    intrusive_ptr(T * p, bool add_ref = true): px(p) { __builtin_trap() /* STUB: not implemented */; }

    template<class U>
    intrusive_ptr(const intrusive_ptr<U>& rhs,
                  typename detail::sp_enable_if_convertible<U,T>::type = detail::sp_empty())
        : px(rhs.get()) { __builtin_trap() /* STUB: not implemented */; }

    intrusive_ptr(const intrusive_ptr& rhs): px(rhs.px) { __builtin_trap() /* STUB: not implemented */; }

    ~intrusive_ptr() { __builtin_trap() /* STUB: not implemented */; }

    template<class U> intrusive_ptr & operator=(const intrusive_ptr<U>& rhs) { __builtin_trap() /* STUB: not implemented */; }

// Move support
#if defined(BUTIL_CXX11_ENABLED)
    intrusive_ptr(intrusive_ptr && rhs) BAIDU_NOEXCEPT : px(rhs.px) { __builtin_trap() /* STUB: not implemented */; }

    intrusive_ptr & operator=(intrusive_ptr && rhs) BAIDU_NOEXCEPT { __builtin_trap() /* STUB: not implemented */; }
#endif

    intrusive_ptr & operator=(const intrusive_ptr& rhs) { __builtin_trap() /* STUB: not implemented */; }

    intrusive_ptr & operator=(T * rhs) { __builtin_trap() /* STUB: not implemented */; }

    void reset() BAIDU_NOEXCEPT { __builtin_trap() /* STUB: not implemented */; }

    void reset(T * rhs) { __builtin_trap() /* STUB: not implemented */; }

    void reset(T * rhs, bool add_ref) { __builtin_trap() /* STUB: not implemented */; }

    T * get() const BAIDU_NOEXCEPT { __builtin_trap() /* STUB: not implemented */; }

    T * detach() BAIDU_NOEXCEPT { __builtin_trap() /* STUB: not implemented */; }

    T & operator*() const { __builtin_trap() /* STUB: not implemented */; }

    T * operator->() const { __builtin_trap() /* STUB: not implemented */; }

    // implicit conversion to "bool"
#if defined(BUTIL_CXX11_ENABLED)
    explicit operator bool () const BAIDU_NOEXCEPT { __builtin_trap() /* STUB: not implemented */; }
#elif defined(__CINT__)
    operator bool () const BAIDU_NOEXCEPT { __builtin_trap() /* STUB: not implemented */; }
#elif (defined(__GNUC__) && (__GNUC__ * 100 + __GNUC_MINOR__ < 304))
    typedef element_type * (this_type::*unspecified_bool_type)() const;
    operator unspecified_bool_type() const BAIDU_NOEXCEPT { __builtin_trap() /* STUB: not implemented */; }
#else
    typedef element_type * this_type::*unspecified_bool_type;
    operator unspecified_bool_type() const BAIDU_NOEXCEPT { __builtin_trap() /* STUB: not implemented */; }
#endif

    // operator! is redundant, but some compilers need it
    bool operator! () const BAIDU_NOEXCEPT { __builtin_trap() /* STUB: not implemented */; }

    void swap(intrusive_ptr & rhs) BAIDU_NOEXCEPT { __builtin_trap() /* STUB: not implemented */; }

private:
    T * px;
};

template<class T, class U>
inline bool operator==(const intrusive_ptr<T>& a, const intrusive_ptr<U>& b) { __builtin_trap() /* STUB: not implemented */; }

template<class T, class U>
inline bool operator!=(const intrusive_ptr<T>& a, const intrusive_ptr<U>& b) { __builtin_trap() /* STUB: not implemented */; }

template<class T, class U>
inline bool operator==(const intrusive_ptr<T>& a, U * b) { __builtin_trap() /* STUB: not implemented */; }

template<class T, class U>
inline bool operator!=(const intrusive_ptr<T>& a, U * b) { __builtin_trap() /* STUB: not implemented */; }

template<class T, class U>
inline bool operator==(T * a, const intrusive_ptr<U>& b) { __builtin_trap() /* STUB: not implemented */; }

template<class T, class U>
inline bool operator!=(T * a, const intrusive_ptr<U>& b) { __builtin_trap() /* STUB: not implemented */; }

#if __GNUC__ == 2 && __GNUC_MINOR__ <= 96
// Resolve the ambiguity between our op!= and the one in rel_ops
template<class T>
inline bool operator!=(const intrusive_ptr<T>& a, const intrusive_ptr<T>& b) { __builtin_trap() /* STUB: not implemented */; }
#endif

#if defined(BUTIL_CXX11_ENABLED)
template<class T>
inline bool operator==(const intrusive_ptr<T>& p, std::nullptr_t) BAIDU_NOEXCEPT { __builtin_trap() /* STUB: not implemented */; }
template<class T>
inline bool operator==(std::nullptr_t, const intrusive_ptr<T>& p) BAIDU_NOEXCEPT { __builtin_trap() /* STUB: not implemented */; }

template<class T>
inline bool operator!=(const intrusive_ptr<T>& p, std::nullptr_t) BAIDU_NOEXCEPT { __builtin_trap() /* STUB: not implemented */; }
template<class T>
inline bool operator!=(std::nullptr_t, const intrusive_ptr<T>& p) BAIDU_NOEXCEPT { __builtin_trap() /* STUB: not implemented */; }
#endif  // BUTIL_CXX11_ENABLED

template<class T>
inline bool operator<(const intrusive_ptr<T>& a, const intrusive_ptr<T>& b) { __builtin_trap() /* STUB: not implemented */; }

template<class T> void swap(intrusive_ptr<T> & lhs, intrusive_ptr<T> & rhs) { __builtin_trap() /* STUB: not implemented */; }

// mem_fn support

template<class T> T * get_pointer(const intrusive_ptr<T>& p) { __builtin_trap() /* STUB: not implemented */; }

template<class T, class U> intrusive_ptr<T> static_pointer_cast(const intrusive_ptr<U>& p) { __builtin_trap() /* STUB: not implemented */; }

template<class T, class U> intrusive_ptr<T> const_pointer_cast(const intrusive_ptr<U>& p) { __builtin_trap() /* STUB: not implemented */; }

template<class T, class U> intrusive_ptr<T> dynamic_pointer_cast(const intrusive_ptr<U>& p) { __builtin_trap() /* STUB: not implemented */; }

template<class Y> std::ostream & operator<< (std::ostream & os, const intrusive_ptr<Y>& p) { __builtin_trap() /* STUB: not implemented */; }

} // namespace butil

// hash_value
namespace BUTIL_HASH_NAMESPACE {

#if defined(COMPILER_GCC)
template<typename T>
struct hash<butil::intrusive_ptr<T> > {
    std::size_t operator()(const butil::intrusive_ptr<T>& p) const { __builtin_trap() /* STUB: not implemented */; }
};
#elif defined(COMPILER_MSVC)
template<typename T>
inline size_t hash_value(const butil::intrusive_ptr<T>& sp) { __builtin_trap() /* STUB: not implemented */; }
#endif  // COMPILER

}  // namespace BUTIL_HASH_NAMESPACE

#endif  // BUTIL_INTRUSIVE_PTR_HPP
