# ADR-0011: Download the ONVIF WSDL/XSD release with CMake

- **Status:** Accepted
- **Date:** 2026-12-04
- **Supersedes:** [ADR-0010](0010-onvif-specs-as-submodule.md)

## Context

ADR-0010 chose a git submodule of https://github.com/onvif/specs for the official WSDL and XSD files.
When we tried it, the repository had been created with Git's SHA-256 object format, and Git cannot add a
SHA-1 repository (onvif/specs) as a submodule of a SHA-256 one. The repository was then converted to
SHA-1, mainly because tools such as gitk do not support SHA-256, so a submodule would now be possible.

We still prefer a download, because:

- contributors need no `git clone --recursive` or `git submodule update` step, which is a common source
  of broken first builds;
- a SHA-256 checksum pins the exact bytes, not just a commit;
- the release archive is about 5 MB, against about 26 MB for a shallow clone.

The goals of ADR-0010 still hold: use the unmodified official files, pin an exact release, keep them
easy to read, and never commit them here (ONVIF no-derivatives licence).

## Decision

`cmake/OnvifSpecs.cmake` downloads the release archive
`https://github.com/onvif/specs/archive/refs/tags/<version>.tar.gz` with `FetchContent` during configure,
verifies its **SHA-256 checksum**, and unpacks it into `third_party/onvif-specs/`, which git ignores.
The path is exposed to the build as `ONVIF_EMU_SPECS_DIR`. The initial version is `26.06`.

## Alternatives considered

| Option | Why not |
|---|---|
| Git submodule (ADR-0010) | Works now, but needs a recursive clone and downloads more. See Context. |
| Commit a copy of the files | Mixes ONVIF's licence into our tree and makes every upgrade a large diff. |

## Consequences

- No `git clone --recursive` or `git submodule update` step: `cmake --preset debug` fetches everything.
- The checksum guarantees that every developer and CI run uses byte-identical files.
- Upgrading the specs means changing the version and checksum in `cmake/OnvifSpecs.cmake`: one reviewable
  line each.
- Configuring needs network access the first time, as it already does for CLI11 and GoogleTest.
- Paths are unchanged: `third_party/onvif-specs/wsdl/ver10/device/wsdl/devicemgmt.wsdl`,
  `third_party/onvif-specs/wsdl/ver20/media/wsdl/media.wsdl`, and so on.
