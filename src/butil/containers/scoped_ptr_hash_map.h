// Copyright 2013 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef BUTIL_CONTAINERS_SCOPED_PTR_HASH_MAP_H_
#define BUTIL_CONTAINERS_SCOPED_PTR_HASH_MAP_H_

#include <algorithm>
#include <utility>

#include "butil/basictypes.h"
#include "butil/containers/hash_tables.h"
#include "butil/logging.h"
#include "butil/memory/scoped_ptr.h"
#include "butil/stl_util.h"

namespace butil {

// This type acts like a hash_map<K, scoped_ptr<V> >, based on top of
// butil::hash_map. The ScopedPtrHashMap has ownership of all values in the data
// structure.
template <typename Key, typename Value>
class ScopedPtrHashMap {
  typedef butil::hash_map<Key, Value*> Container;

 public:
  typedef typename Container::key_type key_type;
  typedef typename Container::mapped_type mapped_type;
  typedef typename Container::value_type value_type;
  typedef typename Container::iterator iterator;
  typedef typename Container::const_iterator const_iterator;

  ScopedPtrHashMap() { __builtin_trap() /* STUB: not implemented */; }

  ~ScopedPtrHashMap() { __builtin_trap() /* STUB: not implemented */; }

  void swap(ScopedPtrHashMap<Key, Value>& other) { __builtin_trap() /* STUB: not implemented */; }

  // Replaces value but not key if key is already present.
  iterator set(const Key& key, scoped_ptr<Value> data) { __builtin_trap() /* STUB: not implemented */; }

  // Does nothing if key is already present
  std::pair<iterator, bool> add(const Key& key, scoped_ptr<Value> data) { __builtin_trap() /* STUB: not implemented */; }

  void erase(iterator it) { __builtin_trap() /* STUB: not implemented */; }

  size_t erase(const Key& k) { __builtin_trap() /* STUB: not implemented */; }

  scoped_ptr<Value> take(iterator it) { __builtin_trap() /* STUB: not implemented */; }

  scoped_ptr<Value> take(const Key& k) { __builtin_trap() /* STUB: not implemented */; }

  scoped_ptr<Value> take_and_erase(iterator it) { __builtin_trap() /* STUB: not implemented */; }

  scoped_ptr<Value> take_and_erase(const Key& k) { __builtin_trap() /* STUB: not implemented */; }

  // Returns the element in the hash_map that matches the given key.
  // If no such element exists it returns NULL.
  Value* get(const Key& k) const { __builtin_trap() /* STUB: not implemented */; }

  inline bool contains(const Key& k) const { __builtin_trap() /* STUB: not implemented */; }

  inline void clear() { __builtin_trap() /* STUB: not implemented */; }

  inline const_iterator find(const Key& k) const { __builtin_trap() /* STUB: not implemented */; }
  inline iterator find(const Key& k) { __builtin_trap() /* STUB: not implemented */; }

  inline size_t count(const Key& k) const { __builtin_trap() /* STUB: not implemented */; }
  inline std::pair<const_iterator, const_iterator> equal_range(
      const Key& k) const { __builtin_trap() /* STUB: not implemented */; }
  inline std::pair<iterator, iterator> equal_range(const Key& k) { __builtin_trap() /* STUB: not implemented */; }

  inline size_t size() const { __builtin_trap() /* STUB: not implemented */; }
  inline size_t max_size() const { __builtin_trap() /* STUB: not implemented */; }

  inline bool empty() const { __builtin_trap() /* STUB: not implemented */; }

  inline size_t bucket_count() const { __builtin_trap() /* STUB: not implemented */; }
  inline void resize(size_t size) { __builtin_trap() /* STUB: not implemented */; }

  inline iterator begin() { __builtin_trap() /* STUB: not implemented */; }
  inline const_iterator begin() const { __builtin_trap() /* STUB: not implemented */; }
  inline iterator end() { __builtin_trap() /* STUB: not implemented */; }
  inline const_iterator end() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  Container data_;

  DISALLOW_COPY_AND_ASSIGN(ScopedPtrHashMap);
};

}  // namespace butil

#endif  // BUTIL_CONTAINERS_SCOPED_PTR_HASH_MAP_H_
