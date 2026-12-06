// SPDX-License-Identifier: Apache-2.0
// Copyright (c) the onvif-reference-emulator contributors
//
// Logging for the whole program, built on spdlog.
//
// Each component asks for its own named logger, so every line says where it
// comes from:
//
//   auto log = core::getLogger("http");
//   log->info("listening on port {}", port);
//   // 2026-12-06 19:50:01.123 [info] [http] listening on port 8080
//
// The {} placeholders are filled in by the fmt library (bundled with spdlog).

#pragma once

#include <memory>
#include <optional>
#include <string>
#include <string_view>

#include <spdlog/logger.h>

namespace onvif_emu::core {

/// How much to log, from the most verbose level to none at all.
enum class LogLevel { kTrace, kDebug, kInfo, kWarn, kError, kOff };

/// Parses "trace", "debug", "info", "warn", "error" or "off".
/// Returns std::nullopt for any other text.
[[nodiscard]] std::optional<LogLevel> parseLogLevel(std::string_view text);

/// The name of a level: the inverse of parseLogLevel().
[[nodiscard]] std::string_view toString(LogLevel level);

/// Sets up logging for the whole program. Call it once, at the start of main().
/// Output goes to stderr, so stdout stays free for program output such as
/// `--version`.
void initLogging(LogLevel level);

/// Changes the level of every logger, existing and future.
void setLogLevel(LogLevel level);

/// Returns the logger of one component (for example "app", "http", "soap"),
/// creating it on first use. Thread-safe.
[[nodiscard]] std::shared_ptr<spdlog::logger> getLogger(const std::string& component);

} // namespace onvif_emu::core
