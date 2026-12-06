# Roadmap

The project moves in small phases. Each phase ends with a **milestone you can demo**. A phase is done when
its milestone works, its tests pass in CI, and its documentation is up to date.

Status legend: ⬜ not started · 🟨 in progress · ✅ done

Requirement references such as "T §7.5" point to the ONVIF Profile T Specification v1.0. The
[Profile T conformance matrix](conformance/profile-t.md) tracks every function individually.

## Versioning

- `0.x`: development. Anything may change.
- `1.0`: all Profile T **mandatory** features, on Linux, covered by tests.

---

## Phase 0: Foundations 🟨

Set up the project so that every later step is cheap and consistent.

- [x] Architecture, roadmap, coding style, contributing guide, first ADRs
- [x] CMake skeleton: one library per layer plus the `onvif-emulator` executable, CMake presets
- [x] `.clang-format`, `.editorconfig`
- [ ] `.clang-tidy`
- [x] GitHub Actions: build and test with GCC and Clang, format check, AddressSanitizer/UBSan build
- [x] ONVIF specs `26.06` downloaded by CMake into `third_party/onvif-specs` (ADR-0011)
- [x] Command-line parsing (CLI11)
- [x] Logging (spdlog), JSON config loading (nlohmann/json), `config/default.json`
- [ ] `CODE_OF_CONDUCT.md` (Contributor Covenant 2.1, official text)

**Milestone:** `onvif-emulator --version` builds and runs, and CI is green.

## Phase 1: HTTP and SOAP core ⬜

- [ ] RAII wrapper for libxml2 (`XmlDocument`, `XmlNode`, namespace-aware lookups)
- [ ] HTTP server wrapper for libmicrohttpd
- [ ] SOAP 1.2 envelope parsing and writing, SOAP faults with ONVIF subcodes
- [ ] Dispatcher: `{namespace}operation` → handler
- [ ] First operation: **`GetSystemDateAndTime`**. Every client calls it first, and it requires no authentication.
- [ ] Windows CI job added (build only), to catch non-portable code early

**Milestone:** `curl` sends a SOAP request and gets back a valid response that passes schema validation.

## Phase 2: Device Management basics ⬜ (T §7.2, §7.5)

- [ ] `GetDeviceInformation`, `GetServices`, `GetServiceCapabilities`, `GetWsdlUrl`
- [ ] `GetCapabilities` (legacy, but still called by many clients)
- [ ] `SetSystemDateAndTime`, `SystemReboot`, `SetSystemFactoryDefault` (emulated, see Architecture §7)
- [ ] `DeviceModel` and its persistence

**Milestone:** a Python zeep client lists the device's services and identity.

## Phase 3: Discovery ⬜ (T §7.3)

- [ ] WS-Discovery: Hello, Bye, Probe/ProbeMatch, Resolve/ResolveMatch
- [ ] `GetDiscoveryMode`, `SetDiscoveryMode`
- [ ] `GetScopes`, `SetScopes`, `AddScopes`, `RemoveScopes`, including the `onvif://www.onvif.org/Profile/T` scope

**Milestone:** the emulator appears in ONVIF Device Manager and other ONVIF clients.

## Phase 4: Security and users ⬜ (T §7.1, §7.6)

- [ ] HTTP Digest authentication (MD5 and SHA-256), required by Profile T
- [ ] WS-UsernameToken. Profile T does not require it, but many clients use it.
- [ ] Access classes per operation (`PRE_AUTH`, `READ_SYSTEM`, `ACTUATE`, ...)
- [ ] `GetUsers`, `CreateUsers`, `SetUser`, `DeleteUsers`

**Milestone:** clients must log in, and wrong credentials are rejected with the correct fault.

## Phase 5: Network configuration ⬜ (T §7.4, §8.8)

- [ ] `Get/SetHostName`, `Get/SetDNS`, `Get/SetNetworkInterfaces`, `Get/SetNetworkProtocols`, `Get/SetNetworkDefaultGateway`
- [ ] `Get/SetNTP` (conditional)

All of these are emulated. The host network is never changed.

**Milestone:** the Device Management part of the Profile T matrix is complete.

## Phase 6: Streaming engine ⬜ (T §7.1, §7.9)

- [ ] GStreamer RTSP server (`GstRTSPOnvifServer`) fed by a test pattern or a file
- [ ] H.264 and H.265 encoding. The encoder element is configurable, see ADR-0006.
- [ ] RTSP Digest authentication, including RTSP tunnelled over HTTP
- [ ] Transports: RTP/UDP, RTP/RTSP/TCP, RTP/RTSP/HTTP/TCP, RTP/UDP multicast
- [ ] Key frame on demand

**Milestone:** VLC and ffplay play the stream.

## Phase 7: Media 2 ⬜ (T §7.8 to §7.12, §7.19)

- [ ] Profiles: `GetProfiles`, `CreateProfile`, `DeleteProfile`, `AddConfiguration`, `RemoveConfiguration`
- [ ] Video source and encoder configurations, their options, `GetVideoEncoderInstances`
- [ ] `GetStreamUri`, `GetSnapshotUri`, `SetSynchronizationPoint`
- [ ] Device IO `GetVideoSources`
- [ ] At least one ready-to-use profile per video source

**Milestone:** live video in an ONVIF client. Changing the resolution from the client changes the stream.

## Phase 8: Events ⬜ (T §7.7, §7.17, §7.20)

- [ ] Pull-point: `CreatePullPointSubscription`, `PullMessages`, `SetSynchronizationPoint`, `Unsubscribe`, `Renew`
- [ ] `GetEventProperties`, topic set, Topic Filter and Message Content Filter
- [ ] At least two concurrent pull points
- [ ] Topics: `Media/ProfileChanged`, `Media/ConfigurationChanged`, `VideoSource/MotionAlarm`, tampering
- [ ] First version of the control API, to trigger motion and tampering

**Milestone:** a client receives a motion event triggered by `curl` against the control API.

## Phase 9: Imaging, OSD, metadata ⬜ (T §7.13 to §7.16, §7.18)

- [ ] Imaging: `GetImagingSettings`, `SetImagingSettings`, `GetOptions` (applied to the video where possible)
- [ ] OSD: `CreateOSD` (text), `SetOSD`, `DeleteOSD`, `GetOSDs`, `GetOSDOptions`. The text is drawn into the video.
- [ ] Metadata configurations and an RTSP metadata stream

**Milestone:** OSD text set from a client appears in the video.

## Phase 10: Profile T mandatory complete ⬜

- [ ] Every mandatory row of the conformance matrix is ✅ and tested
- [ ] Interoperability round with several independent clients
- [ ] Run the ONVIF Device Test Tool, if access can be arranged (see Open questions)

**Milestone:** release `1.0`.

## Phase 11: Profile T conditional features ⬜ (T §7.21, §7.22, §8)

Each item is its own small phase:

- [ ] PTZ: absolute, continuous, presets, home position. Implemented as a digital pan/zoom over the video.
- [ ] Device IO: relay outputs and digital inputs, with events
- [ ] Audio: G.711/AAC streaming and the audio backchannel
- [ ] HTTPS, RTSPS, and RTSP over WebSocket
- [ ] Motion region detector (Analytics service), focus control, video source modes, auxiliary commands

## Phase 12: Control API and web UI ⬜

- [ ] Complete REST/JSON control API: state inspection, stimuli, fault injection, scenarios
- [ ] Small web UI served by the emulator, built on top of the control API

## Phase 13: Windows ⬜

- [ ] Dependencies through vcpkg
- [ ] Port `platform/`, run the full test suite on Windows in CI

## Later phases ⬜

| Phase | Scope |
|---|---|
| Profile M | Analytics service, metadata, object classification, MQTT event broker (conditional) |
| Profile G | Recording control, recording search, replay over RTSP |
| Profiles A, C, D | Access control: access points, doors, areas, credentials, access rules, schedules |
| Media (ver10) | Optional compatibility layer for older clients that only speak Media 1 |
| Multi-device | Many virtual devices in one process, for VMS load testing |

---

## Open questions

| Question | Notes |
|---|---|
| Access to the ONVIF Device Test Tool | ONVIF distributes the tool through its member portal. Only members (excluding Observers) can claim conformance. How an open-source project can get access is still to be determined. Until then, conformance is checked with our own integration tests against the specification. |
| Profile T spec revision | The matrix is based on Profile T v1.0 (September 2018), which requires Network Interface Specifications 18.06 or later. Check for newer profile revisions before release `1.0`. |
