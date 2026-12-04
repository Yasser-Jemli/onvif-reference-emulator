// SPDX-License-Identifier: Apache-2.0
// Copyright (c) the onvif-reference-emulator contributors
//
// Entry point of the emulator. For now it only parses the command line.
// As layers are added, main() will build them and wire them together.

#include <iostream>

#include <CLI/CLI.hpp>

#include "core/version.hpp"

int main(int argc, char** argv)
{
    CLI::App app{"ONVIF reference emulator: a virtual ONVIF device", "onvif-emulator"};
    app.set_version_flag("-V,--version", onvif_emu::core::versionString());

    // CLI11_PARSE handles --help and --version itself, and exits with an
    // error message if the arguments are invalid.
    CLI11_PARSE(app, argc, argv);

    std::cout << onvif_emu::core::versionString() << '\n'
              << "Nothing to run yet: see docs/ROADMAP.md.\n";
    return 0;
}
