# SPDX-License-Identifier: Apache-2.0
# Copyright (c) the onvif-reference-emulator contributors
#
# app: the executable. It wires all layers together (docs/ARCHITECTURE.md §2).

add_executable(onvif-emulator
    main.cpp
)

target_link_libraries(onvif-emulator
    PRIVATE
        onvif_emu::core
        CLI11::CLI11
)

onvif_emu_set_warnings(onvif-emulator)
onvif_emu_enable_sanitizers(onvif-emulator)
