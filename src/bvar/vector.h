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

// Date: Sun Sep 20 12:25:11 CST 2015

#ifndef  BVAR_VECTOR_H
#define  BVAR_VECTOR_H

#include <ostream>
#include <gflags/gflags_declare.h>

namespace bvar {

DECLARE_bool(quote_vector);

// Data inside a Vector will be plotted in a same graph.
template <typename T, size_t N>
class Vector {
public:
    static const size_t WIDTH = N;

    Vector() { __builtin_trap() /* STUB: not implemented */; }
    
    Vector(const T& initial_value) { __builtin_trap() /* STUB: not implemented */; }
    
    void operator+=(const Vector& rhs) { __builtin_trap() /* STUB: not implemented */; }
    
    void operator-=(const Vector& rhs) { __builtin_trap() /* STUB: not implemented */; }

    template <typename S>
    void operator*=(const S& scalar) { __builtin_trap() /* STUB: not implemented */; }

    template <typename S>
    void operator/=(const S& scalar) { __builtin_trap() /* STUB: not implemented */; }

    bool operator==(const Vector& rhs) const { __builtin_trap() /* STUB: not implemented */; }

    bool operator!=(const Vector& rhs) const { __builtin_trap() /* STUB: not implemented */; }
    
    T& operator[](int index) { __builtin_trap() /* STUB: not implemented */; }
    const T& operator[](int index) const { __builtin_trap() /* STUB: not implemented */; }

private:
    T _data[N];
};

template <typename T, size_t N>
std::ostream& operator<<(std::ostream& os, const Vector<T, N>& vec) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
struct is_vector : public butil::false_type {};

template <typename T, size_t N>
struct is_vector<Vector<T,N> > : public butil::true_type {};

}  // namespace bvar

#endif  //BVAR_VECTOR_H
