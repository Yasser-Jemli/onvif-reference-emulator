# Profile T conformance matrix (device side)

Source: **ONVIF Profile T Specification v1.0, September 2018**, sections 7 (mandatory features) and 8
(conditional features). Profile T requires ONVIF Network Interface Specifications **18.06 or later**.
This project targets the spec set pinned in `third_party/onvif-specs`.

- **Feature level**: M = mandatory feature, C = conditional feature (required if the device supports that functionality in any way).
- **Req**: the function's requirement level within its feature. M\* = at least one function of the group is required.
- **Status**: ⬜ not started · 🟨 in progress · ✅ done and tested · ➖ not planned yet.
- **Phase**: see the [roadmap](../ROADMAP.md).

Update this file in the same pull request that implements a function.

## Mandatory features (T §7)

### §7.1 User authentication (M)

| Function | Service | Req | Phase | Status |
|---|---|---|---|---|
| HTTP Digest authentication | Core | M | 4 | ⬜ |
| RTSP Digest authentication | Streaming | M | 6 | ⬜ |
| RTSP-over-HTTP Digest authentication (RTSP level) | Streaming | M | 6 | ⬜ |

### §7.2 Capabilities (M)

| Function | Service | Req | Phase | Status |
|---|---|---|---|---|
| GetServices | Device Management | M | 2 | ⬜ |
| GetServiceCapabilities | Device Management | M | 2 | ⬜ |
| GetWsdlUrl | Device Management | M | 2 | ⬜ |
| GetServiceCapabilities (MaxPullPoints ≥ 2) | Event | M | 8 | ⬜ |
| GetServiceCapabilities (MaximumNumberOfProfiles) | Media 2 | M | 7 | ⬜ |
| GetServiceCapabilities | Imaging | M | 9 | ⬜ |
| GetServiceCapabilities | Device IO | M | 7 | ⬜ |
| GetServiceCapabilities | PTZ | C | 11 | ⬜ |
| GetServiceCapabilities | Analytics | C | 11 | ⬜ |

### §7.3 Discovery (M)

| Function | Service | Req | Phase | Status |
|---|---|---|---|---|
| WS-Discovery | Core | M | 3 | ⬜ |
| GetDiscoveryMode / SetDiscoveryMode | Device Management | M | 3 | ⬜ |
| GetScopes / SetScopes / AddScopes / RemoveScopes | Device Management | M | 3 | ⬜ |
| Scope `onvif://www.onvif.org/Profile/T` | Core | M | 3 | ⬜ |

### §7.4 Network configuration (M)

| Function | Service | Req | Phase | Status |
|---|---|---|---|---|
| GetHostName / SetHostName | Device Management | M | 5 | ⬜ |
| GetDNS / SetDNS | Device Management | M | 5 | ⬜ |
| GetNetworkInterfaces / SetNetworkInterfaces | Device Management | M | 5 | ⬜ |
| GetNetworkProtocols / SetNetworkProtocols | Device Management | M | 5 | ⬜ |
| GetNetworkDefaultGateway / SetNetworkDefaultGateway | Device Management | M | 5 | ⬜ |

### §7.5 System (M)

| Function | Service | Req | Phase | Status |
|---|---|---|---|---|
| GetDeviceInformation | Device Management | M | 2 | ⬜ |
| GetSystemDateAndTime | Device Management | M | 1 | ⬜ |
| SetSystemDateAndTime | Device Management | M | 2 | ⬜ |
| SetSystemFactoryDefault | Device Management | M | 2 | ⬜ |
| SystemReboot | Device Management | M | 2 | ⬜ |

### §7.6 User handling (M)

| Function | Service | Req | Phase | Status |
|---|---|---|---|---|
| GetUsers / CreateUsers / DeleteUsers / SetUser | Device Management | M | 4 | ⬜ |

### §7.7 Event handling (M)

| Function | Service | Req | Phase | Status |
|---|---|---|---|---|
| SetSynchronizationPoint | Event | M | 8 | ⬜ |
| CreatePullPointSubscription (with Filter) | Event | M | 8 | ⬜ |
| PullMessages | Event | M | 8 | ⬜ |
| GetEventProperties | Event | M | 8 | ⬜ |
| Unsubscribe | Event | M | 8 | ⬜ |
| MessageContentFilterDialect | Event | M | 8 | ⬜ |
| At least two concurrent pull points | Event | M | 8 | ⬜ |

### §7.8 Media profile management (M)

| Function | Service | Req | Phase | Status |
|---|---|---|---|---|
| CreateProfile / DeleteProfile | Media 2 | M | 7 | ⬜ |
| GetVideoSourceConfigurations | Media 2 | M | 7 | ⬜ |
| GetVideoEncoderInstances | Media 2 | M | 7 | ⬜ |
| `tns1:Media/ProfileChanged` | Event | M | 8 | ⬜ |

### §7.9 Video streaming (M)

| Function | Service | Req | Phase | Status |
|---|---|---|---|---|
| GetProfiles / GetStreamUri | Media 2 | M | 7 | ⬜ |
| Video streaming using RTSP | Streaming | M | 6 | ⬜ |
| H.264 encoding | Media 2 | M\* | 6 | ⬜ |
| H.265 encoding | Media 2 | M\* | 6 | ⬜ |
| RTP/UDP | Streaming | M | 6 | ⬜ |
| RTP/RTSP/HTTP/TCP | Streaming | M | 6 | ⬜ |
| RTP/UDP multicast | Streaming | M | 6 | ⬜ |
| RTP/RTSP/HTTPS/TCP | Streaming | C | 11 | ⬜ |
| RTP/RTSP/TCP/WebSocket | Streaming | C | 11 | ⬜ |
| SetSynchronizationPoint (key frame on demand) | Media 2 | M | 7 | ⬜ |
| Ready-to-use profile per video source | Media 2 | M | 7 | ⬜ |

\* At least one of H.264 and H.265. This project plans both.

### §7.10 Configuration of video profile (M)

| Function | Service | Req | Phase | Status |
|---|---|---|---|---|
| GetProfiles | Media 2 | M | 7 | ⬜ |
| GetVideoSources | Device IO | M | 7 | ⬜ |
| GetVideoSourceConfigurations / GetVideoEncoderConfigurations | Media 2 | M | 7 | ⬜ |
| AddConfiguration / RemoveConfiguration | Media 2 | M | 7 | ⬜ |
| `tns1:Media/ProfileChanged` | Event | M | 8 | ⬜ |

### §7.11 Video source configuration (M)

| Function | Service | Req | Phase | Status |
|---|---|---|---|---|
| GetVideoSourceConfigurations | Media 2 | M | 7 | ⬜ |
| GetVideoSourceConfigurationOptions | Media 2 | M | 7 | ⬜ |
| SetVideoSourceConfiguration | Media 2 | M | 7 | ⬜ |
| `tns1:Media/ConfigurationChanged` | Event | M | 8 | ⬜ |

### §7.12 Video encoder configuration (M)

| Function | Service | Req | Phase | Status |
|---|---|---|---|---|
| GetVideoEncoderConfigurations | Media 2 | M | 7 | ⬜ |
| GetVideoEncoderConfigurationOptions | Media 2 | M | 7 | ⬜ |
| SetVideoEncoderConfiguration | Media 2 | M | 7 | ⬜ |
| `tns1:Media/ConfigurationChanged` | Event | M | 8 | ⬜ |

### §7.13 Metadata streaming (M)

| Function | Service | Req | Phase | Status |
|---|---|---|---|---|
| GetProfiles / GetStreamUri | Media 2 | M | 9 | ⬜ |
| Metadata streaming using RTSP | Streaming | M | 9 | ⬜ |
| RTP/UDP, RTP/RTSP/HTTP/TCP, RTP/UDP multicast | Streaming | M | 9 | ⬜ |
| RTP/RTSP/HTTPS/TCP, RTP/RTSP/TCP/WebSocket | Streaming | C | 11 | ⬜ |
| SetSynchronizationPoint | Media 2 | M | 9 | ⬜ |

### §7.14 Configuration of metadata profile (M)

| Function | Service | Req | Phase | Status |
|---|---|---|---|---|
| GetProfiles / GetMetadataConfigurations | Media 2 | M | 9 | ⬜ |
| AddConfiguration / RemoveConfiguration | Media 2 | M | 9 | ⬜ |
| `tns1:Media/ProfileChanged` | Event | M | 9 | ⬜ |

### §7.15 Metadata configuration (M)

| Function | Service | Req | Phase | Status |
|---|---|---|---|---|
| GetMetadataConfigurations | Media 2 | M | 9 | ⬜ |
| GetMetadataConfigurationOptions | Media 2 | M | 9 | ⬜ |
| SetMetadataConfiguration | Media 2 | M | 9 | ⬜ |
| `tns1:Media/ConfigurationChanged` | Event | M | 9 | ⬜ |

### §7.16 Imaging settings (M)

| Function | Service | Req | Phase | Status |
|---|---|---|---|---|
| GetVideoSources | Device IO | M | 7 | ⬜ |
| GetImagingSettings / SetImagingSettings | Imaging | M | 9 | ⬜ |
| GetOptions | Imaging | M | 9 | ⬜ |

### §7.17 Tampering (M)

At least one of these topics (M\*):

| Function | Service | Req | Phase | Status |
|---|---|---|---|---|
| `tns1:VideoSource/ImageTooBlurry/{ImagingService,AnalyticsService}` | Event | M\* | 8 | ⬜ |
| `tns1:VideoSource/ImageTooDark/{ImagingService,AnalyticsService}` | Event | M\* | 8 | ⬜ |
| `tns1:VideoSource/ImageTooBright/{ImagingService,AnalyticsService}` | Event | M\* | 8 | ⬜ |
| `tns1:VideoSource/GlobalSceneChange/{ImagingService,AnalyticsService}` | Event | M\* | 8 | ⬜ |

### §7.18 Configuration of on-screen display (M)

| Function | Service | Req | Phase | Status |
|---|---|---|---|---|
| CreateOSD, text | Media 2 | M | 9 | ⬜ |
| CreateOSD, image | Media 2 | C | 11 | ⬜ |
| DeleteOSD / SetOSD / GetOSDs / GetOSDOptions | Media 2 | M | 9 | ⬜ |
| GetVideoSourceConfigurations | Media 2 | M | 7 | ⬜ |

### §7.19 JPEG snapshot (M)

| Function | Service | Req | Phase | Status |
|---|---|---|---|---|
| GetSnapshotUri | Media 2 | M | 7 | ⬜ |

### §7.20 Motion alarm events (M)

| Function | Service | Req | Phase | Status |
|---|---|---|---|---|
| `tns1:VideoSource/MotionAlarm` | Event | M | 8 | ⬜ |

## Conditional features (T §7.21, §7.22, §8)

| § | Feature | Functions | Phase | Status |
|---|---|---|---|---|
| 7.21 | Absolute PTZ move | AbsoluteMove, GetStatus | 11 | ⬜ |
| 7.22 | Continuous PTZ move | ContinuousMove, Stop, GetStatus | 11 | ⬜ |
| 8.1 | Configuration of PTZ profile | GetCompatibleConfigurations (PTZ), Add/RemoveConfiguration, ProfileChanged | 11 | ⬜ |
| 8.2 | PTZ configuration | GetNodes, GetNode, GetConfigurationOptions, SetConfiguration, ConfigurationChanged | 11 | ⬜ |
| 8.3 | PTZ presets | GetPresets, SetPreset, GotoPreset, RemovePreset | 11 | ⬜ |
| 8.4 | PTZ home position | SetHomePosition, GotoHomePosition | 11 | ⬜ |
| 8.5 | Configuration of analytics profile | GetAnalyticsConfigurations, Add/RemoveConfiguration, ProfileChanged | 11 | ⬜ |
| 8.6 | Motion region detector configuration | Get/Create/Modify/DeleteRules, GetSupportedRules, GetRuleOptions, `tns1:RuleEngine/MotionRegionDetector/Motion` | 11 | ⬜ |
| 8.7 | Video source mode | GetVideoSourceModes, SetVideoSourceMode | 11 | ⬜ |
| 8.8 | NTP | GetNTP, SetNTP | 5 | ⬜ |
| 8.9 | Audio streaming | G.711 µ-law or AAC, all mandatory transports | 11 | ⬜ |
| 8.10 | Configuration of audio profile | GetAudioSources, Get/Add/Remove audio source and encoder configurations | 11 | ⬜ |
| 8.11 | Audio encoder configuration | Get/Set AudioEncoderConfiguration(s), options | 11 | ⬜ |
| 8.12 | Audio output streaming | Backchannel over RTSP, G.711 µ-law decoding | 11 | ⬜ |
| 8.13 | Configuration of audio output profile | GetAudioOutputs, audio output and decoder configurations | 11 | ⬜ |
| 8.14 | Focus control | GetMoveOptions, Move, Stop, GetStatus (Imaging) | 11 | ⬜ |
| 8.15 | Relay outputs | GetRelayOutputs, GetRelayOutputOptions, SetRelayOutputSettings, SetRelayOutputState, `tns1:Device/Trigger/Relay` | 11 | ⬜ |
| 8.16 | Digital inputs | GetDigitalInputs, GetDigitalInputConfigurationOptions, SetDigitalInputConfigurations, `tns1:Device/Trigger/DigitalInput` | 11 | ⬜ |
| 8.17 | Auxiliary commands | SendAuxiliaryCommand (wiper, washer, IR lamp) | 11 | ⬜ |

Each conditional feature gets a full per-function table like the mandatory ones when its phase starts.
