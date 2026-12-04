# ADR-0004: Use libxml2 for XML

- **Status:** Accepted
- **Date:** 2026-12-04

## Context

The SOAP layer (ADR-0003) needs an XML library. ONVIF messages use many namespaces, and clients choose
their own prefixes, so namespace handling must be correct.

## Decision

Use **libxml2** (MIT licence), wrapped in a small C++ RAII layer in `src/soap/xml/`. The rest of the code
uses only the wrapper.

## Alternatives considered

| Option | Why not |
|---|---|
| pugixml | Very easy to use, but has no namespace support. We would have to resolve prefixes ourselves, which is error-prone in exactly the area where ONVIF clients differ. |
| TinyXML-2 | Same namespace limitation, fewer features. |
| Xerces-C | Heavy, and its API is complex. |

## Consequences

- Correct namespace handling, XPath, and **XML Schema validation**, which lets tests validate every
  response against the ONVIF XSDs. Canonicalisation is also available if XML signatures are ever needed.
- libxml2 is a C API. The wrapper hides manual memory management (`xmlFreeDoc`, `xmlFree`) behind RAII
  types, so no other layer has to deal with it.
- libxml2 is available on Linux distributions and in vcpkg for Windows.
