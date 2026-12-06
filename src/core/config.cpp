// SPDX-License-Identifier: Apache-2.0
// Copyright (c) the onvif-reference-emulator contributors

#include "core/config.hpp"

#include <cstdint>
#include <fstream>
#include <initializer_list>
#include <sstream>
#include <string>

#include <nlohmann/json.hpp>

namespace onvif_emu::core {
namespace {

using nlohmann::json;

// Builds the dotted name used in error messages: ("network", "httpPort")
// gives "network.httpPort".
std::string joinPath(std::string_view section, std::string_view key)
{
    std::string path{section};
    path += '.';
    path += key;
    return path;
}

// Throws if `object` contains a key that is not in `allowed`.
void rejectUnknownKeys(const json& object, std::string_view path,
                       std::initializer_list<std::string_view> allowed)
{
    for (const auto& item : object.items()) {
        bool known = false;
        for (auto name : allowed) {
            known = known || item.key() == name;
        }
        if (!known) {
            throw ConfigError(std::string{path} + ": unknown key \"" + item.key() + "\"");
        }
    }
}

// Returns the member `key` of `root` if it is present, or nullptr if it is
// missing. Throws if it is present but is not a JSON object.
const json* findSection(const json& root, const char* key)
{
    const auto it = root.find(key);
    if (it == root.end()) {
        return nullptr;
    }
    if (!it->is_object()) {
        throw ConfigError(std::string{key} + ": expected an object, got " + it->dump());
    }
    return &*it;
}

// If `object` has the member `key`, stores it in `target`. It must be a string.
void readString(const json& object, std::string_view section, const char* key, std::string& target)
{
    const auto it = object.find(key);
    if (it == object.end()) {
        return;
    }
    if (!it->is_string()) {
        throw ConfigError(joinPath(section, key) + ": expected a string, got " + it->dump());
    }
    target = it->get<std::string>();
}

// If `object` has the member `key`, stores it in `target`. It must be a valid
// TCP port number.
void readPort(const json& object, std::string_view section, const char* key, std::uint16_t& target)
{
    const auto it = object.find(key);
    if (it == object.end()) {
        return;
    }
    const bool valid =
        it->is_number_integer() && it->get<std::int64_t>() >= 1 && it->get<std::int64_t>() <= 65535;
    if (!valid) {
        throw ConfigError(joinPath(section, key) +
                          ": expected an integer between 1 and 65535, got " + it->dump());
    }
    target = static_cast<std::uint16_t>(it->get<std::int64_t>());
}

// If `object` has the member `key`, stores it in `target`. It must be the
// name of a log level.
void readLogLevel(const json& object, std::string_view section, const char* key, LogLevel& target)
{
    const auto it = object.find(key);
    if (it == object.end()) {
        return;
    }
    const auto level = it->is_string() ? parseLogLevel(it->get<std::string>()) : std::nullopt;
    if (!level) {
        throw ConfigError(joinPath(section, key) +
                          ": expected one of \"trace\", \"debug\", \"info\", \"warn\", "
                          "\"error\", \"off\", got " +
                          it->dump());
    }
    target = *level;
}

} // namespace

Config parseConfig(std::string_view jsonText)
{
    json root;
    try {
        root = json::parse(jsonText, /*cb=*/nullptr, /*allow_exceptions=*/true,
                           /*ignore_comments=*/true);
    } catch (const json::parse_error& error) {
        throw ConfigError(std::string{"invalid JSON: "} + error.what());
    }
    if (!root.is_object()) {
        throw ConfigError("expected a JSON object at the top level, got " + root.dump());
    }
    rejectUnknownKeys(root, "configuration", {"device", "network", "logging"});

    Config config; // starts with every default value

    if (const json* device = findSection(root, "device")) {
        rejectUnknownKeys(
            *device, "device",
            {"manufacturer", "model", "firmwareVersion", "serialNumber", "hardwareId"});
        readString(*device, "device", "manufacturer", config.device.manufacturer);
        readString(*device, "device", "model", config.device.model);
        readString(*device, "device", "firmwareVersion", config.device.firmwareVersion);
        readString(*device, "device", "serialNumber", config.device.serialNumber);
        readString(*device, "device", "hardwareId", config.device.hardwareId);
    }

    if (const json* network = findSection(root, "network")) {
        rejectUnknownKeys(*network, "network", {"bindAddress", "httpPort"});
        readString(*network, "network", "bindAddress", config.network.bindAddress);
        readPort(*network, "network", "httpPort", config.network.httpPort);
    }

    if (const json* logging = findSection(root, "logging")) {
        rejectUnknownKeys(*logging, "logging", {"level"});
        readLogLevel(*logging, "logging", "level", config.logging.level);
    }

    return config;
}

Config loadConfigFile(const std::filesystem::path& path)
{
    std::ifstream file{path};
    if (!file) {
        throw ConfigError("cannot open configuration file \"" + path.string() + "\"");
    }
    std::ostringstream text;
    text << file.rdbuf();

    try {
        return parseConfig(text.str());
    } catch (const ConfigError& error) {
        // Add the file name, so the user knows which file to fix.
        throw ConfigError(path.string() + ": " + error.what());
    }
}

} // namespace onvif_emu::core
