// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef BUTIL_MEMORY_REF_COUNTED_H_
#define BUTIL_MEMORY_REF_COUNTED_H_

#include <cassert>

#include "butil/atomic_ref_count.h"
#include "butil/base_export.h"
#include "butil/compiler_specific.h"
#ifndef NDEBUG
#include "butil/logging.h"
#endif
#include "butil/threading/thread_collision_warner.h"

namespace butil {

namespace subtle {

class BUTIL_EXPORT RefCountedBase {
 public:
  bool HasOneRef() const { return ref_count_ == 1; }

 protected:
  RefCountedBase()
      : ref_count_(0)
      , in_dtor_(false)
      {
  }

  ~RefCountedBase() { __builtin_trap() /* STUB: not implemented */; }


  void AddRef() const { __builtin_trap() /* STUB: not implemented */; }

  // Returns true if the object should self-delete.
  bool Release() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  mutable int ref_count_;
#if defined(__clang__)
  mutable bool ALLOW_UNUSED  in_dtor_;
#else
  mutable bool in_dtor_;
#endif
  DFAKE_MUTEX(add_release_);

  DISALLOW_COPY_AND_ASSIGN(RefCountedBase);
};

class BUTIL_EXPORT RefCountedThreadSafeBase {
 public:
  bool HasOneRef() const;

 protected:
  RefCountedThreadSafeBase();
  ~RefCountedThreadSafeBase();

  void AddRef() const;

  // Returns true if the object should self-delete.
  bool Release() const;

 private:
  mutable AtomicRefCount ref_count_;
#if defined(__clang__)
  mutable bool ALLOW_UNUSED  in_dtor_;
#else
  mutable bool in_dtor_;
#endif

  DISALLOW_COPY_AND_ASSIGN(RefCountedThreadSafeBase);
};

}  // namespace subtle

//
// A base class for reference counted classes.  Otherwise, known as a cheap
// knock-off of WebKit's RefCounted<T> class.  To use this guy just extend your
// class from it like so:
//
//   class MyFoo : public butil::RefCounted<MyFoo> {
//    ...
//    private:
//     friend class butil::RefCounted<MyFoo>;
//     ~MyFoo();
//   };
//
// You should always make your destructor private, to avoid any code deleting
// the object accidently while there are references to it.
template <class T>
class RefCounted : public subtle::RefCountedBase {
 public:
  RefCounted() { __builtin_trap() /* STUB: not implemented */; }

  void AddRef() const { __builtin_trap() /* STUB: not implemented */; }

  void Release() const { __builtin_trap() /* STUB: not implemented */; }

 protected:
  ~RefCounted() { __builtin_trap() /* STUB: not implemented */; }

 private:
  DISALLOW_COPY_AND_ASSIGN(RefCounted);
};

// Forward declaration.
template <class T, typename Traits> class RefCountedThreadSafe;

// Default traits for RefCountedThreadSafe<T>.  Deletes the object when its ref
// count reaches 0.  Overload to delete it on a different thread etc.
template<typename T>
struct DefaultRefCountedThreadSafeTraits {
  static void Destruct(const T* x) { __builtin_trap() /* STUB: not implemented */; }
};

//
// A thread-safe variant of RefCounted<T>
//
//   class MyFoo : public butil::RefCountedThreadSafe<MyFoo> {
//    ...
//   };
//
// If you're using the default trait, then you should add compile time
// asserts that no one else is deleting your object.  i.e.
//    private:
//     friend class butil::RefCountedThreadSafe<MyFoo>;
//     ~MyFoo();
template <class T, typename Traits = DefaultRefCountedThreadSafeTraits<T> >
class RefCountedThreadSafe : public subtle::RefCountedThreadSafeBase {
 public:
  RefCountedThreadSafe() { __builtin_trap() /* STUB: not implemented */; }

  void AddRef() const { __builtin_trap() /* STUB: not implemented */; }

  void Release() const { __builtin_trap() /* STUB: not implemented */; }

 protected:
  ~RefCountedThreadSafe() { __builtin_trap() /* STUB: not implemented */; }

 private:
  friend struct DefaultRefCountedThreadSafeTraits<T>;
  static void DeleteInternal(const T* x) { __builtin_trap() /* STUB: not implemented */; }

  DISALLOW_COPY_AND_ASSIGN(RefCountedThreadSafe);
};

//
// A thread-safe wrapper for some piece of data so we can place other
// things in scoped_refptrs<>.
//
template<typename T>
class RefCountedData
    : public butil::RefCountedThreadSafe< butil::RefCountedData<T> > {
 public:
  RefCountedData() : data() { __builtin_trap() /* STUB: not implemented */; }
  RefCountedData(const T& in_value) : data(in_value) { __builtin_trap() /* STUB: not implemented */; }

  T data;

 private:
  friend class butil::RefCountedThreadSafe<butil::RefCountedData<T> >;
  ~RefCountedData() { __builtin_trap() /* STUB: not implemented */; }
};

}  // namespace butil

//
// A smart pointer class for reference counted objects.  Use this class instead
// of calling AddRef and Release manually on a reference counted object to
// avoid common memory leaks caused by forgetting to Release an object
// reference.  Sample usage:
//
//   class MyFoo : public RefCounted<MyFoo> {
//    ...
//   };
//
//   void some_function() {
//     scoped_refptr<MyFoo> foo = new MyFoo();
//     foo->Method(param);
//     // |foo| is released when this function returns
//   }
//
//   void some_other_function() {
//     scoped_refptr<MyFoo> foo = new MyFoo();
//     ...
//     foo = NULL;  // explicitly releases |foo|
//     ...
//     if (foo)
//       foo->Method(param);
//   }
//
// The above examples show how scoped_refptr<T> acts like a pointer to T.
// Given two scoped_refptr<T> classes, it is also possible to exchange
// references between the two objects, like so:
//
//   {
//     scoped_refptr<MyFoo> a = new MyFoo();
//     scoped_refptr<MyFoo> b;
//
//     b.swap(a);
//     // now, |b| references the MyFoo object, and |a| references NULL.
//   }
//
// To make both |a| and |b| in the above example reference the same MyFoo
// object, simply use the assignment operator:
//
//   {
//     scoped_refptr<MyFoo> a = new MyFoo();
//     scoped_refptr<MyFoo> b;
//
//     b = a;
//     // now, |a| and |b| each own a reference to the same MyFoo object.
//   }
//
template <class T>
class scoped_refptr {
 public:
  typedef T element_type;

  scoped_refptr() : ptr_(NULL) { __builtin_trap() /* STUB: not implemented */; }

  scoped_refptr(T* p) : ptr_(p) { __builtin_trap() /* STUB: not implemented */; }

  scoped_refptr(const scoped_refptr<T>& r) : ptr_(r.ptr_) { __builtin_trap() /* STUB: not implemented */; }

  template <typename U>
  scoped_refptr(const scoped_refptr<U>& r) : ptr_(r.get()) { __builtin_trap() /* STUB: not implemented */; }

  scoped_refptr(scoped_refptr<T>&& r) noexcept { __builtin_trap() /* STUB: not implemented */; }

  template <typename U>
  scoped_refptr(scoped_refptr<U>&& r) noexcept { __builtin_trap() /* STUB: not implemented */; }

  ~scoped_refptr() { __builtin_trap() /* STUB: not implemented */; }

  T* get() const { __builtin_trap() /* STUB: not implemented */; }

  // Allow scoped_refptr<C> to be used in boolean expression
  // and comparison operations.
  operator T*() const { __builtin_trap() /* STUB: not implemented */; }

  T* operator->() const { __builtin_trap() /* STUB: not implemented */; }

  scoped_refptr<T>& operator=(T* p) { __builtin_trap() /* STUB: not implemented */; }

  scoped_refptr<T>& operator=(const scoped_refptr<T>& r) { __builtin_trap() /* STUB: not implemented */; }

  template <typename U>
  scoped_refptr<T>& operator=(const scoped_refptr<U>& r) { __builtin_trap() /* STUB: not implemented */; }

  void swap(T** pp) { __builtin_trap() /* STUB: not implemented */; }

  void swap(scoped_refptr<T>& r) { __builtin_trap() /* STUB: not implemented */; }

  // Release ownership of ptr_, keeping its reference counter unchanged.
  T* release() WARN_UNUSED_RESULT { __builtin_trap() /* STUB: not implemented */; }

 protected:
  T* ptr_;
};

// Handy utility for creating a scoped_refptr<T> out of a T* explicitly without
// having to retype all the template arguments
template <typename T>
scoped_refptr<T> make_scoped_refptr(T* t) { __builtin_trap() /* STUB: not implemented */; }

#endif  // BUTIL_MEMORY_REF_COUNTED_H_
