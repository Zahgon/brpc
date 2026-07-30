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

// bthread - An M:N threading library to make applications more concurrent.

// Date: Sun Aug  3 12:46:15 CST 2014

#include <deque>
#include "butil/logging.h"
#include "bthread/butex.h"                       // butex_*
#include "bthread/mutex.h"
#include "bthread/list_of_abafree_id.h"
#include "butil/resource_pool.h"
#include "bthread/bthread.h"

namespace bthread {

// This queue reduces the chance to allocate memory for deque
template <typename T, int N>
class SmallQueue {
public:
    SmallQueue() : _begin(0), _size(0), _full(NULL) { __builtin_trap() /* STUB: not implemented */; }
    
    void push(const T& val) { __builtin_trap() /* STUB: not implemented */; }
    bool pop(T* val) { __builtin_trap() /* STUB: not implemented */; }
    bool empty() const { __builtin_trap() /* STUB: not implemented */; }

    size_t size() const { __builtin_trap() /* STUB: not implemented */; }

    void clear() { __builtin_trap() /* STUB: not implemented */; }

    ~SmallQueue() { __builtin_trap() /* STUB: not implemented */; }
    
private:
    DISALLOW_COPY_AND_ASSIGN(SmallQueue);
    
    int _begin;
    int _size;
    T _c[N];
    std::deque<T>* _full;
};

struct PendingError {
    bthread_id_t id;
    int error_code;
    std::string error_text;
    const char *location;

    PendingError() : id(INVALID_BTHREAD_ID), error_code(0), location(NULL) { __builtin_trap() /* STUB: not implemented */; }
};

struct BAIDU_CACHELINE_ALIGNMENT Id {
    // first_ver ~ locked_ver - 1: unlocked versions
    // locked_ver: locked
    // unlockable_ver: locked and about to be destroyed
    // contended_ver: locked and contended
    uint32_t first_ver;
    uint32_t locked_ver;
    FastPthreadMutex mutex;
    void* data;
    int (*on_error)(bthread_id_t, void*, int);
    int (*on_error2)(bthread_id_t, void*, int, const std::string&);
    const char *lock_location;
    uint32_t* butex;
    uint32_t* join_butex;
    SmallQueue<PendingError, 2> pending_q;
    
    Id() {
        // Although value of the butex(as version part of bthread_id_t)
        // does not matter, we set it to 0 to make program more deterministic.
        butex = bthread::butex_create_checked<uint32_t>();
        join_butex = bthread::butex_create_checked<uint32_t>();
        *butex = 0;
        *join_butex = 0;
    }

    ~Id() {
        bthread::butex_destroy(butex);
        bthread::butex_destroy(join_butex);
    }

    inline bool has_version(uint32_t id_ver) const {
        return id_ver >= first_ver && id_ver < locked_ver;
    }
    inline uint32_t contended_ver() const { return locked_ver + 1; }
    inline uint32_t unlockable_ver() const { return locked_ver + 2; }
    inline uint32_t last_ver() const { return unlockable_ver(); }
    
    // also the next "first_ver"
    inline uint32_t end_ver() const { return last_ver() + 1; }
};

BAIDU_CASSERT(sizeof(Id) % 64 == 0, sizeof_Id_must_align);

typedef butil::ResourceId<Id> IdResourceId;

inline bthread_id_t make_id(uint32_t version, IdResourceId slot) { __builtin_trap() /* STUB: not implemented */; }

inline IdResourceId get_slot(bthread_id_t id) { __builtin_trap() /* STUB: not implemented */; }

inline uint32_t get_version(bthread_id_t id) { __builtin_trap() /* STUB: not implemented */; }

inline bool id_exists_with_true_negatives(bthread_id_t id) { __builtin_trap() /* STUB: not implemented */; }
// required by unittest
uint32_t id_value(bthread_id_t id) { __builtin_trap() /* STUB: not implemented */; }

static int default_bthread_id_on_error(bthread_id_t id, void*, int) { __builtin_trap() /* STUB: not implemented */; }
static int default_bthread_id_on_error2(
    bthread_id_t id, void*, int, const std::string&) { __builtin_trap() /* STUB: not implemented */; }

void id_status(bthread_id_t id, std::ostream &os) { __builtin_trap() /* STUB: not implemented */; }

void id_pool_status(std::ostream &os) { __builtin_trap() /* STUB: not implemented */; }

struct IdTraits {
    static const size_t BLOCK_SIZE = 63;
    static const size_t MAX_ENTRIES = 100000;
    static const size_t INIT_GC_SIZE = 4096;
    static const bthread_id_t ID_INIT;
    static bool exists(bthread_id_t id)
    { __builtin_trap() /* STUB: not implemented */; }
};
const bthread_id_t IdTraits::ID_INIT = INVALID_BTHREAD_ID;

typedef ListOfABAFreeId<bthread_id_t, IdTraits> IdList;

struct IdResetter {
    explicit IdResetter(int ec, const std::string& et)
        : _error_code(ec), _error_text(et) { __builtin_trap() /* STUB: not implemented */; }
    void operator()(bthread_id_t & id) const { __builtin_trap() /* STUB: not implemented */; }
private:
    int _error_code;
    const std::string& _error_text;
};

size_t get_sizes(const bthread_id_list_t* list, size_t* cnt, size_t n) { __builtin_trap() /* STUB: not implemented */; }

const int ID_MAX_RANGE = 1024;

static int id_create_impl(
    bthread_id_t* id, void* data,
    int (*on_error)(bthread_id_t, void*, int),
    int (*on_error2)(bthread_id_t, void*, int, const std::string&)) { __builtin_trap() /* STUB: not implemented */; }

static int id_create_ranged_impl(
    bthread_id_t* id, void* data,
    int (*on_error)(bthread_id_t, void*, int),
    int (*on_error2)(bthread_id_t, void*, int, const std::string&),
    int range) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace bthread

extern "C" {

int bthread_id_create(
    bthread_id_t* id, void* data,
    int (*on_error)(bthread_id_t, void*, int)) { __builtin_trap() /* STUB: not implemented */; }

int bthread_id_create_ranged(bthread_id_t* id, void* data,
                             int (*on_error)(bthread_id_t, void*, int),
                             int range) { __builtin_trap() /* STUB: not implemented */; }

int bthread_id_lock_and_reset_range_verbose(
    bthread_id_t id, void **pdata, int range, const char *location) { __builtin_trap() /* STUB: not implemented */; }

int bthread_id_error_verbose(bthread_id_t id, int error_code, 
                             const char *location) { __builtin_trap() /* STUB: not implemented */; }

int bthread_id_about_to_destroy(bthread_id_t id) { __builtin_trap() /* STUB: not implemented */; }

int bthread_id_cancel(bthread_id_t id) { __builtin_trap() /* STUB: not implemented */; }

int bthread_id_join(bthread_id_t id) { __builtin_trap() /* STUB: not implemented */; }

int bthread_id_trylock(bthread_id_t id, void** pdata) { __builtin_trap() /* STUB: not implemented */; }

int bthread_id_lock_verbose(bthread_id_t id, void** pdata,
                            const char *location) { __builtin_trap() /* STUB: not implemented */; }

int bthread_id_unlock(bthread_id_t id) { __builtin_trap() /* STUB: not implemented */; }

int bthread_id_unlock_and_destroy(bthread_id_t id) { __builtin_trap() /* STUB: not implemented */; }

int bthread_id_list_init(bthread_id_list_t* list,
                         unsigned /*size*/,
                         unsigned /*conflict_size*/) { __builtin_trap() /* STUB: not implemented */; }

void bthread_id_list_destroy(bthread_id_list_t* list) { __builtin_trap() /* STUB: not implemented */; }

int bthread_id_list_add(bthread_id_list_t* list, bthread_id_t id) { __builtin_trap() /* STUB: not implemented */; }

int bthread_id_list_reset(bthread_id_list_t* list, int error_code) { __builtin_trap() /* STUB: not implemented */; }

void bthread_id_list_swap(bthread_id_list_t* list1, 
                          bthread_id_list_t* list2) { __builtin_trap() /* STUB: not implemented */; }

int bthread_id_list_reset_pthreadsafe(bthread_id_list_t* list, int error_code,
                                       pthread_mutex_t* mutex) { __builtin_trap() /* STUB: not implemented */; }

int bthread_id_list_reset_bthreadsafe(bthread_id_list_t* list, int error_code,
                                      bthread_mutex_t* mutex) { __builtin_trap() /* STUB: not implemented */; }

}  // extern "C"

int bthread_id_create2(
    bthread_id_t* id, void* data,
    int (*on_error)(bthread_id_t, void*, int, const std::string&)) { __builtin_trap() /* STUB: not implemented */; }

int bthread_id_create2_ranged(
    bthread_id_t* id, void* data,
    int (*on_error)(bthread_id_t, void*, int, const std::string&),
    int range) { __builtin_trap() /* STUB: not implemented */; }

int bthread_id_error2_verbose(bthread_id_t id, int error_code,
                              const std::string& error_text,
                              const char *location) { __builtin_trap() /* STUB: not implemented */; }

int bthread_id_list_reset2(bthread_id_list_t* list,
                           int error_code,
                           const std::string& error_text) { __builtin_trap() /* STUB: not implemented */; }

int bthread_id_list_reset2_pthreadsafe(bthread_id_list_t* list,
                                       int error_code,
                                       const std::string& error_text,
                                       pthread_mutex_t* mutex) { __builtin_trap() /* STUB: not implemented */; }

int bthread_id_list_reset2_bthreadsafe(bthread_id_list_t* list,
                                       int error_code,
                                       const std::string& error_text,
                                       bthread_mutex_t* mutex) { __builtin_trap() /* STUB: not implemented */; }
