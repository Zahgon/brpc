// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef BUTIL_MEMORY_SCOPED_VECTOR_H_
#define BUTIL_MEMORY_SCOPED_VECTOR_H_

#include <vector>

#include "butil/basictypes.h"
#include "butil/logging.h"
#include "butil/move.h"
#include "butil/stl_util.h"

namespace butil {

// ScopedVector wraps a vector deleting the elements from its
// destructor.
template <class T>
class ScopedVector {
  MOVE_ONLY_TYPE_FOR_CPP_03(ScopedVector, RValue)

 public:
  typedef typename std::vector<T*>::allocator_type allocator_type;
  typedef typename std::vector<T*>::size_type size_type;
  typedef typename std::vector<T*>::difference_type difference_type;
  typedef typename std::vector<T*>::pointer pointer;
  typedef typename std::vector<T*>::const_pointer const_pointer;
  typedef typename std::vector<T*>::reference reference;
  typedef typename std::vector<T*>::const_reference const_reference;
  typedef typename std::vector<T*>::value_type value_type;
  typedef typename std::vector<T*>::iterator iterator;
  typedef typename std::vector<T*>::const_iterator const_iterator;
  typedef typename std::vector<T*>::reverse_iterator reverse_iterator;
  typedef typename std::vector<T*>::const_reverse_iterator
      const_reverse_iterator;

  ScopedVector() { __builtin_trap() /* STUB: not implemented */; }
  ~ScopedVector() { __builtin_trap() /* STUB: not implemented */; }
  ScopedVector(RValue other) { __builtin_trap() /* STUB: not implemented */; }
#if __cplusplus >= 201103L  // >= C++11
  ScopedVector(std::initializer_list<value_type> il) : v_(il) { __builtin_trap() /* STUB: not implemented */; }
#endif

  ScopedVector& operator=(RValue rhs) { __builtin_trap() /* STUB: not implemented */; }

  reference operator[](size_t index) { __builtin_trap() /* STUB: not implemented */; }
  const_reference operator[](size_t index) const { __builtin_trap() /* STUB: not implemented */; }

  bool empty() const { __builtin_trap() /* STUB: not implemented */; }
  size_t size() const { __builtin_trap() /* STUB: not implemented */; }

  reverse_iterator rbegin() { __builtin_trap() /* STUB: not implemented */; }
  const_reverse_iterator rbegin() const { __builtin_trap() /* STUB: not implemented */; }
  reverse_iterator rend() { __builtin_trap() /* STUB: not implemented */; }
  const_reverse_iterator rend() const { __builtin_trap() /* STUB: not implemented */; }

  iterator begin() { __builtin_trap() /* STUB: not implemented */; }
  const_iterator begin() const { __builtin_trap() /* STUB: not implemented */; }
  iterator end() { __builtin_trap() /* STUB: not implemented */; }
  const_iterator end() const { __builtin_trap() /* STUB: not implemented */; }

  const_reference front() const { __builtin_trap() /* STUB: not implemented */; }
  reference front() { __builtin_trap() /* STUB: not implemented */; }
  const_reference back() const { __builtin_trap() /* STUB: not implemented */; }
  reference back() { __builtin_trap() /* STUB: not implemented */; }

  void push_back(T* elem) { __builtin_trap() /* STUB: not implemented */; }

  void pop_back() { __builtin_trap() /* STUB: not implemented */; }

  std::vector<T*>& get() { __builtin_trap() /* STUB: not implemented */; }
  const std::vector<T*>& get() const { __builtin_trap() /* STUB: not implemented */; }
  void swap(std::vector<T*>& other) { __builtin_trap() /* STUB: not implemented */; }
  void swap(ScopedVector<T>& other) { __builtin_trap() /* STUB: not implemented */; }
  void release(std::vector<T*>* out) { __builtin_trap() /* STUB: not implemented */; }

  void reserve(size_t capacity) { __builtin_trap() /* STUB: not implemented */; }

  // Resize, deleting elements in the disappearing range if we are shrinking.
  void resize(size_t new_size) { __builtin_trap() /* STUB: not implemented */; }

  template<typename InputIterator>
  void assign(InputIterator begin, InputIterator end) { __builtin_trap() /* STUB: not implemented */; }

  void clear() { __builtin_trap() /* STUB: not implemented */; }

  // Like |clear()|, but doesn't delete any elements.
  void weak_clear() { __builtin_trap() /* STUB: not implemented */; }

  // Lets the ScopedVector take ownership of |x|.
  iterator insert(iterator position, T* x) { __builtin_trap() /* STUB: not implemented */; }

  // Lets the ScopedVector take ownership of elements in [first,last).
  template<typename InputIterator>
  void insert(iterator position, InputIterator first, InputIterator last) { __builtin_trap() /* STUB: not implemented */; }

  iterator erase(iterator position) { __builtin_trap() /* STUB: not implemented */; }

  iterator erase(iterator first, iterator last) { __builtin_trap() /* STUB: not implemented */; }

  // Like |erase()|, but doesn't delete the element at |position|.
  iterator weak_erase(iterator position) { __builtin_trap() /* STUB: not implemented */; }

  // Like |erase()|, but doesn't delete the elements in [first, last).
  iterator weak_erase(iterator first, iterator last) { __builtin_trap() /* STUB: not implemented */; }

 private:
  std::vector<T*> v_;
};

} // namespace butil

#endif  // BUTIL_MEMORY_SCOPED_VECTOR_H_
