# onvif-reference-emulator

[![CI](https://github.com/Yasser-Jemli/onvif-reference-emulator/actions/workflows/ci.yml/badge.svg)](https://github.com/Yasser-Jemli/onvif-reference-emulator/actions/workflows/ci.yml)

An open-source, portable **virtual ONVIF device**, written in C++.

The emulator behaves like a real IP camera on the network. Clients can discover it, configure it, stream
video from it, and receive its events, all over standard ONVIF interfaces. It is meant for:

- **Client developers** (VMS, NVR, mobile apps): a device you can script, reset, and break on purpose.
- **Interoperability and conformance work**: a readable reference for how each ONVIF operation behaves.
- **CI pipelines**: one process, no hardware, starts in seconds.

> **Status: early development (Phase 0).** Nothing is usable yet. See the [roadmap](docs/ROADMAP.md).

## Goals

| Goal | How |
|---|---|
| Spec fidelity | Implemented service by service against the ONVIF Network Interface Specifications. Every operation is tracked in a [conformance matrix](docs/conformance/profile-t.md). |
| Profile coverage | **Profile T first**, then M, G, and the access-control profiles (A, C, D). Profile S is deprecated by ONVIF, so it is not a target. |
| Readability | The code is meant to be read and learned from. Clarity beats cleverness. |
| Portability | Linux first, Windows next. OS-specific code is confined to one layer. |
| Permissive licence | Apache-2.0, with dependencies chosen so companies can reuse the code. |

## Technology

C++17 · CMake · [libmicrohttpd](https://www.gnu.org/software/libmicrohttpd/) (HTTP) ·
[libxml2](https://gitlab.gnome.org/GNOME/libxml2) (XML/SOAP) ·
[GStreamer](https://gstreamer.freedesktop.org/) + gst-rtsp-server (RTSP/RTP streaming) · OpenSSL (crypto) ·
GoogleTest + pytest/zeep (tests).

Why each was chosen is recorded in the [Architecture Decision Records](docs/adr/).

## Documentation

| Document | Contents |
|---|---|
| [Architecture](docs/ARCHITECTURE.md) | Layers, dependency rules, threading, emulation boundaries |
| [Roadmap](docs/ROADMAP.md) | Phases and milestones |
| [Profile T conformance matrix](docs/conformance/profile-t.md) | Every required function and its implementation status |
| [Coding style](docs/CODING_STYLE.md) | C++ conventions used in this repository |
| [Contributing](CONTRIBUTING.md) | Workflow, commits, pull requests |
| [ADRs](docs/adr/) | Why things are the way they are |

## Building

Linux (Ubuntu 22.04 or later):

```sh
sudo apt install build-essential cmake ninja-build git

git clone https://github.com/Yasser-Jemli/onvif-reference-emulator.git
cd onvif-reference-emulator

cmake --preset debug          # configure (downloads CLI11 and GoogleTest the first time)
cmake --build --preset debug  # compile
ctest --preset debug          # run the unit tests

./build/debug/src/app/onvif-emulator --version
```

Run it with a device configuration (every key is documented in [config/default.json](config/default.json)):

```sh
./build/debug/src/app/onvif-emulator --config config/default.json --log-level debug
```

Other presets: `release`, `asan` (AddressSanitizer and UBSan), and `ci` (warnings are errors).

Before committing, format the code with the pinned clang-format:

```sh
python3 -m pip install --user -r tools/requirements-dev.txt   # once
tools/format.sh
```

## Disclaimer

ONVIF® is a trademark of ONVIF Inc. This project is not affiliated with or endorsed by ONVIF. Only ONVIF
members can claim ONVIF conformance for a product. Statements in this repository about "conformance" mean
"implements the requirements of the specification as we understand them", not an official claim.

H.264, H.265 and AAC are patent-encumbered formats. This project does not ship encoders. Whoever distributes
binaries built from it is responsible for their own codec licensing (see [ADR-0006](docs/adr/0006-gstreamer-for-streaming.md)).

## License

[Apache License 2.0](LICENSE).
