# Architecture

This document describes how the emulator is structured and the rules that keep it that way. If code and
this document disagree, one of them is a bug: fix it or open an issue.

## 1. The core idea: a virtual device

The emulator is built around **one in-memory model of a device**: its identity, users, media profiles,
encoder settings, imaging settings, PTZ position, I/O states, and so on.

- **ONVIF services** are thin layers. They parse a request, read or change the model, and build a response.
- **The streaming engine** observes the model. When an encoder configuration changes, the RTSP pipeline
  follows.
- **The event system** publishes notifications whenever the model changes, or when a simulated stimulus
  fires (motion, tampering, a digital input).

The SOAP layer, the RTSP server, and the control API are all just different doors into the same model.

## 2. Layers

```
         ONVIF clients (VMS, NVR, ONVIF Device Manager, test tools)      Test scripts / Web UI
              │ HTTP + SOAP          │ UDP multicast :3702    │ RTSP/RTP          │ REST/JSON
     ┌────────▼────────┐   ┌─────────▼────────┐   ┌───────────▼─────┐   ┌──────────▼──────┐
     │ transport/      │   │ discovery/       │   │ streaming/      │   │ control/        │
     │ HTTP server     │   │ WS-Discovery     │   │ GStreamer RTSP  │   │ control API     │
     └────────┬────────┘   └─────────┬────────┘   └───────────▲─────┘   └──────────┬──────┘
     ┌────────▼──────────────────────▼──────────┐             │                    │
     │ soap/   XML (libxml2) · envelope · faults│             │                    │
     │         WS-Addressing · auth · dispatcher│             │                    │
     └────────┬─────────────────────────────────┘             │                    │
     ┌────────▼───────────────────────────────────────┐       │                    │
     │ services/  device · media2 · deviceio · events │       │                    │
     │            imaging · ptz · analytics · ...     │       │                    │
     └────────┬───────────────────────────────────────┘       │                    │
     ┌────────▼───────────────────────────────────────────────┴────────────────────▼───┐
     │ core/   DeviceModel · EventBus · Config · Persistence · Logging                 │
     └────────┬────────────────────────────────────────────────────────────────────────┘
     ┌────────▼────────┐
     │ platform/       │  sockets · network interfaces · clocks · filesystem paths
     └─────────────────┘
```

| Layer | Responsibility | Knows about |
|---|---|---|
| `platform/` | Everything OS-specific: sockets, multicast, enumerating network interfaces, time, paths | The OS only |
| `core/` | `DeviceModel` (state), `EventBus` (publish/subscribe), configuration loading, persistence, logging | `platform/` |
| `soap/` | XML wrapper over libxml2, SOAP 1.2 envelope, SOAP faults, WS-Addressing headers, authentication (HTTP Digest, WS-UsernameToken), routing a request to the right operation handler | `core/` |
| `services/<name>/` | One folder per ONVIF service. Each operation is a handler: typed request in, typed response out. | `soap/`, `core/` |
| `transport/` | HTTP server (libmicrohttpd): receives bytes, hands them to `soap/`, sends the answer back | `soap/`, `platform/` |
| `discovery/` | WS-Discovery over UDP multicast: Hello, Bye, Probe/ProbeMatch, Resolve/ResolveMatch | `soap/`, `core/`, `platform/` |
| `streaming/` | GStreamer pipelines and the RTSP server (`GstRTSPOnvifServer`). Maps media profiles to pipelines. | `core/` |
| `control/` | Non-ONVIF REST/JSON API to drive the emulator: trigger events, inject faults, reset state | `core/` |
| `app/` | `main()`: parses the command line, builds every component, wires them together, runs | Everything |

## 3. Dependency rules

These rules are enforced by CMake target dependencies, so breaking them fails the build.

1. **Dependencies point downwards only.** `core/` never includes anything from `services/`, and so on.
2. **`services/` contains no I/O.** No libmicrohttpd, no GStreamer, no sockets. That means every ONVIF
   operation can be unit-tested by calling it directly with a request object.
3. **Only `platform/` may contain `#ifdef _WIN32` or `#ifdef __linux__`.** This is what makes the Windows
   port a contained job.
4. **C libraries stay behind wrappers.** libxml2, libmicrohttpd, and GStreamer are C APIs. Each one is
   used through a small C++ RAII wrapper. Raw C handles never leak into other layers.
5. **No global singletons.** Components receive what they need through their constructor. This keeps tests
   simple and leaves the door open to running several virtual devices in one process.
   The one deliberate exception is logging: loggers come from spdlog's global registry through
   `core::getLogger("component")`, so that every component can log without a logger being passed
   through every constructor.

## 4. Repository layout

```
src/
  platform/              OS abstraction
  core/                  DeviceModel, EventBus, Config, Persistence, Logging
  soap/                  XML wrapper, envelope, faults, auth, dispatcher
  transport/             HTTP server
  discovery/             WS-Discovery
  services/
    device/              Device Management service
    media2/              Media 2 service
    deviceio/            Device IO service
    events/              Event service
    imaging/             Imaging service
    ptz/                 PTZ service
    analytics/           Analytics service
  streaming/             GStreamer / RTSP
  control/               Control API (and later the web UI)
  app/                   main()
tests/
  unit/                  GoogleTest, mirrors src/
  integration/           pytest + zeep, talks to a running emulator
third_party/
  onvif-specs/           github.com/onvif/specs release, downloaded by CMake (not in git)
config/                  Example device configurations (JSON)
docs/
  adr/                   Architecture Decision Records
  conformance/           Per-profile requirement matrices
  services/              One page per ONVIF service
tools/                   Developer scripts
```

## 5. Request lifecycle (SOAP)

What happens when a client calls `GetDeviceInformation`:

1. `transport/` receives an HTTP POST on `/onvif/device_service`.
2. `soap/` parses the body with libxml2 and checks that it is a SOAP 1.2 envelope.
3. `soap/` authenticates the caller (HTTP Digest or WS-UsernameToken). It checks the user's level
   against the operation's **access class** (for example `READ_SYSTEM`), as defined by the ONVIF Core
   Specification.
4. The dispatcher finds the handler registered for the body element's
   `{namespace}localName` (`{http://www.onvif.org/ver10/device/wsdl}GetDeviceInformation`).
5. The handler reads the `DeviceModel` and returns a response object.
6. `soap/` serialises the response into an envelope. If the handler threw an `OnvifFault`, it builds a
   SOAP fault with the correct ONVIF subcodes (for example `ter:InvalidArgVal`).
7. `transport/` sends the HTTP response.

Matching happens on **namespace URI + local name**, never on prefixes. Clients choose their own prefixes,
and `tds:`, `ns1:`, and a default namespace must all work the same way.

## 6. Threading model

| Thread(s) | Owner | Work |
|---|---|---|
| HTTP worker pool | libmicrohttpd | SOAP requests, run in parallel |
| GLib main loop | `streaming/` | GStreamer and the RTSP server |
| Discovery | `discovery/` | UDP multicast receive loop |
| Event timers | `core/` | Pull-point timeouts, simulated stimuli |

`DeviceModel` is shared, so it is protected by a mutex. Handlers take a snapshot or hold the lock briefly.
No lock is ever held while waiting on I/O. `PullMessages` can block for up to its timeout, so it waits on
a condition variable, never while holding the model lock.

No C++ exception may cross a C callback boundary (libmicrohttpd or GStreamer). Each callback entry point
catches everything and turns it into an error response or a log entry.

## 7. Emulation boundaries

The emulator must never change the host machine it runs on.

| ONVIF operation | What the emulator does |
|---|---|
| `SetSystemDateAndTime` | Stores an offset in the model. The host clock is untouched. |
| `SystemReboot` | Sends WS-Discovery Bye, restarts services internally, sends Hello. |
| `SetSystemFactoryDefault` | Reloads the model from the configuration file. |
| `SetNetworkInterfaces`, `SetDNS`, `SetHostName`, ... | Updates the model and reports the new values. The host network is untouched. |
| `SetRelayOutputState` | Updates the model, raises the event, and shows it in the control API. |

Video comes from a configurable source: a GStreamer test pattern by default, or a video file or a live
capture device. Analytics results (motion, tampering, objects) are **simulated**. They are triggered by
the control API or by scripted scenarios, not computed from the pixels.

## 8. Configuration and persistence

- A JSON file describes the device at startup: identity, video sources, resolutions, encoders, users, and
  which optional features are enabled. Several example devices live in `config/`; `config/default.json`
  documents every key. Every key is optional, unknown keys are rejected (to catch typos), and comments are
  allowed. The parser is `src/core/config.cpp`.
- Without `--config`, the built-in defaults are used. The command line overrides the file
  (for example `--log-level debug`).
- Changes made through ONVIF (new users, edited profiles) are saved to a state file, so they survive a
  restart, the same way a real device behaves. `SetSystemFactoryDefault` throws the state file away.

## 9. Spec sources

The WSDL and XSD files come from the official [onvif/specs](https://github.com/onvif/specs) repository.
CMake downloads one release archive (tags look like `26.06`; there is no `v` prefix), checks its SHA-256
checksum, and unpacks it into `third_party/onvif-specs/` (see `cmake/OnvifSpecs.cmake` and ADR-0011).
The files are not committed to this repository, because the specifications are published under the ONVIF
no-derivatives licence. The same schemas are used in tests to validate every response the emulator
produces.
