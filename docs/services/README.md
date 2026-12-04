# Service pages

One page per ONVIF service, created when work on that service starts. Copy the template below into
`docs/services/<service>.md`.

| Service | Namespace | WSDL (in `third_party/onvif-specs`) | Page |
|---|---|---|---|
| Device Management | `http://www.onvif.org/ver10/device/wsdl` | `wsdl/ver10/device/wsdl/devicemgmt.wsdl` | not started |
| Event | `http://www.onvif.org/ver10/events/wsdl` | `wsdl/ver10/events/wsdl/event.wsdl` | not started |
| Media 2 | `http://www.onvif.org/ver20/media/wsdl` | `wsdl/ver20/media/wsdl/media.wsdl` | not started |
| Device IO | `http://www.onvif.org/ver10/deviceIO/wsdl` | `wsdl/ver10/deviceio.wsdl` | not started |
| Imaging | `http://www.onvif.org/ver20/imaging/wsdl` | `wsdl/ver20/imaging/wsdl/imaging.wsdl` | not started |
| PTZ | `http://www.onvif.org/ver20/ptz/wsdl` | `wsdl/ver20/ptz/wsdl/ptz.wsdl` | not started |
| Analytics | `http://www.onvif.org/ver20/analytics/wsdl` | `wsdl/ver20/analytics/wsdl/analytics.wsdl` | not started |


---

## Template

```markdown
# <Service name> service

- **Spec:** ONVIF <Service> Service Specification, version <x>, section references below
- **WSDL:** `third_party/onvif-specs/wsdl/...`
- **Namespace:** `http://www.onvif.org/...`
- **Endpoint:** `/onvif/<service>_service`
- **Source:** `src/services/<service>/`

## Overview

What the service does, in a few sentences, and how it maps onto the DeviceModel.

## Operations

| Operation | Spec § | Access class | Profile T | Status | Tests |
|---|---|---|---|---|---|
| GetXxx | x.y.z | READ_MEDIA | M | ⬜ | unit, integration |

## Emulation notes

Behaviour that differs from a physical device, and why (see Architecture §7).

## Spec interpretations

Places where the spec is ambiguous, and what we chose. Link an ADR if the choice is significant.
```
