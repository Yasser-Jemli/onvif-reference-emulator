# SPDX-License-Identifier: Apache-2.0
# Copyright (c) the onvif-reference-emulator contributors
#
# onvif_emu_enable_sanitizers(<target>)
#
# When ONVIF_EMU_ENABLE_SANITIZERS is ON, instruments a target with
# AddressSanitizer (memory errors: use-after-free, buffer overflows, leaks)
# and UndefinedBehaviorSanitizer (integer overflow, invalid casts, ...).
# The program runs slower, but bugs crash immediately with a clear report.

function(onvif_emu_enable_sanitizers target)
    if(NOT ONVIF_EMU_ENABLE_SANITIZERS)
        return()
    endif()

    if(MSVC)
        target_compile_options(${target} PRIVATE /fsanitize=address)
    else()
        set(flags -fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all)
        target_compile_options(${target} PRIVATE ${flags})
        target_link_options(${target} PRIVATE ${flags})
    endif()
endfunction()
