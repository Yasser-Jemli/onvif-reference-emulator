// SPDX-License-Identifier: Apache-2.0
// Copyright (c) the onvif-reference-emulator contributors

#include "core/logging.hpp"

#include <gtest/gtest.h>

namespace onvif_emu::core {
namespace {

TEST(Logging, ParseLogLevelAcceptsEveryLevelName)
{
    for (auto level : {LogLevel::kTrace, LogLevel::kDebug, LogLevel::kInfo, LogLevel::kWarn,
                       LogLevel::kError, LogLevel::kOff}) {
        EXPECT_EQ(parseLogLevel(toString(level)), level) << "level: " << toString(level);
    }
}

TEST(Logging, ParseLogLevelRejectsUnknownText)
{
    EXPECT_EQ(parseLogLevel(""), std::nullopt);
    EXPECT_EQ(parseLogLevel("verbose"), std::nullopt);
    EXPECT_EQ(parseLogLevel("INFO"), std::nullopt); // names are lower case
}

TEST(Logging, GetLoggerReturnsTheSameLoggerForTheSameComponent)
{
    const auto first = getLogger("test-component");
    const auto second = getLogger("test-component");
    EXPECT_EQ(first, second);
    EXPECT_EQ(first->name(), "test-component");
}

TEST(Logging, GetLoggerReturnsDifferentLoggersForDifferentComponents)
{
    EXPECT_NE(getLogger("test-a"), getLogger("test-b"));
}

} // namespace
} // namespace onvif_emu::core
