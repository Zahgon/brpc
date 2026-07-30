// Copyright 2014 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef BUTIL_MAC_SCOPED_TYPEREF_H_
#define BUTIL_MAC_SCOPED_TYPEREF_H_

#include "butil/basictypes.h"
#include "butil/compiler_specific.h"
#include "butil/logging.h"
#include "butil/memory/scoped_policy.h"

namespace butil {

// ScopedTypeRef<> is patterned after scoped_ptr<>, but maintains a ownership
// of a reference to any type that is maintained by Retain and Release methods.
//
// The Traits structure must provide the Retain and Release methods for type T.
// A default ScopedTypeRefTraits is used but not defined, and should be defined
// for each type to use this interface. For example, an appropriate definition
// of ScopedTypeRefTraits for CGLContextObj would be:
//
//   template<>
//   struct ScopedTypeRefTraits<CGLContextObj> {
//     void Retain(CGLContextObj object) { CGLContextRetain(object); }
//     void Release(CGLContextObj object) { CGLContextRelease(object); }
//   };
//
// For the many types that have pass-by-pointer create functions, the function
// InitializeInto() is provided to allow direct initialization and assumption
// of ownership of the object. For example, continuing to use the above
// CGLContextObj specialization:
//
//   butil::ScopedTypeRef<CGLContextObj> context;
//   CGLCreateContext(pixel_format, share_group, context.InitializeInto());
//
// For initialization with an existing object, the caller may specify whether
// the ScopedTypeRef<> being initialized is assuming the caller's existing
// ownership of the object (and should not call Retain in initialization) or if
// it should not assume this ownership and must create its own (by calling
// Retain in initialization). This behavior is based on the |policy| parameter,
// with |ASSUME| for the former and |RETAIN| for the latter. The default policy
// is to |ASSUME|.

template<typename T>
struct ScopedTypeRefTraits;

template<typename T, typename Traits = ScopedTypeRefTraits<T>>
class ScopedTypeRef {
 public:
  typedef T element_type;

  ScopedTypeRef(
      T object = NULL,
      scoped_policy::OwnershipPolicy policy = scoped_policy::ASSUME)
      : object_(object) { __builtin_trap() /* STUB: not implemented */; }

  ScopedTypeRef(const ScopedTypeRef<T, Traits>& that)
      : object_(that.object_) { __builtin_trap() /* STUB: not implemented */; }

  ~ScopedTypeRef() { __builtin_trap() /* STUB: not implemented */; }

  ScopedTypeRef& operator=(const ScopedTypeRef<T, Traits>& that) { __builtin_trap() /* STUB: not implemented */; }

  // This is to be used only to take ownership of objects that are created
  // by pass-by-pointer create functions. To enforce this, require that the
  // object be reset to NULL before this may be used.
  T* InitializeInto() WARN_UNUSED_RESULT { __builtin_trap() /* STUB: not implemented */; }

  void reset(T object = NULL,
             scoped_policy::OwnershipPolicy policy = scoped_policy::ASSUME) { __builtin_trap() /* STUB: not implemented */; }

  bool operator==(T that) const { __builtin_trap() /* STUB: not implemented */; }

  bool operator!=(T that) const { __builtin_trap() /* STUB: not implemented */; }

  operator T() const { __builtin_trap() /* STUB: not implemented */; }

  T get() const { __builtin_trap() /* STUB: not implemented */; }

  void swap(ScopedTypeRef& that) { __builtin_trap() /* STUB: not implemented */; }

  // ScopedTypeRef<>::release() is like scoped_ptr<>::release.  It is NOT
  // a wrapper for Release().  To force a ScopedTypeRef<> object to call
  // Release(), use ScopedTypeRef<>::reset().
  T release() WARN_UNUSED_RESULT { __builtin_trap() /* STUB: not implemented */; }

 private:
  T object_;
};

}  // namespace butil

#endif  // BUTIL_MAC_SCOPED_TYPEREF_H_
