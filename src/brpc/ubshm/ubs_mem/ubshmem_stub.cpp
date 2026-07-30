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

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/shm.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <stdbool.h>
#include "ubs_mem.h"

int ubsmem_init_attributes(ubsmem_options_t *ubsm_shmem_opts)
{ __builtin_trap() /* STUB: not implemented */; }

int ubsmem_initialize(const ubsmem_options_t *ubsm_shmem_opts)
{ __builtin_trap() /* STUB: not implemented */; }

int ubsmem_finalize(void)
{ __builtin_trap() /* STUB: not implemented */; }

int ubsmem_set_logger_level(int level)
{ __builtin_trap() /* STUB: not implemented */; }

int ubsmem_set_extern_logger(void (*func)(int level, const char *msg))
{ __builtin_trap() /* STUB: not implemented */; }

int ubsmem_lookup_regions(ubsmem_regions_t* regions)
{ __builtin_trap() /* STUB: not implemented */; }

int ubsmem_create_region(const char *region_name, size_t size, const ubsmem_region_attributes_t *reg_attr)
{ __builtin_trap() /* STUB: not implemented */; }


int ubsmem_destroy_region(const char *region_name)
{ __builtin_trap() /* STUB: not implemented */; }

int ubsmem_shmem_allocate(const char *region_name, const char *name, size_t size, mode_t mode, uint64_t flags)
{ __builtin_trap() /* STUB: not implemented */; }

int ubsmem_shmem_deallocate(const char *name)
{ __builtin_trap() /* STUB: not implemented */; }

int ubsmem_shmem_map(void *addr, size_t length, int prot, int flags, const char *name, off_t offset,
    void **local_ptr)
{ __builtin_trap() /* STUB: not implemented */; }

int ubsmem_shmem_unmap(void *local_ptr, size_t length)
{ __builtin_trap() /* STUB: not implemented */; }

int ubsmem_shmem_faults_register(shmem_faults_func register_func)
{ __builtin_trap() /* STUB: not implemented */; }

int ubsmem_local_nid_query(uint32_t *nid)
{ __builtin_trap() /* STUB: not implemented */; }