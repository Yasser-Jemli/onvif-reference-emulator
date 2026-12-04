# ADR-0007: Target Profile T first; do not target Profile S

- **Status:** Accepted
- **Date:** 2026-12-04

## Context

The project aims to cover all current ONVIF device profiles. They have to be implemented in some order.
ONVIF has started deprecating Profile S: per the Profile S page on onvif.org, the last date for product
conformance submissions is 31 March 2027. Profile Q was already removed (Profile Feature Overview v2.6,
March 2022).

## Decision

Implement **Profile T** first (mandatory features, then conditional ones), then Profile M, Profile G, and
the access-control profiles A, C, and D.

Profile S is not a target. A Media 1 (`ver10/media`) compatibility layer may be added later for older
clients. It would reuse the same device model, so it is cheap to add.

## Consequences

- The first media service is **Media 2** (`ver20/media`), not Media 1.
- Profile T makes HTTP Digest mandatory (T §7.1), along with OSD, metadata streaming, imaging, tampering
  and motion events, and JPEG snapshots. These all come before release 1.0.
- Some older clients only speak Media 1. Until the compatibility layer exists, they will not stream from
  the emulator.
