# SPDX-License-Identifier: Apache-2.0
# Copyright (c) the onvif-reference-emulator contributors
#
# Top-level build file. It declares the project, its options, and then hands
# over to the CMakeLists.txt files in src/ and tests/.

cmake_minimum_required(VERSION 3.20)

# The single source of truth for the version number. It is injected into the
# code through src/core/version.hpp.in (see ADR-0002 and Semantic Versioning).
project(onvif-reference-emulator
    VERSION 0.1.0
    DESCRIPTION "Open-source virtual ONVIF device"
    HOMEPAGE_URL "https://github.com/Yasser-Jemli/onvif-reference-emulator"
    LANGUAGES CXX)

# --- Language standard -------------------------------------------------------
# C++17, strictly: no GNU extensions, so the code stays portable to MSVC.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Write compile_commands.json, used by editors and clang-tidy.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Archives downloaded with FetchContent get the time of extraction as file
# timestamps, so a new archive always triggers a rebuild (CMake 3.24+).
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

# Default to a Debug build when the user did not choose one.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# --- Options -----------------------------------------------------------------
# Every option is prefixed with ONVIF_EMU_ so it cannot clash with options of
# the libraries we pull in.
option(ONVIF_EMU_BUILD_TESTS        "Build the unit tests"                     ON)
option(ONVIF_EMU_WARNINGS_AS_ERRORS "Treat compiler warnings as errors"        OFF)
option(ONVIF_EMU_ENABLE_SANITIZERS  "Build with AddressSanitizer and UBSan"    OFF)

# --- Helpers -----------------------------------------------------------------
list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
include(CompilerWarnings)   # onvif_emu_set_warnings(<target>)
include(Sanitizers)         # onvif_emu_enable_sanitizers(<target>)
include(Dependencies)       # third-party libraries
include(OnvifSpecs)         # ONVIF WSDL/XSD files -> ONVIF_EMU_SPECS_DIR

# --- Code --------------------------------------------------------------------
add_subdirectory(src)

if(ONVIF_EMU_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
