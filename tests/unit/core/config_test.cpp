// SPDX-License-Identifier: Apache-2.0
// Copyright (c) the onvif-reference-emulator contributors

#include "core/config.hpp"

#include <string>

#include <gtest/gtest.h>

namespace onvif_emu::core {
namespace {

// Checks that parsing `json` throws a ConfigError whose message contains
// `expectedText`.
void expectConfigError(const std::string& json, const std::string& expectedText)
{
    try {
        (void)parseConfig(json);
        FAIL() << "expected a ConfigError for: " << json;
    } catch (const ConfigError& error) {
        EXPECT_NE(std::string{error.what()}.find(expectedText), std::string::npos)
            << "message was: " << error.what();
    }
}

TEST(Config, EmptyObjectGivesDefaults)
{
    const Config config = parseConfig("{}");
    const Config defaults;
    EXPECT_EQ(config.device.manufacturer, defaults.device.manufacturer);
    EXPECT_EQ(config.device.firmwareVersion, std::string{kVersion});
    EXPECT_EQ(config.network.bindAddress, "0.0.0.0");
    EXPECT_EQ(config.network.httpPort, 8080);
    EXPECT_EQ(config.logging.level, LogLevel::kInfo);
}

TEST(Config, ReadsEveryValue)
{
    const Config config = parseConfig(R"({
        "device": {
            "manufacturer": "Acme",
            "model": "Cam 1",
            "firmwareVersion": "2.0",
            "serialNumber": "SN42",
            "hardwareId": "HW7"
        },
        "network": { "bindAddress": "127.0.0.1", "httpPort": 9000 },
        "logging": { "level": "debug" }
    })");
    EXPECT_EQ(config.device.manufacturer, "Acme");
    EXPECT_EQ(config.device.model, "Cam 1");
    EXPECT_EQ(config.device.firmwareVersion, "2.0");
    EXPECT_EQ(config.device.serialNumber, "SN42");
    EXPECT_EQ(config.device.hardwareId, "HW7");
    EXPECT_EQ(config.network.bindAddress, "127.0.0.1");
    EXPECT_EQ(config.network.httpPort, 9000);
    EXPECT_EQ(config.logging.level, LogLevel::kDebug);
}

TEST(Config, MissingKeysKeepTheirDefaults)
{
    const Config config = parseConfig(R"({ "device": { "model": "Only the model" } })");
    EXPECT_EQ(config.device.model, "Only the model");
    EXPECT_EQ(config.device.manufacturer, Config{}.device.manufacturer);
    EXPECT_EQ(config.network.httpPort, 8080);
}

TEST(Config, CommentsAreAllowed)
{
    const Config config = parseConfig(R"({
        // a line comment
        "network": { /* a block comment */ "httpPort": 8081 }
    })");
    EXPECT_EQ(config.network.httpPort, 8081);
}

TEST(Config, RejectsUnknownKeys)
{
    expectConfigError(R"({ "devise": {} })", "unknown key \"devise\"");
    expectConfigError(R"({ "network": { "port": 80 } })", "network: unknown key \"port\"");
}

TEST(Config, RejectsWrongTypes)
{
    expectConfigError(R"({ "device": "Acme" })", "device: expected an object");
    expectConfigError(R"({ "device": { "model": 42 } })", "device.model: expected a string");
    expectConfigError(R"({ "network": { "httpPort": "80" } })", "network.httpPort");
}

TEST(Config, RejectsPortsOutOfRange)
{
    expectConfigError(R"({ "network": { "httpPort": 0 } })", "between 1 and 65535, got 0");
    expectConfigError(R"({ "network": { "httpPort": 70000 } })", "got 70000");
    expectConfigError(R"({ "network": { "httpPort": 80.5 } })", "got 80.5");
}

TEST(Config, RejectsUnknownLogLevel)
{
    expectConfigError(R"({ "logging": { "level": "verbose" } })", "logging.level");
}

TEST(Config, RejectsInvalidJson)
{
    expectConfigError(R"({ "device": )", "invalid JSON");
    expectConfigError("[1, 2, 3]", "expected a JSON object at the top level");
}

TEST(Config, LoadConfigFileReportsMissingFile)
{
    try {
        (void)loadConfigFile("does/not/exist.json");
        FAIL() << "expected a ConfigError";
    } catch (const ConfigError& error) {
        EXPECT_NE(std::string{error.what()}.find("does/not/exist.json"), std::string::npos);
    }
}

// The example shipped in config/ must always be valid.
TEST(Config, DefaultConfigFileIsValid)
{
    const Config config = loadConfigFile(ONVIF_EMU_SOURCE_DIR "/config/default.json");
    EXPECT_EQ(config.network.httpPort, 8080);
}

} // namespace
} // namespace onvif_emu::core
