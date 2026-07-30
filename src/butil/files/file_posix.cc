// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/files/file.h"

#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#include "butil/files/file_path.h"
#include "butil/logging.h"
#include "butil/posix/eintr_wrapper.h"
#include "butil/strings/utf_string_conversions.h"
#include "butil/threading/thread_restrictions.h"

#if defined(OS_ANDROID)
#include "butil/os_compat_android.h"
#endif

namespace butil {

// Make sure our Whence mappings match the system headers.
COMPILE_ASSERT(File::FROM_BEGIN   == SEEK_SET &&
               File::FROM_CURRENT == SEEK_CUR &&
               File::FROM_END     == SEEK_END, whence_matches_system);

namespace {

#if defined(OS_BSD) || defined(OS_MACOSX) || defined(OS_NACL)
static int CallFstat(int fd, stat_wrapper_t *sb) { __builtin_trap() /* STUB: not implemented */; }
#else
static int CallFstat(int fd, stat_wrapper_t *sb) { __builtin_trap() /* STUB: not implemented */; }
#endif

// NaCl doesn't provide the following system calls, so either simulate them or
// wrap them in order to minimize the number of #ifdef's in this file.
#if !defined(OS_NACL)
static bool IsOpenAppend(PlatformFile file) { __builtin_trap() /* STUB: not implemented */; }

static int CallFtruncate(PlatformFile file, int64_t length) { __builtin_trap() /* STUB: not implemented */; }

static int CallFsync(PlatformFile file) { __builtin_trap() /* STUB: not implemented */; }

static int CallFutimes(PlatformFile file, const struct timeval times[2]) { __builtin_trap() /* STUB: not implemented */; }

static File::Error CallFctnlFlock(PlatformFile file, bool do_lock) { __builtin_trap() /* STUB: not implemented */; }
#else  // defined(OS_NACL)

static bool IsOpenAppend(PlatformFile file) { __builtin_trap() /* STUB: not implemented */; }

static int CallFtruncate(PlatformFile file, int64_t length) { __builtin_trap() /* STUB: not implemented */; }

static int CallFsync(PlatformFile file) { __builtin_trap() /* STUB: not implemented */; }

static int CallFutimes(PlatformFile file, const struct timeval times[2]) { __builtin_trap() /* STUB: not implemented */; }

static File::Error CallFctnlFlock(PlatformFile file, bool do_lock) { __builtin_trap() /* STUB: not implemented */; }
#endif  // defined(OS_NACL)

}  // namespace

void File::Info::FromStat(const stat_wrapper_t& stat_info) { __builtin_trap() /* STUB: not implemented */; }

// NaCl doesn't implement system calls to open files directly.
#if !defined(OS_NACL)
// TODO(erikkay): does it make sense to support FLAG_EXCLUSIVE_* here?
void File::InitializeUnsafe(const FilePath& name, uint32_t flags) { __builtin_trap() /* STUB: not implemented */; }
#endif  // !defined(OS_NACL)

bool File::IsValid() const { __builtin_trap() /* STUB: not implemented */; }

PlatformFile File::GetPlatformFile() const { __builtin_trap() /* STUB: not implemented */; }

PlatformFile File::TakePlatformFile() { __builtin_trap() /* STUB: not implemented */; }

void File::Close() { __builtin_trap() /* STUB: not implemented */; }

int64_t File::Seek(Whence whence, int64_t offset) { __builtin_trap() /* STUB: not implemented */; }

int File::Read(int64_t offset, char* data, int size) { __builtin_trap() /* STUB: not implemented */; }

int File::ReadAtCurrentPos(char* data, int size) { __builtin_trap() /* STUB: not implemented */; }

int File::ReadNoBestEffort(int64_t offset, char* data, int size) { __builtin_trap() /* STUB: not implemented */; }

int File::ReadAtCurrentPosNoBestEffort(char* data, int size) { __builtin_trap() /* STUB: not implemented */; }

int File::Write(int64_t offset, const char* data, int size) { __builtin_trap() /* STUB: not implemented */; }

int File::WriteAtCurrentPos(const char* data, int size) { __builtin_trap() /* STUB: not implemented */; }

int File::WriteAtCurrentPosNoBestEffort(const char* data, int size) { __builtin_trap() /* STUB: not implemented */; }

int64_t File::GetLength() { __builtin_trap() /* STUB: not implemented */; }

bool File::SetLength(int64_t length) { __builtin_trap() /* STUB: not implemented */; }

bool File::Flush() { __builtin_trap() /* STUB: not implemented */; }

bool File::SetTimes(Time last_access_time, Time last_modified_time) { __builtin_trap() /* STUB: not implemented */; }

bool File::GetInfo(Info* info) { __builtin_trap() /* STUB: not implemented */; }

File::Error File::Lock() { __builtin_trap() /* STUB: not implemented */; }

File::Error File::Unlock() { __builtin_trap() /* STUB: not implemented */; }

// Static.
File::Error File::OSErrorToFileError(int saved_errno) { __builtin_trap() /* STUB: not implemented */; }

void File::SetPlatformFile(PlatformFile file) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace butil
