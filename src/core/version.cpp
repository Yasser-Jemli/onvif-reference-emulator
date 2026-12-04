// SPDX-License-Identifier: Apache-2.0
// Copyright (c) the onvif-reference-emulator contributors

#include "core/version.hpp"

#include <string>

namespace onvif_emu::core {

std::string versionString()
{
    std::string text{kProjectName};
    text += ' ';
    text += kVersion;
    return text;
}

}  // namespace onvif_emu::core
