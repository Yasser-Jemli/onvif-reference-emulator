# ADR-0005: Use libmicrohttpd for HTTP

- **Status:** Accepted
- **Date:** 2026-12-04

## Context

ONVIF services are reached over HTTP. Profile T requires HTTP Digest authentication, and HTTPS
conditionally.

## Decision

Use **libmicrohttpd** (LGPL-2.1+), linked dynamically and wrapped in `src/transport/`.

## Alternatives considered

| Option | Why not |
|---|---|
| Boost.Beast | Powerful, but low-level and a large dependency. Harder for newcomers. |
| cpp-httplib | Simple, but Digest authentication would be ours to write, and its threading model gives less control. |
| civetweb | Viable. libmicrohttpd's Digest support (MD5 and SHA-256 in 1.0+) and its maturity tipped the choice. |

## Consequences

- LGPL: we link dynamically. Applications built from this code that ship libmicrohttpd must respect the
  LGPL (allow relinking). This is standard practice.
- libmicrohttpd's HTTPS support relies on GnuTLS. The TLS approach will be settled in its own ADR when
  HTTPS is implemented (roadmap phase 11).
