// Copyright (c) 2010 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/threading/simple_thread.h"

#include "butil/logging.h"
#include "butil/strings/string_number_conversions.h"
#include "butil/threading/platform_thread.h"
#include "butil/threading/thread_restrictions.h"

namespace butil {

SimpleThread::SimpleThread(const std::string& name_prefix)
    : name_prefix_(name_prefix), name_(name_prefix),
      thread_(), event_(true, false), tid_(0), joined_(false) { __builtin_trap() /* STUB: not implemented */; }

SimpleThread::SimpleThread(const std::string& name_prefix,
                           const Options& options)
    : name_prefix_(name_prefix), name_(name_prefix), options_(options),
      thread_(), event_(true, false), tid_(0), joined_(false) { __builtin_trap() /* STUB: not implemented */; }

SimpleThread::~SimpleThread() { __builtin_trap() /* STUB: not implemented */; }

void SimpleThread::Start() { __builtin_trap() /* STUB: not implemented */; }

void SimpleThread::Join() { __builtin_trap() /* STUB: not implemented */; }

bool SimpleThread::HasBeenStarted() { __builtin_trap() /* STUB: not implemented */; }

void SimpleThread::ThreadMain() { __builtin_trap() /* STUB: not implemented */; }

DelegateSimpleThread::DelegateSimpleThread(Delegate* delegate,
                                           const std::string& name_prefix)
    : SimpleThread(name_prefix),
      delegate_(delegate) { __builtin_trap() /* STUB: not implemented */; }

DelegateSimpleThread::DelegateSimpleThread(Delegate* delegate,
                                           const std::string& name_prefix,
                                           const Options& options)
    : SimpleThread(name_prefix, options),
      delegate_(delegate) { __builtin_trap() /* STUB: not implemented */; }

DelegateSimpleThread::~DelegateSimpleThread() { __builtin_trap() /* STUB: not implemented */; }

void DelegateSimpleThread::Run() { __builtin_trap() /* STUB: not implemented */; }

DelegateSimpleThreadPool::DelegateSimpleThreadPool(
    const std::string& name_prefix,
    int num_threads)
    : name_prefix_(name_prefix),
      num_threads_(num_threads),
      dry_(true, false) { __builtin_trap() /* STUB: not implemented */; }

DelegateSimpleThreadPool::~DelegateSimpleThreadPool() { __builtin_trap() /* STUB: not implemented */; }

void DelegateSimpleThreadPool::Start() { __builtin_trap() /* STUB: not implemented */; }

void DelegateSimpleThreadPool::JoinAll() { __builtin_trap() /* STUB: not implemented */; }

void DelegateSimpleThreadPool::AddWork(Delegate* delegate, int repeat_count) { __builtin_trap() /* STUB: not implemented */; }

void DelegateSimpleThreadPool::Run() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
