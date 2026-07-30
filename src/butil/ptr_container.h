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

// Date: Fri Sep  7 12:15:23 CST 2018

#ifndef BUTIL_PTR_CONTAINER_H
#define BUTIL_PTR_CONTAINER_H

namespace butil {

// Manage lifetime of a pointer. The key difference between PtrContainer and
// unique_ptr is that PtrContainer can be copied and the pointer inside is
// deeply copied or constructed on-demand.
template <typename T>
class PtrContainer {
public:
    PtrContainer() : _ptr(NULL) { __builtin_trap() /* STUB: not implemented */; }

    explicit PtrContainer(T* obj) : _ptr(obj) { __builtin_trap() /* STUB: not implemented */; }

    ~PtrContainer() { __builtin_trap() /* STUB: not implemented */; }

    PtrContainer(const PtrContainer& rhs)
        : _ptr(rhs._ptr ? new T(*rhs._ptr) : NULL) { __builtin_trap() /* STUB: not implemented */; }
    
    void operator=(const PtrContainer& rhs) { __builtin_trap() /* STUB: not implemented */; }

    T* get() const { __builtin_trap() /* STUB: not implemented */; }

    void reset(T* ptr) { __builtin_trap() /* STUB: not implemented */; }

    operator void*() const { __builtin_trap() /* STUB: not implemented */; }

    explicit operator bool() const { __builtin_trap() /* STUB: not implemented */; }

    T& operator*() const { __builtin_trap() /* STUB: not implemented */; }

    T* operator->() const { __builtin_trap() /* STUB: not implemented */; }

private:
    T* _ptr;
};

}  // namespace butil

#endif  // BUTIL_PTR_CONTAINER_H
