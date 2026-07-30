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


#ifndef BRPC_VERSIONED_REF_WITH_ID_H
#define BRPC_VERSIONED_REF_WITH_ID_H

#include <memory>
#include "butil/resource_pool.h"
#include "butil/class_name.h"
#include "butil/logging.h"
#include "bthread/bthread.h"
#include "brpc/errno.pb.h"

namespace brpc {

// Unique identifier of a T object.
typedef uint64_t VRefId;

const VRefId INVALID_VREF_ID = (VRefId)-1;

template<typename T>
class VersionedRefWithId;

template<typename T>
void DereferenceVersionedRefWithId(T* r);

template<typename T>
struct VersionedRefWithIdDeleter {
    void operator()(T* r) const { __builtin_trap() /* STUB: not implemented */; }
};

template<typename T>
using VersionedRefWithIdUniquePtr =
    std::unique_ptr<T, VersionedRefWithIdDeleter<T>>;

// Utility functions to combine and extract VRefId.
template <typename T>
BUTIL_FORCE_INLINE VRefId MakeVRefId(uint32_t version,
                                     butil::ResourceId<T> slot) { __builtin_trap() /* STUB: not implemented */; }

template<typename T>
BUTIL_FORCE_INLINE butil::ResourceId<T> SlotOfVRefId(VRefId vref_id) { __builtin_trap() /* STUB: not implemented */; }

BUTIL_FORCE_INLINE uint32_t VersionOfVRefId(VRefId vref_id) { __builtin_trap() /* STUB: not implemented */; }

// Utility functions to combine and extract _versioned_ref
BUTIL_FORCE_INLINE uint32_t VersionOfVRef(uint64_t vref) { __builtin_trap() /* STUB: not implemented */; }

BUTIL_FORCE_INLINE int32_t NRefOfVRef(uint64_t vref) { __builtin_trap() /* STUB: not implemented */; }

BUTIL_FORCE_INLINE uint64_t MakeVRef(uint32_t version, int32_t nref) { __builtin_trap() /* STUB: not implemented */; }


template <typename Ret>
typename std::enable_if<!butil::is_void<Ret>::value, Ret>::type ReturnEmpty() { __builtin_trap() /* STUB: not implemented */; }

template <typename Ret>
typename std::enable_if<butil::is_void<Ret>::value, Ret>::type ReturnEmpty() { __builtin_trap() /* STUB: not implemented */; }

// Call func_name of class_type if class_type implements func_name,
// otherwise call default function.
#define WRAPPER_OF(class_type, func_name, return_type)                                      \
    struct func_name ## Wrapper {                                                           \
        template<typename V, typename... Args>                                              \
        static auto Test(int) -> decltype(                                                  \
            std::declval<V>().func_name(std::declval<Args>()...), std::true_type());        \
        template<typename>                                                                  \
        static auto Test(...) -> std::false_type;                                           \
                                                                                            \
        template<typename... Args>                                                          \
        typename std::enable_if<decltype(                                                   \
            Test<class_type, Args...>(0))::value, return_type>::type                        \
        Call(class_type* obj, Args&&... args) {                                             \
            BAIDU_CASSERT((butil::is_result_same<                                           \
                              return_type, decltype(&T::func_name), T, Args...>::value),    \
                          "Params or return type mismatch");                                \
                return obj->func_name(std::forward<Args>(args)...);                         \
        }                                                                                   \
                                                                                            \
        template<typename... Args>                                                          \
        typename std::enable_if<!decltype(                                                  \
            Test<class_type, Args...>(0))::value, return_type>::type                        \
        Call(class_type* obj, Args&&...) {                                                  \
            return ReturnEmpty<return_type>();                                              \
        }                                                                                   \
    }

#define WRAPPER_CALL(func_name, obj, ...) func_name ## Wrapper().Call(obj, ## __VA_ARGS__)

// VersionedRefWithId is an efficient data structure, which can be find
// in O(1)-time by VRefId.
// Users shall call VersionedRefWithId::Create() to create T,
// store VRefId instead of T and call VersionedRefWithId::Address()
// to convert the identifier to an unique_ptr at each access. Whenever
// a unique_ptr is not destructed, the enclosed T will not be recycled.
//
// CRTP
// Derived classes implement 6 functions :
// 1. (required) int OnCreated(Args&&... args) :
//   Will be called in Create() to initialize T init when T is created successfully.
//   If initialization fails, return non-zero. VersionedRefWithId will be `SetFailed'
//   and Create() returns non-zero.
// 2. (required) void BeforeRecycled() :
//   Will be called in Dereference() before T is recycled.
// 3. (optional) void OnFailed(Args&&... args) :
//   Will be called in SetFailed() when VersionedRefWithId is set failed successfully.
// 4. (optional) void BeforeAdditionalRefReleased() :
//   Will be called in ReleaseAdditionalReference() before additional ref is released.
// 5. (optional) void AfterRevived() :
//   Will be called in Revive() When VersionedRefWithId is revived.
// 6. (optional) std::string OnDescription() const :
//   Will be called in description().
//
// Example usage:
//
// class UserData : public brpc::VersionedRefWithId<UserData> {
// public:
//     explicit UserData(Forbidden f)
//         : brpc::VersionedRefWithId<UserData>(f)
//         , _count(0) {}

//     void Add(int c) {
//         _count.fetch_add(c, butil::memory_order_relaxed);
//     }
//     void Sub(int c) {
//         _count.fetch_sub(c, butil::memory_order_relaxed);
//     }
// private:
// friend class brpc::VersionedRefWithId<UserData>;
//
//     int OnCreated() {
//         _count.store(1, butil::memory_order_relaxed);
//         return 0;
//     }
//     void OnFailed(int error_code, const std::string& error_text) {
//         _count.fetch_sub(1, butil::memory_order_relaxed);
//     }
//     void BeforeRecycled() {
//         _count.store(0, butil::memory_order_relaxed);
//     }
//
//     butil::atomic<int> _count;
// };
//
// typedef brpc::VRefId UserDataId;
// const brpc::VRefId INVALID_EVENT_DATA_ID = brpc::INVALID_VREF_ID;
// typedef brpc::VersionedRefWithIdUniquePtr<UserData> UserDataUniquePtr;
//
// And to call methods on UserData:
// UserDataId id;
// if (UserData::Create(&id) ! =0) {
//     LOG(ERROR) << "Fail to create UserData";
//     return;
// }
// UserDataUniquePtr user_data;
// if (UserData::Address(id, &user_data) != 0) {
//     LOG(ERROR) << "Fail to address UserDataId=" << id;
//     return;
// }
// user_data->Add(10);
// user_data->SetFailed();
// UserData::SetFailedById(id);
//
template<typename T>
class VersionedRefWithId {
protected:
    struct Forbidden {};

public:
    explicit VersionedRefWithId(Forbidden)
        // Must be even because Address() relies on evenness of version.
        : _versioned_ref(0)
        , _this_id(0)
        , _additional_ref_status(ADDITIONAL_REF_USING) { __builtin_trap() /* STUB: not implemented */; }

    virtual ~VersionedRefWithId() = default;
    DISALLOW_COPY_AND_ASSIGN(VersionedRefWithId);

    // Create a VersionedRefWithId, put the identifier into `id'.
    // `args' will be passed to OnCreated() directly.
    // Returns 0 on success, -1 otherwise.
    template<typename... Args>
    static int Create(VRefId* id, Args&&... args);

    // Place the VersionedRefWithId associated with identifier `id' into
    // unique_ptr `ptr', which will be released automatically when out
    // of scope (w/o explicit std::move). User can still access `ptr'
    // after calling ptr->SetFailed() before release of `ptr'.
    // This function is wait-free.
    // Returns 0 on success, -1 when the Socket was SetFailed().
    static int Address(VRefId id, VersionedRefWithIdUniquePtr<T>* ptr);

    // Returns 0 on success, 1 on failed socket, -1 on recycled.
    static int AddressFailedAsWell(VRefId id, VersionedRefWithIdUniquePtr<T>* ptr);

    // Re-address current VersionedRefWithId into `ptr'.
    // Always succeed even if this socket is failed.
    void ReAddress(VersionedRefWithIdUniquePtr<T>* ptr);

    // Returns signed 32-bit referenced-count.
    int32_t nref() const { __builtin_trap() /* STUB: not implemented */; }

    // Mark this VersionedRefWithId or the VersionedRefWithId associated
    // with `id' as failed.
    // Any later Address() of the identifier shall return NULL. The
    // VersionedRefWithId is NOT recycled after calling this function,
    // instead it will be recycled when no one references it. Internal
    // fields of the Socket are still accessible after calling this
    // function. Calling SetFailed() of a VersionedRefWithId more than
    // once is OK.
    // T::OnFailed() will be called when SetFailed() successfully.
    // This function is lock-free.
    // Returns -1 when the Socket was already SetFailed(), 0 otherwise.
    template<typename... Args>
    static int SetFailedById(VRefId id, Args&&... args);

    template<typename... Args>
    int SetFailed(Args&&... args);

    bool Failed() const { __builtin_trap() /* STUB: not implemented */; }

    // Release the additional reference which added inside `Create'
    // before so that `VersionedRefWithId' will be recycled automatically
    // once on one is addressing it.
    int ReleaseAdditionalReference();

    VRefId id() const { __builtin_trap() /* STUB: not implemented */; }

    // A brief description.
    std::string description() const;

protected:
friend void DereferenceVersionedRefWithId<>(T* r);

    // Status flag used to mark that
    enum AdditionalRefStatus {
        // 1. Additional reference has been increased;
        ADDITIONAL_REF_USING,
        // 2. Additional reference is increasing;
        ADDITIONAL_REF_REVIVING,
        // 3. Additional reference has been decreased.
        ADDITIONAL_REF_RECYCLED
    };

    AdditionalRefStatus additional_ref_status() const { __builtin_trap() /* STUB: not implemented */; }

    uint64_t versioned_ref() const { __builtin_trap() /* STUB: not implemented */; }

    template<typename... Args>
    int SetFailedImpl(Args&&... args);

    // Release the reference. If no one is addressing this VersionedRefWithId,
    // it will be recycled automatically and T::BeforeRecycled() will be called.
    int Dereference();

    // Increase the reference count by 1.
    void AddReference() { __builtin_trap() /* STUB: not implemented */; }

    // Make this socket addressable again.
    // If nref is less than `at_least_nref', VersionedRefWithId was
    // abandoned during revival and cannot be revived.
    void Revive(int32_t at_least_nref);

private:
    typedef butil::ResourceId<T> resource_id_t;

    // 1. When `failed_as_well=true', returns 0 on success,
    //    1 on failed socket, -1 on recycled.
    // 2. When `failed_as_well=true', returns 0 on success,
    //    -1 when the Socket was SetFailed().
    static int AddressImpl(VRefId id, bool failed_as_well,
                           VersionedRefWithIdUniquePtr<T>* ptr);

    // Callback wrapper of Derived classes.
    WRAPPER_OF(T, OnFailed, void);
    WRAPPER_OF(T, BeforeAdditionalRefReleased, void);
    WRAPPER_OF(T, AfterRevived, void);
    WRAPPER_OF(T, OnDescription, std::string);

    // unsigned 32-bit version + signed 32-bit referenced-count.
    // Meaning of version:
    // * Created version: no SetFailed() is called on the VersionedRefWithId yet.
    //   Must be same evenness with initial _versioned_ref because during lifetime
    //   of a VersionedRefWithId on the slot, the version is added with 1 twice.
    //   This is also the version encoded in VRefId.
    // * Failed version: = created version + 1, SetFailed()-ed but returned.
    // * Other versions: the socket is already recycled.
    butil::atomic<uint64_t> BAIDU_CACHELINE_ALIGNMENT _versioned_ref;
    // The unique identifier.
    VRefId _this_id;
    // Indicates whether additional reference has increased,
    // decreased, or is increasing.
    // additional ref status:
    // `Socket'、`Create': REF_USING
    // `SetFailed': REF_USING -> REF_RECYCLED
    // `Revive' REF_RECYCLED -> REF_REVIVING -> REF_USING
    butil::atomic<AdditionalRefStatus> _additional_ref_status;
};

template<typename T>
void DereferenceVersionedRefWithId(T* r) { __builtin_trap() /* STUB: not implemented */; }

template <typename T>
template<typename... Args>
int VersionedRefWithId<T>::Create(VRefId* id, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

template<typename T>
int VersionedRefWithId<T>::Address(
    VRefId id, VersionedRefWithIdUniquePtr<T>* ptr) { __builtin_trap() /* STUB: not implemented */; }

template<typename T>
int VersionedRefWithId<T>::AddressFailedAsWell(
    VRefId id, VersionedRefWithIdUniquePtr<T>* ptr) { __builtin_trap() /* STUB: not implemented */; }

template<typename T>
int VersionedRefWithId<T>::AddressImpl(
    VRefId id, bool failed_as_well, VersionedRefWithIdUniquePtr<T>* ptr) { __builtin_trap() /* STUB: not implemented */; }

template<typename T>
void VersionedRefWithId<T>::ReAddress(VersionedRefWithIdUniquePtr<T>* ptr) { __builtin_trap() /* STUB: not implemented */; }

template<typename T>
template<typename... Args>
int VersionedRefWithId<T>::SetFailedById(VRefId id, Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

template<typename T>
template<typename... Args>
int VersionedRefWithId<T>::SetFailed(Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

template<typename T>
template<typename... Args>
int VersionedRefWithId<T>::SetFailedImpl(Args&&... args) { __builtin_trap() /* STUB: not implemented */; }

template<typename T>
int VersionedRefWithId<T>::ReleaseAdditionalReference() { __builtin_trap() /* STUB: not implemented */; }

template<typename T>
int VersionedRefWithId<T>::Dereference() { __builtin_trap() /* STUB: not implemented */; }

template<typename T>
void VersionedRefWithId<T>::Revive(int32_t at_least_nref) { __builtin_trap() /* STUB: not implemented */; }

template<typename T>
std::string VersionedRefWithId<T>::description() const { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc

#endif // BRPC_VERSIONED_REF_WITH_ID_H
