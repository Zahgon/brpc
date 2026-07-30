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


#ifndef BUTIL_SHARED_OBJECT_H
#define BUTIL_SHARED_OBJECT_H

#include "butil/intrusive_ptr.hpp"                   // butil::intrusive_ptr
#include "butil/atomicops.h"


namespace butil {

// Inherit this class to be intrusively shared. Comparing to shared_ptr,
// intrusive_ptr saves one malloc (for shared_count) and gets better cache
// locality when the ref/deref are frequent, in the cost of lack of weak_ptr
// and worse interface.
class SharedObject {
friend void intrusive_ptr_add_ref(SharedObject*);
friend void intrusive_ptr_release(SharedObject*);

public:
    SharedObject() : _nref(0) { __builtin_trap() /* STUB: not implemented */; }
    int ref_count() const { __builtin_trap() /* STUB: not implemented */; }
    
    // Add ref and returns the ref_count seen before added.
    // The effect is basically same as butil::intrusive_ptr<T>(obj).detach()
    // except that the latter one does not return the seen ref_count which is
    // useful in some scenarios.
    int AddRefManually()
    { __builtin_trap() /* STUB: not implemented */; }

    // Remove one ref, if the ref_count hit zero, delete this object.
    // Same as butil::intrusive_ptr<T>(obj, false).reset(NULL)
    void RemoveRefManually() { __builtin_trap() /* STUB: not implemented */; }

protected:
    virtual ~SharedObject() { __builtin_trap() /* STUB: not implemented */; }
private:
    butil::atomic<int> _nref;
};

inline void intrusive_ptr_add_ref(SharedObject* obj) { __builtin_trap() /* STUB: not implemented */; }

inline void intrusive_ptr_release(SharedObject* obj) { __builtin_trap() /* STUB: not implemented */; }

} // namespace butil


#endif // BUTIL_SHARED_OBJECT_H
