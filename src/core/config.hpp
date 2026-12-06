// SPDX-License-Identifier: Apache-2.0
// Copyright (c) the onvif-reference-emulator contributors
//
// Configuration of the virtual device, read from a JSON file at startup
// (docs/ARCHITECTURE.md §8). See config/default.json for an example.
//
// Every key is optional: a missing key keeps the default value written below.
// Unknown keys are rejected, so that a typo cannot go unnoticed.

#pragma once

#include <cstdint>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <string_view>

#include "core/logging.hpp"
#include "core/version.hpp"

namespace onvif_emu::core {

/// Identity of the device, as reported by the Device Management operation
/// GetDeviceInformation (ONVIF Profile T §7.5).
struct DeviceInfo {
    std::string manufacturer{"ONVIF Reference Emulator"};
    std::string model{"Virtual Camera"};
    std::string firmwareVersion{kVersion};
    std::string serialNumber{"0000000001"};
    std::string hardwareId{"virtual-1"};
};

/// Where the emulator listens for requests.
struct NetworkConfig {
    /// IP address to listen on. "0.0.0.0" means every IPv4 interface.
    std::string bindAddress{"0.0.0.0"};
    /// Port of the HTTP server (ONVIF services). Real cameras use 80, but on
    /// Linux ports below 1024 require root, so the default is 8080.
    std::uint16_t httpPort{8080};
};

struct LoggingConfig {
    LogLevel level{LogLevel::kInfo};
};

/// The complete configuration. A default-constructed Config is valid and is
/// used when no configuration file is given.
struct Config {
    DeviceInfo device;
    NetworkConfig network;
    LoggingConfig logging;
};

/// Thrown when a configuration cannot be read. The message says what is wrong
/// and where, for example: "network.httpPort: expected an integer between 1
/// and 65535, got 70000".
class ConfigError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

/// Parses a configuration from JSON text. Comments (// and /* */) are allowed.
/// Throws ConfigError if the text is not valid JSON or does not describe a
/// valid configuration.
[[nodiscard]] Config parseConfig(std::string_view jsonText);

/// Reads and parses a configuration file. Throws ConfigError, with the file
/// name in the message, if it cannot be read or parsed.
[[nodiscard]] Config loadConfigFile(const std::filesystem::path& path);

} // namespace onvif_emu::core
