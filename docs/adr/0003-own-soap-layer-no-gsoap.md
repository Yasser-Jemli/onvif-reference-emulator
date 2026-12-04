# ADR-0003: Write our own SOAP layer instead of using gSOAP

- **Status:** Accepted
- **Date:** 2026-12-04

## Context

ONVIF is SOAP 1.2 over HTTP, described by WSDL and XSD files. Most existing ONVIF implementations generate
their SOAP code with gSOAP. This project is Apache-2.0 licensed and is meant to be reused by companies.

## Decision

We implement a small SOAP layer ourselves (`src/soap/`): envelope parsing and writing, SOAP faults,
WS-Addressing headers, authentication, and dispatching on `{namespace}operation`. Each service writes its
request parsing and response building by hand, on top of an XML wrapper (see ADR-0004).

## Alternatives considered

| Option | Why not |
|---|---|
| gSOAP | The open-source edition is GPL-2.0, which conflicts with our Apache-2.0 goal and with commercial reuse. The alternative is a commercial licence. Its generated code is also very large and hard to read, which works against a reference implementation. |
| Other code generators (wsdl2cpp-style tools) | None mature, maintained, and permissively licensed for C++ with ONVIF's schemas. |

## Consequences

- More hand-written code per operation, but each operation is readable and maps directly to the spec text.
- We must handle namespaces strictly, because clients use arbitrary prefixes.
- Responses are validated against the official XSDs in tests (ADR-0008), which catches serialisation
  mistakes that a generator would have prevented.
