# ADR-0008: Testing strategy

- **Status:** Accepted
- **Date:** 2026-12-04

## Context

The goal is conformance with ONVIF profiles. The official ONVIF Device Test Tool is distributed through
the ONVIF member portal, and the project does not currently have access to it. Even with access, it is
not suited to running on every pull request.

## Decision

Three test levels, all in CI:

1. **Unit tests (GoogleTest).** Every ONVIF operation is called directly with a request object, with no
   network involved. The architecture's "services contain no I/O" rule exists for this.
2. **Schema validation.** Every response produced in tests is validated against the official ONVIF XSDs
   with libxml2.
3. **Integration tests (Python, pytest, zeep).** A real emulator process is started, and a WSDL-driven
   SOAP client talks to it like a real ONVIF client. RTSP is checked with GStreamer or ffprobe.

On top of that, run manual interoperability rounds with independent clients before each release, and the
official test tool whenever access is available.

## Consequences

- Each conformance matrix row is backed by at least one automated test.
- Python is a development dependency (tests only), not a runtime dependency.
