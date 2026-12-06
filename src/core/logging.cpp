// SPDX-License-Identifier: Apache-2.0
// Copyright (c) the onvif-reference-emulator contributors

#include "core/logging.hpp"

#include <mutex>

#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>

namespace onvif_emu::core {
namespace {

// Example: 2026-12-06 19:50:01.123 [info] [http] listening on port 8080
// %^ and %$ mark the part that is coloured according to the level.
constexpr const char* kPattern = "%Y-%m-%d %H:%M:%S.%e [%^%l%$] [%n] %v";

// The one destination shared by every logger, so that lines written by
// different threads never get mixed together. A function-local static is
// created the first time the function runs, and C++ guarantees that this
// creation is thread-safe.
spdlog::sink_ptr consoleSink()
{
    static const auto sink = std::make_shared<spdlog::sinks::stderr_color_sink_mt>();
    return sink;
}

// Protects the "look up, or create and register" sequence in getLogger().
std::mutex& loggerMutex()
{
    static std::mutex mutex;
    return mutex;
}

spdlog::level::level_enum toSpdlog(LogLevel level)
{
    switch (level) {
    case LogLevel::kTrace:
        return spdlog::level::trace;
    case LogLevel::kDebug:
        return spdlog::level::debug;
    case LogLevel::kInfo:
        return spdlog::level::info;
    case LogLevel::kWarn:
        return spdlog::level::warn;
    case LogLevel::kError:
        return spdlog::level::err;
    case LogLevel::kOff:
        return spdlog::level::off;
    }
    return spdlog::level::info; // unreachable: every enumerator is handled above
}

} // namespace

std::optional<LogLevel> parseLogLevel(std::string_view text)
{
    for (auto level : {LogLevel::kTrace, LogLevel::kDebug, LogLevel::kInfo, LogLevel::kWarn,
                       LogLevel::kError, LogLevel::kOff}) {
        if (text == toString(level)) {
            return level;
        }
    }
    return std::nullopt;
}

std::string_view toString(LogLevel level)
{
    switch (level) {
    case LogLevel::kTrace:
        return "trace";
    case LogLevel::kDebug:
        return "debug";
    case LogLevel::kInfo:
        return "info";
    case LogLevel::kWarn:
        return "warn";
    case LogLevel::kError:
        return "error";
    case LogLevel::kOff:
        return "off";
    }
    return "info"; // unreachable: every enumerator is handled above
}

void initLogging(LogLevel level)
{
    spdlog::set_pattern(kPattern);
    spdlog::set_level(toSpdlog(level));
    // Warnings and errors are written out immediately, even if the program
    // crashes right after.
    spdlog::flush_on(spdlog::level::warn);
}

void setLogLevel(LogLevel level)
{
    spdlog::set_level(toSpdlog(level));
}

std::shared_ptr<spdlog::logger> getLogger(const std::string& component)
{
    const std::lock_guard<std::mutex> lock{loggerMutex()};
    if (auto existing = spdlog::get(component)) {
        return existing;
    }
    auto logger = std::make_shared<spdlog::logger>(component, consoleSink());
    // Registers the logger and gives it the global pattern and level.
    spdlog::initialize_logger(logger);
    return logger;
}

} // namespace onvif_emu::core
