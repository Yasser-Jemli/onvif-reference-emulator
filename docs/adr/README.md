# Architecture Decision Records

Why the project is built the way it is. See [ADR-0001](0001-record-architecture-decisions.md) for the
process, and copy [the template](0000-template.md) to add one.

| # | Decision | Status |
|---|---|---|
| [0001](0001-record-architecture-decisions.md) | Record architecture decisions | Accepted |
| [0002](0002-cpp17-and-cmake.md) | Use C++17 and CMake | Accepted |
| [0003](0003-own-soap-layer-no-gsoap.md) | Write our own SOAP layer instead of using gSOAP | Accepted |
| [0004](0004-libxml2-for-xml.md) | Use libxml2 for XML | Accepted |
| [0005](0005-libmicrohttpd-for-http.md) | Use libmicrohttpd for HTTP | Accepted |
| [0006](0006-gstreamer-for-streaming.md) | Use GStreamer and gst-rtsp-server for streaming | Accepted |
| [0007](0007-profile-t-first.md) | Target Profile T first; do not target Profile S | Accepted |
| [0008](0008-testing-strategy.md) | Testing strategy | Accepted |
| [0009](0009-dependency-management.md) | Dependency management | Accepted |
| [0010](0010-onvif-specs-as-submodule.md) | Reference ONVIF WSDL/XSD files through a git submodule | Superseded by 0011 |
| [0011](0011-download-onvif-specs-with-cmake.md) | Download the ONVIF WSDL/XSD release with CMake | Accepted |
