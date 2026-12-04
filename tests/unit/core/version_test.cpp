// SPDX-License-Identifier: Apache-2.0
// Copyright (c) the onvif-reference-emulator contributors

#include "core/version.hpp"

#include <string>

#include <gtest/gtest.h>

namespace onvif_emu::core {
namespace {

TEST(Version, ComponentsMatchVersionString)
{
    const std::string expected = std::to_string(kVersionMajor) + '.' +
                                 std::to_string(kVersionMinor) + '.' +
                                 std::to_string(kVersionPatch);
    EXPECT_EQ(kVersion, expected);
}

TEST(Version, VersionStringIsProjectNameThenVersion)
{
    const std::string expected = std::string{kProjectName} + ' ' + std::string{kVersion};
    EXPECT_EQ(versionString(), expected);
}

}  // namespace
}  // namespace onvif_emu::core
