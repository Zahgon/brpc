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

// Date: Wed Nov 27 12:59:20 CST 2013

#ifndef BUTIL_FLAT_MAP_INL_H
#define BUTIL_FLAT_MAP_INL_H

namespace butil {

inline uint32_t find_next_prime(uint32_t nbucket) { __builtin_trap() /* STUB: not implemented */; }

// NOTE: find_power2(0) = 0
inline uint64_t find_power2(uint64_t b) { __builtin_trap() /* STUB: not implemented */; }

// Using next prime is slower for 10ns on average (due to %). If quality of
// the hash code is good enough, primeness of nbucket is not important. We
// choose to trust the hash code (or user should use a better hash algorithm
// when the collisions are significant) and still stick to round-to-power-2
// solution right now.
inline size_t flatmap_round(size_t nbucket) { __builtin_trap() /* STUB: not implemented */; }

inline size_t flatmap_mod(size_t hash_code, size_t nbucket) { __builtin_trap() /* STUB: not implemented */; }

// Iterate FlatMap
template <typename Map, typename Value> class FlatMapIterator {
public:
    typedef Value value_type;
    typedef Value& reference;
    typedef Value* pointer;
    typedef typename add_const<Value>::type ConstValue;
    typedef ConstValue& const_reference;
    typedef ConstValue* const_pointer;
    typedef std::forward_iterator_tag iterator_category;
    typedef ptrdiff_t difference_type;
    typedef typename remove_const<Value>::type NonConstValue;
    
    FlatMapIterator() : _node(NULL), _entry(NULL) { __builtin_trap() /* STUB: not implemented */; }    
    FlatMapIterator(const Map* map, size_t pos) { __builtin_trap() /* STUB: not implemented */; }
    FlatMapIterator(const FlatMapIterator<Map, NonConstValue>& rhs)
        : _node(rhs._node), _entry(rhs._entry) { __builtin_trap() /* STUB: not implemented */; }
    ~FlatMapIterator() = default;  // required by style-checker
    
    // *this == rhs
    bool operator==(const FlatMapIterator& rhs) const
    { __builtin_trap() /* STUB: not implemented */; }

    // *this != rhs
    bool operator!=(const FlatMapIterator& rhs) const
    { __builtin_trap() /* STUB: not implemented */; }
        
    // ++ it
    FlatMapIterator& operator++() { __builtin_trap() /* STUB: not implemented */; }

    // it ++
    FlatMapIterator operator++(int) { __builtin_trap() /* STUB: not implemented */; }

    reference operator*() { __builtin_trap() /* STUB: not implemented */; }
    pointer operator->() { __builtin_trap() /* STUB: not implemented */; }
    const_reference operator*() const { __builtin_trap() /* STUB: not implemented */; }
    const_pointer operator->() const { __builtin_trap() /* STUB: not implemented */; }

private:
friend class FlatMapIterator<Map, ConstValue>;
friend class FlatMap<typename Map::key_type, typename Map::mapped_type,
                     typename Map::hasher, typename Map::key_equal, 
                     false, typename Map::allocator_type>;

    void find_and_set_valid_node() { __builtin_trap() /* STUB: not implemented */; }
  
    typename Map::Bucket* _node;
    typename Map::Bucket* _entry;
};

// Iterate SparseFlatMap
template <typename Map, typename Value> class SparseFlatMapIterator {
public:
    typedef Value value_type;
    typedef Value& reference;
    typedef Value* pointer;
    typedef typename add_const<Value>::type ConstValue;
    typedef ConstValue& const_reference;
    typedef ConstValue* const_pointer;
    typedef std::forward_iterator_tag iterator_category;
    typedef ptrdiff_t difference_type;
    typedef typename remove_const<Value>::type NonConstValue;
    
    SparseFlatMapIterator() : _node(NULL), _pos(0), _map(NULL) { __builtin_trap() /* STUB: not implemented */; }
    SparseFlatMapIterator(const Map* map, size_t pos) { __builtin_trap() /* STUB: not implemented */; }
    SparseFlatMapIterator(const SparseFlatMapIterator<Map, NonConstValue>& rhs)
        : _node(rhs._node), _pos(rhs._pos), _map(rhs._map)
    { __builtin_trap() /* STUB: not implemented */; }
    ~SparseFlatMapIterator() = default;  // required by style-checker
    
    // *this == rhs
    bool operator==(const SparseFlatMapIterator& rhs) const
    { __builtin_trap() /* STUB: not implemented */; }

    // *this != rhs
    bool operator!=(const SparseFlatMapIterator& rhs) const
    { __builtin_trap() /* STUB: not implemented */; }
        
    // ++ it
    SparseFlatMapIterator& operator++() { __builtin_trap() /* STUB: not implemented */; }

    // it ++
    SparseFlatMapIterator operator++(int) { __builtin_trap() /* STUB: not implemented */; }

    reference operator*() { __builtin_trap() /* STUB: not implemented */; }
    pointer operator->() { __builtin_trap() /* STUB: not implemented */; }
    const_reference operator*() const { __builtin_trap() /* STUB: not implemented */; }
    const_pointer operator->() const { __builtin_trap() /* STUB: not implemented */; }

private:
friend class SparseFlatMapIterator<Map, ConstValue>;
    
    void find_and_set_valid_node() { __builtin_trap() /* STUB: not implemented */; }

    typename Map::Bucket* _node;
    size_t _pos;
    const Map* _map;
};

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
FlatMap<_K, _T, _H, _E, _S, _A, _M>::FlatMap(const hasher& hashfn,
                                             const key_equal& eql,
                                             const allocator_type& alloc)
    : _size(0)
    , _nbucket(DEFAULT_NBUCKET)
    , _buckets((Bucket*)(&_default_buckets))
    , _thumbnail(_S ? _default_thumbnail : NULL)
    , _load_factor(80)
    , _is_default_load_factor(true)
    , _hashfn(hashfn)
    , _eql(eql)
    , _pool(alloc) { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
FlatMap<_K, _T, _H, _E, _S, _A, _M>::FlatMap(const FlatMap& rhs)
    : FlatMap(rhs._hashfn, rhs._eql, rhs.get_allocator()) { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
FlatMap<_K, _T, _H, _E, _S, _A, _M>::~FlatMap() { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
FlatMap<_K, _T, _H, _E, _S, _A, _M>&
FlatMap<_K, _T, _H, _E, _S, _A, _M>::operator=(
    const FlatMap<_K, _T, _H, _E, _S, _A, _M>& rhs) { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
int FlatMap<_K, _T, _H, _E, _S, _A, _M>::init(size_t nbucket, u_int load_factor) { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
void FlatMap<_K, _T, _H, _E, _S, _A, _M>::swap(
    FlatMap<_K, _T, _H, _E, _S, _A, _M>& rhs) { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
_T* FlatMap<_K, _T, _H, _E, _S, _A, _M>::insert(
    const key_type& key, const mapped_type& value) { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
_T* FlatMap<_K, _T, _H, _E, _S, _A, _M>::insert(
    const std::pair<key_type, mapped_type>& kv) { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
template <typename K2, bool Multi>
typename std::enable_if<!Multi, size_t >::type
FlatMap<_K, _T, _H, _E, _S, _A, _M>::erase(const K2& key, _T* old_value) { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
template <typename K2, bool Multi>
typename std::enable_if<Multi, size_t >::type
FlatMap<_K, _T, _H, _E, _S, _A, _M>::erase(
    const K2& key, std::vector<mapped_type>* old_values) { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
void FlatMap<_K, _T, _H, _E, _S, _A, _M>::clear() { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
void FlatMap<_K, _T, _H, _E, _S, _A, _M>::clear_and_reset_pool() { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
template <typename K2>
_T* FlatMap<_K, _T, _H, _E, _S, _A, _M>::seek(const K2& key) const { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
template <typename K2> std::vector<_T*>
FlatMap<_K, _T, _H, _E, _S, _A, _M>::seek_all(const K2& key) const { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
template<bool Multi>
typename std::enable_if<!Multi, _T&>::type
FlatMap<_K, _T, _H, _E, _S, _A, _M>::operator[](const key_type& key) { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
template<bool Multi>
typename std::enable_if<Multi, _T&>::type
FlatMap<_K, _T, _H, _E, _S, _A, _M>::operator[](const key_type& key) { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
void FlatMap<_K, _T, _H, _E, _S, _A, _M>::save_iterator(
    const const_iterator& it, PositionHint* hint) const { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
typename FlatMap<_K, _T, _H, _E, _S, _A, _M>::const_iterator
FlatMap<_K, _T, _H, _E, _S, _A, _M>::restore_iterator(
    const PositionHint& hint) const { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
optional<typename FlatMap<_K, _T, _H, _E, _S, _A, _M>::NewBucketsInfo>
FlatMap<_K, _T, _H, _E, _S, _A, _M>::new_buckets_and_thumbnail(size_t size,
                                                               size_t new_nbucket) { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
bool FlatMap<_K, _T, _H, _E, _S, _A, _M>::resize(size_t nbucket) { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
BucketInfo FlatMap<_K, _T, _H, _E, _S, _A, _M>::bucket_info() const { __builtin_trap() /* STUB: not implemented */; }

inline std::ostream& operator<<(std::ostream& os, const BucketInfo& info) { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
typename FlatMap<_K, _T, _H, _E, _S, _A, _M>::iterator
FlatMap<_K, _T, _H, _E, _S, _A, _M>::begin() { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
typename FlatMap<_K, _T, _H, _E, _S, _A, _M>::iterator
FlatMap<_K, _T, _H, _E, _S, _A, _M>::end() { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
typename FlatMap<_K, _T, _H, _E, _S, _A, _M>::const_iterator
FlatMap<_K, _T, _H, _E, _S, _A, _M>::begin() const { __builtin_trap() /* STUB: not implemented */; }

template <typename _K, typename _T, typename _H, typename _E,
          bool _S, typename _A, bool _M>
typename FlatMap<_K, _T, _H, _E, _S, _A, _M>::const_iterator
FlatMap<_K, _T, _H, _E, _S, _A, _M>::end() const { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil

#endif  //BUTIL_FLAT_MAP_INL_H
