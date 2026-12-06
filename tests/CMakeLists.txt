# SPDX-License-Identifier: Apache-2.0
# Copyright (c) the onvif-reference-emulator contributors
#
# Unit tests (ADR-0008). tests/unit mirrors src/: the tests for
# src/core/version.cpp live in tests/unit/core/version_test.cpp.

include(GoogleTest)

add_executable(onvif_emu_unit_tests
    unit/core/config_test.cpp
    unit/core/logging_test.cpp
    unit/core/version_test.cpp
)

target_link_libraries(onvif_emu_unit_tests
    PRIVATE
        onvif_emu::core
        GTest::gtest_main   # provides main() for the test executable
)

# Lets tests find files in the source tree, such as config/default.json.
target_compile_definitions(onvif_emu_unit_tests
    PRIVATE ONVIF_EMU_SOURCE_DIR="${PROJECT_SOURCE_DIR}")

onvif_emu_set_warnings(onvif_emu_unit_tests)
onvif_emu_enable_sanitizers(onvif_emu_unit_tests)

# Register every TEST() with CTest, so `ctest` runs and reports each one.
gtest_discover_tests(onvif_emu_unit_tests)
