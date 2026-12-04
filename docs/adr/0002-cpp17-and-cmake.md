# ADR-0002: Use C++17 and CMake

- **Status:** Accepted
- **Date:** 2026-12-04

## Context

The emulator must perform well enough for real-time streaming, integrate with C libraries (GStreamer,
libmicrohttpd, libxml2), and build on Linux first, then on Windows. The main developer is still learning
C++, and contributors will have a range of experience.

## Decision

- Language: **C++17**. It has `std::optional`, `std::string_view`, `std::filesystem`, and structured
  bindings, and it is fully supported by GCC 9+, Clang 10+, and MSVC 2019+.
- Build system: **CMake ≥ 3.20**, with one library target per architectural layer and the dependency
  rules expressed as target dependencies.

## Alternatives considered

| Option | Why not |
|---|---|
| C++20 | Uneven support at the time of writing (for example `std::format` needs GCC 13). We can move up later. |
| C | More boilerplate, manual memory management, harder to keep readable at this size. |
| Rust | Smaller pool of contributors in the ONVIF/video space, and the GStreamer RTSP server ONVIF API is C-first. |
| Meson | Good tool, but CMake has wider IDE, vcpkg, and Windows support. |

## Consequences

- We do not use C++20 features, even if the local compiler accepts them. CI enforces `-std=c++17`.
