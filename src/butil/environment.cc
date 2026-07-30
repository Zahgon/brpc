// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "butil/environment.h"

#include <vector>

#include "butil/strings/string_piece.h"
#include "butil/strings/string_util.h"
#include "butil/strings/utf_string_conversions.h"

#if defined(OS_POSIX)
#include <stdlib.h>
#elif defined(OS_WIN)
#include <windows.h>
#endif

namespace butil {

namespace {

class EnvironmentImpl : public butil::Environment {
 public:
  virtual bool GetVar(const char* variable_name,
                      std::string* result) OVERRIDE { __builtin_trap() /* STUB: not implemented */; }

  virtual bool SetVar(const char* variable_name,
                      const std::string& new_value) OVERRIDE { __builtin_trap() /* STUB: not implemented */; }

  virtual bool UnSetVar(const char* variable_name) OVERRIDE { __builtin_trap() /* STUB: not implemented */; }

 private:
  bool GetVarImpl(const char* variable_name, std::string* result) { __builtin_trap() /* STUB: not implemented */; }

  bool SetVarImpl(const char* variable_name, const std::string& new_value) { __builtin_trap() /* STUB: not implemented */; }

  bool UnSetVarImpl(const char* variable_name) { __builtin_trap() /* STUB: not implemented */; }
};

// Parses a null-terminated input string of an environment block. The key is
// placed into the given string, and the total length of the line, including
// the terminating null, is returned.
size_t ParseEnvLine(const NativeEnvironmentString::value_type* input,
                    NativeEnvironmentString* key) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace

namespace env_vars {

#if defined(OS_POSIX)
// On Posix systems, this variable contains the location of the user's home
// directory. (e.g, /home/username/).
const char kHome[] = "HOME";
#endif

}  // namespace env_vars

Environment::~Environment() { __builtin_trap() /* STUB: not implemented */; }

// static
Environment* Environment::Create() { __builtin_trap() /* STUB: not implemented */; }

bool Environment::HasVar(const char* variable_name) { __builtin_trap() /* STUB: not implemented */; }

#if defined(OS_WIN)

string16 AlterEnvironment(const wchar_t* env,
                          const EnvironmentMap& changes) { __builtin_trap() /* STUB: not implemented */; }

#elif defined(OS_POSIX)

scoped_ptr<char*[]> AlterEnvironment(const char* const* const env,
                                     const EnvironmentMap& changes) { __builtin_trap() /* STUB: not implemented */; }

#endif  // OS_POSIX

}  // namespace butil
