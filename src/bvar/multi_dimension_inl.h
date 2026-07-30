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

// Date: 2021/11/17 10:57:43

#ifndef BVAR_MULTI_DIMENSION_INL_H
#define BVAR_MULTI_DIMENSION_INL_H

#include <gflags/gflags_declare.h>
#include "butil/compiler_specific.h"

namespace bvar {

DECLARE_int32(bvar_latency_p1);
DECLARE_int32(bvar_latency_p2);
DECLARE_int32(bvar_latency_p3);
DECLARE_uint32(max_multi_dimension_stats_count);

static const std::string ALLOW_UNUSED METRIC_TYPE_COUNTER = "counter";
static const std::string ALLOW_UNUSED METRIC_TYPE_SUMMARY = "summary";
static const std::string ALLOW_UNUSED METRIC_TYPE_HISTOGRAM = "histogram";
static const std::string ALLOW_UNUSED METRIC_TYPE_GAUGE = "gauge";

template <typename T, typename KeyType, bool Shared>
MultiDimension<T, KeyType, Shared>::MultiDimension(const key_type& labels)
    : Base(labels)
    , _max_stats_count(FLAGS_max_multi_dimension_stats_count) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename KeyType, bool Shared>
MultiDimension<T, KeyType, Shared>::MultiDimension(const butil::StringPiece& name,
                                           const key_type& labels)
    : MultiDimension(labels) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename KeyType, bool Shared>
MultiDimension<T, KeyType, Shared>::MultiDimension(const butil::StringPiece& prefix,
                                           const butil::StringPiece& name,
                                           const key_type& labels)
    : MultiDimension(labels) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename KeyType, bool Shared>
MultiDimension<T, KeyType, Shared>::~MultiDimension() { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename KeyType, bool Shared>
size_t MultiDimension<T, KeyType, Shared>::init_flatmap(MetricMap& bg) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename KeyType, bool Shared>
size_t MultiDimension<T, KeyType, Shared>::count_stats() { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename KeyType, bool Shared>
template <typename K>
void MultiDimension<T, KeyType, Shared>::delete_stats(const K& labels_value) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename KeyType, bool Shared>
void MultiDimension<T, KeyType, Shared>::delete_stats() { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename KeyType, bool Shared>
void MultiDimension<T, KeyType, Shared>::list_stats(std::vector<key_type>* names) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename KeyType, bool Shared>
template <typename K>
typename MultiDimension<T, KeyType, Shared>::value_ptr_type
MultiDimension<T, KeyType, Shared>::get_stats_impl(const K& labels_value) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename KeyType, bool Shared>
template <typename K>
typename MultiDimension<T, KeyType, Shared>::value_ptr_type
MultiDimension<T, KeyType, Shared>::get_stats_impl(
    const K& labels_value, STATS_OP stats_op, bool* do_write) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename KeyType, bool Shared>
void MultiDimension<T, KeyType, Shared>::clear_stats() { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename KeyType, bool Shared>
template <typename K>
bool MultiDimension<T, KeyType, Shared>::has_stats(const K& labels_value) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename KeyType, bool Shared>
template <typename U>
typename std::enable_if<!butil::is_same<LatencyRecorder, U>::value, size_t>::type
MultiDimension<T, KeyType, Shared>::dump_impl(Dumper* dumper, const DumpOptions* options) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename KeyType, bool Shared>
template <typename U>
typename std::enable_if<butil::is_same<LatencyRecorder, U>::value, size_t>::type
MultiDimension<T, KeyType, Shared>::dump_impl(Dumper* dumper, const DumpOptions*) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename KeyType, bool Shared>
void MultiDimension<T, KeyType, Shared>::make_dump_key(std::ostream& os, const key_type& labels_value,
                                               const std::string& suffix, int quantile) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename KeyType, bool Shared>
void MultiDimension<T, KeyType, Shared>::make_labels_kvpair_string(
    std::ostream& os, const key_type& labels_value, int quantile) { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename KeyType, bool Shared>
template <typename K>
bool MultiDimension<T, KeyType, Shared>::is_valid_lables_value(const K& labels_value) const { __builtin_trap() /* STUB: not implemented */; }

template <typename T, typename KeyType, bool Shared>
void MultiDimension<T, KeyType, Shared>::describe(std::ostream& os) { __builtin_trap() /* STUB: not implemented */; }

} // namespace bvar

#endif // BVAR_MULTI_DIMENSION_INL_H
