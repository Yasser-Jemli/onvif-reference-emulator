# SPDX-License-Identifier: Apache-2.0
# Copyright (c) the onvif-reference-emulator contributors
#
# core: the device model, event bus, configuration and logging
# (docs/ARCHITECTURE.md §2).

# Generate version.hpp from version.hpp.in, replacing @PROJECT_VERSION@ and
# friends with the values from the top-level project() call. The generated
# file lives in the build directory, never in the source tree.
configure_file(version.hpp.in "${PROJECT_BINARY_DIR}/generated/core/version.hpp" @ONLY)

add_library(onvif_emu_core STATIC
    config.cpp
    logging.cpp
    version.cpp
)
# Alias with a namespace, the modern CMake convention: other targets link to
# onvif_emu::core, and a typo in the name becomes a configure error.
add_library(onvif_emu::core ALIAS onvif_emu_core)

# Code includes headers relative to src/, for example "core/version.hpp".
# PUBLIC: anything that links to core gets the same include paths.
target_include_directories(onvif_emu_core
    PUBLIC
        "${PROJECT_SOURCE_DIR}/src"
        "${PROJECT_BINARY_DIR}/generated"
)

target_link_libraries(onvif_emu_core
    PUBLIC
        # PUBLIC: logging.hpp includes spdlog, so every user of core needs it.
        spdlog::spdlog
    PRIVATE
        # PRIVATE: JSON is only used inside config.cpp, never in a header.
        nlohmann_json::nlohmann_json
)

onvif_emu_set_warnings(onvif_emu_core)
onvif_emu_enable_sanitizers(onvif_emu_core)
