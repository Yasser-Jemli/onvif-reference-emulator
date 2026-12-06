# Coding style

This project is meant to be **read**, by contributors, by people learning ONVIF, and by companies building
on it. When in doubt, choose the version a newcomer understands fastest.

Formatting is automatic (`.clang-format`). Many other rules are checked by `.clang-tidy`. This document
explains the rules a tool cannot decide.

## 1. Language and tools

- **C++17**, no compiler extensions. It is supported by GCC ≥ 9, Clang ≥ 10, and MSVC 2019+.
- Code must build without warnings with `-Wall -Wextra -Wpedantic` (GCC/Clang) and `/W4` (MSVC). CI treats
  warnings as errors.
- Run `tools/format.sh` before committing. It uses the clang-format version pinned in
  `tools/requirements-dev.txt`. CI rejects unformatted code.

## 2. Naming

| Thing | Style | Example |
|---|---|---|
| Files | `snake_case` | `device_service.cpp`, `device_service.hpp` |
| Namespaces | `snake_case` | `onvif_emu::services::device` |
| Types (class, struct, enum, alias) | `PascalCase` | `DeviceModel`, `MediaProfile` |
| Functions and methods | `camelCase` | `getDeviceInformation()` |
| Variables and parameters | `camelCase` | `profileToken` |
| Private data members | `m_` + `camelCase` | `m_profiles` |
| Constants and enumerators | `k` + `PascalCase` | `kDefaultHttpPort`, `Encoding::kH264` |
| Macros (avoid them) | `UPPER_SNAKE_CASE`, prefixed | `ONVIF_EMU_ASSERT` |

**ONVIF names stay ONVIF names.** When a type or field mirrors the specification, keep the spec's
spelling inside our convention, so it can be searched in the spec: `VideoEncoderConfiguration`,
`profileToken`, `GetStreamUri` → `getStreamUri()`.

## 3. Files and namespaces

- One main class per file. The header is `.hpp`, the implementation is `.cpp`.
- Headers start with `#pragma once`.
- All code lives under the root namespace `onvif_emu`, then one nested namespace per layer or service,
  matching the folder: `src/services/media2/` → `onvif_emu::services::media2`.
- Include order, one group per block: the matching header, then the C++ standard library, then
  third-party libraries, then project headers. clang-format sorts within each group.
- Never write `using namespace` in a header.

Every source file starts with the licence header:

```cpp
// SPDX-License-Identifier: Apache-2.0
// Copyright (c) the onvif-reference-emulator contributors
```

## 4. Memory and resources

- **RAII always.** A resource (memory, file, socket, libxml2 document, GStreamer object) is owned by an
  object whose destructor releases it.
- **No `new` or `delete`** in normal code. Use `std::make_unique` and, only when ownership really is
  shared, `std::make_shared`.
- Raw pointers and references are **non-owning**: they observe, they never free.
- C library handles are wrapped once, in the layer that owns that library, for example
  `std::unique_ptr<xmlDoc, XmlDocDeleter>`. Nothing outside that layer sees the raw handle.

## 5. Error handling

| Situation | Mechanism |
|---|---|
| A client sent something invalid, or the operation is not allowed | Throw `soap::OnvifFault` with the spec's subcode (for example `ter:InvalidArgVal`, `ter:NoProfile`). The SOAP layer turns it into a SOAP fault. |
| A programming error (an invariant is broken) | `assert` in debug builds. Do not try to keep going. |
| Expected failure of an internal operation (file missing, port busy) | Return `std::optional`, or a result type, and handle it at the call site. |
| Startup failure that stops the program (invalid configuration file) | Throw an exception derived from `std::runtime_error`, such as `core::ConfigError`, with a message that tells the user what to fix. `main()` catches it, logs it, and exits with an error code. |
| A callback from a C library (libmicrohttpd, GStreamer) | Catch **every** exception at the callback entry point. No exception may cross into C code. |

Never swallow an error silently. Either handle it, or log it and pass it on.

## 6. Classes and functions

- Keep functions short and give them one job. A handler for one ONVIF operation should read like the
  spec text it implements.
- Mark single-argument constructors `explicit`.
- Mark member functions `const` when they do not modify the object.
- Prefer `enum class` over plain `enum`.
- Use `std::string_view` for read-only string parameters and `std::string` for owned strings.
- Use `auto` when the type is obvious from the right-hand side (`auto doc = XmlDocument::parse(...)`).
  Spell the type out when it helps the reader.
- Pass small values by value, larger ones by `const&`. Return by value and let the compiler optimise.

## 7. Concurrency

- Shared state is protected by a `std::mutex`, which is owned by the same class as the data.
- Use `std::lock_guard` or `std::scoped_lock`, never manual `lock()`/`unlock()`.
- Never hold a lock while doing I/O or calling into another component.
- Document at class level whether a class is thread-safe.

## 8. Comments and documentation

- Public classes and functions in headers get a short Doxygen comment (`///`) saying **what** they do
  and, when it is not obvious, **why**.
- When code implements a spec requirement, cite it, so reviewers can check it:

  ```cpp
  // ONVIF Profile T §7.7.1: device shall support at least two concurrent pull point subscriptions.
  ```

- Comments explain *why*. The code already says *what*. Delete comments that only repeat the code.
- `TODO` comments must point to an issue: `// TODO(#42): support SHA-256 digest`.

## 9. Tests

- Every ONVIF operation has unit tests: a normal case, and the faults the spec requires.
- Test files mirror source files: `src/services/device/device_service.cpp` →
  `tests/unit/services/device/device_service_test.cpp`.
- Test names describe behaviour: `TEST(DeviceService, GetUsersOmitsPasswords)`.
- Responses are validated against the official ONVIF XSDs in tests.

## 10. Portability

- Only `src/platform/` may contain OS-specific code or `#ifdef` on the OS.
- Use `std::filesystem` for paths, never string concatenation with `/`.
- Use fixed-width integers (`std::uint32_t`) when the size matters, for example in protocol fields.
