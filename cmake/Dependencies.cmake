# SPDX-License-Identifier: Apache-2.0
# Copyright (c) the onvif-reference-emulator contributors
#
# Third-party libraries (see ADR-0009).
#
# Small C++ libraries are downloaded at configure time with FetchContent and
# pinned to an exact release tag, so every build uses the same code. Large
# system libraries (GStreamer, libmicrohttpd, libxml2, OpenSSL) will be found
# with pkg-config when the layers that need them are added.

include(FetchContent)

# CLI11: command-line parsing. BSD-3-Clause.
FetchContent_Declare(CLI11
    GIT_REPOSITORY https://github.com/CLIUtils/CLI11.git
    GIT_TAG        v2.7.2
    GIT_SHALLOW    TRUE)
FetchContent_MakeAvailable(CLI11)

# GoogleTest: unit tests only, never shipped. BSD-3-Clause.
if(ONVIF_EMU_BUILD_TESTS)
    FetchContent_Declare(googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        v1.18.0
        GIT_SHALLOW    TRUE)
    # We only need GoogleTest and GoogleMock themselves, not their install rules.
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    # On Windows, link GoogleTest with the same C runtime as our code.
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()
