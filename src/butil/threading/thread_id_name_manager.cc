// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/threading/thread_id_name_manager.h"

#include <stdlib.h>
#include <string.h>

#include "butil/logging.h"
#include "butil/memory/singleton.h"
#include "butil/strings/string_util.h"

namespace butil {
namespace {

static const char kDefaultName[] = "";
static std::string* g_default_name;

}

ThreadIdNameManager::ThreadIdNameManager()
    : main_process_name_(NULL),
      main_process_id_(kInvalidThreadId) { __builtin_trap() /* STUB: not implemented */; }

ThreadIdNameManager::~ThreadIdNameManager() { __builtin_trap() /* STUB: not implemented */; }

ThreadIdNameManager* ThreadIdNameManager::GetInstance() { __builtin_trap() /* STUB: not implemented */; }

const char* ThreadIdNameManager::GetDefaultInternedString() { __builtin_trap() /* STUB: not implemented */; }

void ThreadIdNameManager::RegisterThread(PlatformThreadHandle::Handle handle,
                                         PlatformThreadId id) { __builtin_trap() /* STUB: not implemented */; }

void ThreadIdNameManager::SetName(PlatformThreadId id, const char* name) { __builtin_trap() /* STUB: not implemented */; }

const char* ThreadIdNameManager::GetName(PlatformThreadId id) { __builtin_trap() /* STUB: not implemented */; }

void ThreadIdNameManager::RemoveName(PlatformThreadHandle::Handle handle,
                                     PlatformThreadId id) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
