# ADR-0009: Dependency management

- **Status:** Accepted
- **Date:** 2026-12-04

## Context

We depend on large system libraries (GStreamer, libmicrohttpd, libxml2, OpenSSL) and on small C++
libraries (spdlog, nlohmann/json, CLI11, GoogleTest). Builds must be reproducible on Linux now and on
Windows later.

## Decision

- **Large system libraries** come from the OS package manager on Linux and are found with
  `pkg-config` / `find_package`.
- **Small C++ libraries** are fetched with CMake `FetchContent`, pinned to an exact release tag.
- **Windows** (roadmap phase 13): all dependencies through a **vcpkg** manifest (`vcpkg.json`). We may
  also offer it on Linux at that point.
- Every new dependency needs an ADR that checks its licence against Apache-2.0.

Current dependency licences:

| Dependency | Licence | Use |
|---|---|---|
| libmicrohttpd | LGPL-2.1+ | HTTP server (dynamic link) |
| libxml2 | MIT | XML, schema validation |
| GStreamer, gst-rtsp-server | LGPL-2.1+ | Streaming (dynamic link) |
| OpenSSL 3 | Apache-2.0 | Hashing, base64, TLS |
| spdlog (with fmt) | MIT | Logging |
| nlohmann/json | MIT | Configuration and state files |
| CLI11 | BSD-3-Clause | Command line |
| GoogleTest | BSD-3-Clause | Unit tests (not shipped) |

## Consequences

- A fresh Linux machine needs one `apt install` line plus CMake. It will be documented in the README.
