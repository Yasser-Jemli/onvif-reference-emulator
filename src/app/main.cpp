// SPDX-License-Identifier: Apache-2.0
// Copyright (c) the onvif-reference-emulator contributors
//
// Entry point of the emulator: reads the command line and the configuration,
// sets up logging, and (in later phases) builds every layer and runs them.

#include <cstdlib>
#include <exception>
#include <string>

#include <CLI/CLI.hpp>

#include "core/config.hpp"
#include "core/logging.hpp"
#include "core/version.hpp"

namespace core = onvif_emu::core;

namespace {

// Everything main() does, once the command line is parsed. Returns the
// program's exit code.
int run(const std::string& configPath, const std::string& logLevelOverride)
{
    // Log at "info" until the configuration says otherwise, so that problems
    // while reading the configuration can already be reported.
    core::initLogging(core::LogLevel::kInfo);
    const auto log = core::getLogger("app");

    core::Config config; // built-in defaults
    if (!configPath.empty()) {
        try {
            config = core::loadConfigFile(configPath);
        } catch (const core::ConfigError& error) {
            log->error("{}", error.what());
            return EXIT_FAILURE;
        }
    }

    // The command line wins over the configuration file. The value was
    // already validated by CLI11, so parseLogLevel() cannot fail here.
    const auto level =
        logLevelOverride.empty() ? config.logging.level : *core::parseLogLevel(logLevelOverride);
    core::setLogLevel(level);

    log->info("{} starting", core::versionString());
    log->info("configuration: {}", configPath.empty() ? "built-in defaults" : configPath);
    log->info("device: {} {}, firmware {}, serial number {}", config.device.manufacturer,
              config.device.model, config.device.firmwareVersion, config.device.serialNumber);
    log->debug("HTTP server will listen on {}:{}", config.network.bindAddress,
               config.network.httpPort);
    log->info("nothing to run yet: see docs/ROADMAP.md");
    return EXIT_SUCCESS;
}

} // namespace

int main(int argc, char** argv)
{
    CLI::App app{"ONVIF reference emulator: a virtual ONVIF device", "onvif-emulator"};
    app.set_version_flag("-V,--version", core::versionString());

    std::string configPath;
    app.add_option("-c,--config", configPath, "Device configuration file (JSON)")
        ->check(CLI::ExistingFile);

    std::string logLevel;
    app.add_option("-l,--log-level", logLevel, "Log level, overrides the configuration file")
        ->check(CLI::IsMember({"trace", "debug", "info", "warn", "error", "off"}));

    // CLI11_PARSE handles --help and --version itself, and exits with an
    // error message if the arguments are invalid.
    CLI11_PARSE(app, argc, argv);

    // Last line of defence: an unexpected exception must not end the program
    // without a message.
    try {
        return run(configPath, logLevel);
    } catch (const std::exception& error) {
        core::getLogger("app")->critical("unexpected error: {}", error.what());
        return EXIT_FAILURE;
    }
}
