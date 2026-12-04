# ADR-0010: Reference ONVIF WSDL/XSD files through a git submodule

- **Status:** Superseded by [ADR-0011](0011-download-onvif-specs-with-cmake.md)
- **Date:** 2026-12-04

## Context

We need the official ONVIF WSDL and XSD files for reading, for tests (schema validation, zeep clients),
and to serve them from `GetWsdlUrl`. ONVIF publishes them at https://github.com/onvif/specs, with release
tags named `YY.MM` (for example `26.06`) and no `v` prefix. The specifications are published under
the ONVIF no-derivatives licence.

## Decision

Add the repository as a git submodule at `third_party/onvif-specs`, pinned to a release tag (initially
`26.06`). We never modify or copy these files into our own source tree.

## Consequences

- Clone with `git clone --recursive`, or run `git submodule update --init`.
- Moving to a new spec release is one explicit commit, which makes it reviewable.
- Paths inside the submodule: `wsdl/ver10/device/wsdl/devicemgmt.wsdl`, `wsdl/ver20/media/wsdl/media.wsdl`,
  `wsdl/ver10/events/wsdl/event.wsdl`, `wsdl/ver20/imaging/wsdl/imaging.wsdl`, `wsdl/ver10/deviceio.wsdl`,
  `wsdl/ver20/ptz/wsdl/ptz.wsdl`, `wsdl/ver20/analytics/wsdl/analytics.wsdl`, `wsdl/ver10/schema/onvif.xsd`.
