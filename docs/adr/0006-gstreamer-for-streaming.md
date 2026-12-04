# ADR-0006: Use GStreamer and gst-rtsp-server for streaming

- **Status:** Accepted
- **Date:** 2026-12-04

## Context

Profile T requires RTSP/RTP streaming of H.264 or H.265, over UDP, TCP, HTTP tunnelling, and multicast, plus
metadata streaming, and conditionally audio, an audio backchannel, HTTPS, and WebSocket.

## Decision

Use **GStreamer** with **gst-rtsp-server** (LGPL), specifically its ONVIF classes
(`GstRTSPOnvifServer`, `GstRTSPOnvifMediaFactory`, available since GStreamer 1.18), which support the
ONVIF backchannel and replay extensions.

Encoders are **configurable, not hard-coded.** The configuration names the GStreamer element to use for
each codec (for example `x264enc`, `openh264enc`, `vaapih264enc`, `x265enc`), and the emulator checks at
startup that it is available.

## Alternatives considered

| Option | Why not |
|---|---|
| live555 | LGPL, mature RTSP server, but no encoding pipeline. We would need FFmpeg or similar on top. |
| FFmpeg libraries + our own RTSP | Writing a conformant RTSP server is a large project in itself. |

## Consequences

- One framework for capture, test patterns, encoding, OSD overlay (`textoverlay`), snapshots, and RTSP.
- **Licence care:** some GStreamer plugins are GPL (for example `x264enc` in gst-plugins-ugly). The
  emulator never requires a GPL plugin. Users may choose one at runtime.
- **Patent care:** H.264 and H.265 are patent-encumbered. Distributors of binaries are responsible for
  their own codec licensing. This is noted in the README.
- GStreamer runs its own GLib main loop thread (see Architecture §6).
