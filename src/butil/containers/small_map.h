// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef BUTIL_CONTAINERS_SMALL_MAP_H_
#define BUTIL_CONTAINERS_SMALL_MAP_H_

#include <map>
#include <string>
#include <utility>

#include "butil/basictypes.h"
#include "butil/containers/hash_tables.h"
#include "butil/logging.h"
#include "butil/memory/manual_constructor.h"

namespace butil {

// An STL-like associative container which starts out backed by a simple
// array but switches to some other container type if it grows beyond a
// fixed size.
//
// WHAT TYPE OF MAP SHOULD YOU USE?
// --------------------------------
//
//  - std::map should be the default if you're not sure, since it's the most
//    difficult to mess up. Generally this is backed by a red-black tree. It
//    will generate a lot of code (if you use a common key type like int or
//    string the linker will probably emiminate the duplicates). It will
//    do heap allocations for each element.
//
//  - If you only ever keep a couple of items and have very simple usage,
//    consider whether a using a vector and brute-force searching it will be
//    the most efficient. It's not a lot of generated code (less then a
//    red-black tree if your key is "weird" and not eliminated as duplicate of
//    something else) and will probably be faster and do fewer heap allocations
//    than std::map if you have just a couple of items.
//
//  - butil::hash_map should be used if you need O(1) lookups. It may waste
//    space in the hash table, and it can be easy to write correct-looking
//    code with the default hash function being wrong or poorly-behaving.
//
//  - SmallMap combines the performance benefits of the brute-force-searched
//    vector for small cases (no extra heap allocations), but can efficiently
//    fall back if you end up adding many items. It will generate more code
//    than std::map (at least 160 bytes for operator[]) which is bad if you
//    have a "weird" key where map functions can't be
//    duplicate-code-eliminated. If you have a one-off key and aren't in
//    performance-critical code, this bloat may negate some of the benefits and
//    you should consider on of the other options.
//
// SmallMap will pick up the comparator from the underlying map type. In
// std::map (and in MSVC additionally hash_map) only a "less" operator is
// defined, which requires us to do two comparisons per element when doing the
// brute-force search in the simple array.
//
// We define default overrides for the common map types to avoid this
// double-compare, but you should be aware of this if you use your own
// operator< for your map and supply yor own version of == to the SmallMap.
// You can use regular operator== by just doing:
//
//   butil::SmallMap<std::map<MyKey, MyValue>, 4, std::equal_to<KyKey> >
//
//
// USAGE
// -----
//
// NormalMap:  The map type to fall back to.  This also defines the key
//             and value types for the SmallMap.
// kArraySize:  The size of the initial array of results. This will be
//              allocated with the SmallMap object rather than separately on
//              the heap. Once the map grows beyond this size, the map type
//              will be used instead.
// EqualKey:  A functor which tests two keys for equality.  If the wrapped
//            map type has a "key_equal" member (hash_map does), then that will
//            be used by default. If the wrapped map type has a strict weak
//            ordering "key_compare" (std::map does), that will be used to
//            implement equality by default.
// MapInit: A functor that takes a ManualConstructor<NormalMap>* and uses it to
//          initialize the map. This functor will be called at most once per
//          SmallMap, when the map exceeds the threshold of kArraySize and we
//          are about to copy values from the array to the map. The functor
//          *must* call one of the Init() methods provided by
//          ManualConstructor, since after it runs we assume that the NormalMap
//          has been initialized.
//
// example:
//   butil::SmallMap< std::map<string, int> > days;
//   days["sunday"   ] = 0;
//   days["monday"   ] = 1;
//   days["tuesday"  ] = 2;
//   days["wednesday"] = 3;
//   days["thursday" ] = 4;
//   days["friday"   ] = 5;
//   days["saturday" ] = 6;
//
// You should assume that SmallMap might invalidate all the iterators
// on any call to erase(), insert() and operator[].

namespace internal {

template <typename NormalMap>
class SmallMapDefaultInit {
 public:
  void operator()(ManualConstructor<NormalMap>* map) const { __builtin_trap() /* STUB: not implemented */; }
};

// has_key_equal<M>::value is true iff there exists a type M::key_equal. This is
// used to dispatch to one of the select_equal_key<> metafunctions below.
template <typename M>
struct has_key_equal {
  typedef char sml;  // "small" is sometimes #defined so we use an abbreviation.
  typedef struct { char dummy[2]; } big;
  // Two functions, one accepts types that have a key_equal member, and one that
  // accepts anything. They each return a value of a different size, so we can
  // determine at compile-time which function would have been called.
  template <typename U> static big test(typename U::key_equal*);
  template <typename> static sml test(...);
  // Determines if M::key_equal exists by looking at the size of the return
  // type of the compiler-chosen test() function.
  static const bool value = (sizeof(test<M>(0)) == sizeof(big));
};
template <typename M> const bool has_key_equal<M>::value;

// Base template used for map types that do NOT have an M::key_equal member,
// e.g., std::map<>. These maps have a strict weak ordering comparator rather
// than an equality functor, so equality will be implemented in terms of that
// comparator.
//
// There's a partial specialization of this template below for map types that do
// have an M::key_equal member.
template <typename M, bool has_key_equal_value>
struct select_equal_key {
  struct equal_key {
    bool operator()(const typename M::key_type& left,
                    const typename M::key_type& right) { __builtin_trap() /* STUB: not implemented */; }
  };
};

// Provide overrides to use operator== for key compare for the "normal" map and
// hash map types. If you override the default comparator or allocator for a
// map or hash_map, or use another type of map, this won't get used.
//
// If we switch to using std::unordered_map for butil::hash_map, then the
// hash_map specialization can be removed.
template <typename KeyType, typename ValueType>
struct select_equal_key< std::map<KeyType, ValueType>, false> {
  struct equal_key {
    bool operator()(const KeyType& left, const KeyType& right) { __builtin_trap() /* STUB: not implemented */; }
  };
};
template <typename KeyType, typename ValueType>
struct select_equal_key< butil::hash_map<KeyType, ValueType>, false> {
  struct equal_key {
    bool operator()(const KeyType& left, const KeyType& right) { __builtin_trap() /* STUB: not implemented */; }
  };
};

// Partial template specialization handles case where M::key_equal exists, e.g.,
// hash_map<>.
template <typename M>
struct select_equal_key<M, true> {
  typedef typename M::key_equal equal_key;
};

}  // namespace internal

template <typename NormalMap,
          int kArraySize = 4,
          typename EqualKey =
              typename internal::select_equal_key<
                  NormalMap,
                  internal::has_key_equal<NormalMap>::value>::equal_key,
          typename MapInit = internal::SmallMapDefaultInit<NormalMap> >
class SmallMap {
  // We cannot rely on the compiler to reject array of size 0.  In
  // particular, gcc 2.95.3 does it but later versions allow 0-length
  // arrays.  Therefore, we explicitly reject non-positive kArraySize
  // here.
  COMPILE_ASSERT(kArraySize > 0, default_initial_size_should_be_positive);

 public:
  typedef typename NormalMap::key_type key_type;
  typedef typename NormalMap::mapped_type data_type;
  typedef typename NormalMap::mapped_type mapped_type;
  typedef typename NormalMap::value_type value_type;
  typedef EqualKey key_equal;

  SmallMap() : size_(0), functor_(MapInit()) { __builtin_trap() /* STUB: not implemented */; }

  explicit SmallMap(const MapInit& functor) : size_(0), functor_(functor) { __builtin_trap() /* STUB: not implemented */; }

  // Allow copy-constructor and assignment, since STL allows them too.
  SmallMap(const SmallMap& src) { __builtin_trap() /* STUB: not implemented */; }
  void operator=(const SmallMap& src) { __builtin_trap() /* STUB: not implemented */; }
  ~SmallMap() { __builtin_trap() /* STUB: not implemented */; }

  class const_iterator;

  class iterator {
   public:
    typedef typename NormalMap::iterator::iterator_category iterator_category;
    typedef typename NormalMap::iterator::value_type value_type;
    typedef typename NormalMap::iterator::difference_type difference_type;
    typedef typename NormalMap::iterator::pointer pointer;
    typedef typename NormalMap::iterator::reference reference;

    inline iterator(): array_iter_(NULL) { __builtin_trap() /* STUB: not implemented */; }

    inline iterator& operator++() { __builtin_trap() /* STUB: not implemented */; }
    inline iterator operator++(int /*unused*/) { __builtin_trap() /* STUB: not implemented */; }
    inline iterator& operator--() { __builtin_trap() /* STUB: not implemented */; }
    inline iterator operator--(int /*unused*/) { __builtin_trap() /* STUB: not implemented */; }
    inline value_type* operator->() const { __builtin_trap() /* STUB: not implemented */; }

    inline value_type& operator*() const { __builtin_trap() /* STUB: not implemented */; }

    inline bool operator==(const iterator& other) const { __builtin_trap() /* STUB: not implemented */; }

    inline bool operator!=(const iterator& other) const { __builtin_trap() /* STUB: not implemented */; }

    bool operator==(const const_iterator& other) const;
    bool operator!=(const const_iterator& other) const;

   private:
    friend class SmallMap;
    friend class const_iterator;
    inline explicit iterator(ManualConstructor<value_type>* init)
      : array_iter_(init) { __builtin_trap() /* STUB: not implemented */; }
    inline explicit iterator(const typename NormalMap::iterator& init)
      : array_iter_(NULL), hash_iter_(init) { __builtin_trap() /* STUB: not implemented */; }

    ManualConstructor<value_type>* array_iter_;
    typename NormalMap::iterator hash_iter_;
  };

  class const_iterator {
   public:
    typedef typename NormalMap::const_iterator::iterator_category
        iterator_category;
    typedef typename NormalMap::const_iterator::value_type value_type;
    typedef typename NormalMap::const_iterator::difference_type difference_type;
    typedef typename NormalMap::const_iterator::pointer pointer;
    typedef typename NormalMap::const_iterator::reference reference;

    inline const_iterator(): array_iter_(NULL) { __builtin_trap() /* STUB: not implemented */; }
    // Non-explicit ctor lets us convert regular iterators to const iterators
    inline const_iterator(const iterator& other)
      : array_iter_(other.array_iter_), hash_iter_(other.hash_iter_) { __builtin_trap() /* STUB: not implemented */; }

    inline const_iterator& operator++() { __builtin_trap() /* STUB: not implemented */; }
    inline const_iterator operator++(int /*unused*/) { __builtin_trap() /* STUB: not implemented */; }

    inline const_iterator& operator--() { __builtin_trap() /* STUB: not implemented */; }
    inline const_iterator operator--(int /*unused*/) { __builtin_trap() /* STUB: not implemented */; }

    inline const value_type* operator->() const { __builtin_trap() /* STUB: not implemented */; }

    inline const value_type& operator*() const { __builtin_trap() /* STUB: not implemented */; }

    inline bool operator==(const const_iterator& other) const { __builtin_trap() /* STUB: not implemented */; }

    inline bool operator!=(const const_iterator& other) const { __builtin_trap() /* STUB: not implemented */; }

   private:
    friend class SmallMap;
    inline explicit const_iterator(
        const ManualConstructor<value_type>* init)
      : array_iter_(init) { __builtin_trap() /* STUB: not implemented */; }
    inline explicit const_iterator(
        const typename NormalMap::const_iterator& init)
      : array_iter_(NULL), hash_iter_(init) { __builtin_trap() /* STUB: not implemented */; }

    const ManualConstructor<value_type>* array_iter_;
    typename NormalMap::const_iterator hash_iter_;
  };

  iterator find(const key_type& key) { __builtin_trap() /* STUB: not implemented */; }

  const_iterator find(const key_type& key) const { __builtin_trap() /* STUB: not implemented */; }

  // Invalidates iterators.
  data_type& operator[](const key_type& key) { __builtin_trap() /* STUB: not implemented */; }

  // Invalidates iterators.
  std::pair<iterator, bool> insert(const value_type& x) { __builtin_trap() /* STUB: not implemented */; }

  // Invalidates iterators.
  template <class InputIterator>
  void insert(InputIterator f, InputIterator l) { __builtin_trap() /* STUB: not implemented */; }

  iterator begin() { __builtin_trap() /* STUB: not implemented */; }
  const_iterator begin() const { __builtin_trap() /* STUB: not implemented */; }

  iterator end() { __builtin_trap() /* STUB: not implemented */; }
  const_iterator end() const { __builtin_trap() /* STUB: not implemented */; }

  void clear() { __builtin_trap() /* STUB: not implemented */; }

  // Invalidates iterators.
  void erase(const iterator& position) { __builtin_trap() /* STUB: not implemented */; }

  size_t erase(const key_type& key) { __builtin_trap() /* STUB: not implemented */; }

  size_t count(const key_type& key) const { __builtin_trap() /* STUB: not implemented */; }

  size_t size() const { __builtin_trap() /* STUB: not implemented */; }

  bool empty() const { __builtin_trap() /* STUB: not implemented */; }

  // Returns true if we have fallen back to using the underlying map
  // representation.
  bool UsingFullMap() const { __builtin_trap() /* STUB: not implemented */; }

  inline NormalMap* map() { __builtin_trap() /* STUB: not implemented */; }
  inline const NormalMap* map() const { __builtin_trap() /* STUB: not implemented */; }

 private:
  int size_;  // negative = using hash_map

  MapInit functor_;

  // We want to call constructors and destructors manually, but we don't
  // want to allocate and deallocate the memory used for them separately.
  // So, we use this crazy ManualConstructor class.
  //
  // Since array_ and map_ are mutually exclusive, we'll put them in a
  // union, too.  We add in a dummy_ value which quiets MSVC from otherwise
  // giving an erroneous "union member has copy constructor" error message
  // (C2621). This dummy member has to come before array_ to quiet the
  // compiler.
  //
  // TODO(brettw) remove this and use C++11 unions when we require C++11.
  union {
    ManualConstructor<value_type> dummy_;
    ManualConstructor<value_type> array_[kArraySize];
    ManualConstructor<NormalMap> map_;
  };

  void ConvertToRealMap() { __builtin_trap() /* STUB: not implemented */; }

  // Helpers for constructors and destructors.
  void InitFrom(const SmallMap& src) { __builtin_trap() /* STUB: not implemented */; }
  void Destroy() { __builtin_trap() /* STUB: not implemented */; }
};

template <typename NormalMap, int kArraySize, typename EqualKey,
          typename Functor>
inline bool SmallMap<NormalMap, kArraySize, EqualKey,
                     Functor>::iterator::operator==(
    const const_iterator& other) const { __builtin_trap() /* STUB: not implemented */; }
template <typename NormalMap, int kArraySize, typename EqualKey,
          typename Functor>
inline bool SmallMap<NormalMap, kArraySize, EqualKey,
                     Functor>::iterator::operator!=(
    const const_iterator& other) const { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil

#endif  // BUTIL_CONTAINERS_SMALL_MAP_H_
