# SPDX-License-Identifier: Apache-2.0
# Copyright (c) the onvif-reference-emulator contributors
#
# onvif_emu_set_warnings(<target>)
#
# Turns on a strict set of compiler warnings for one of OUR targets. It is
# never applied to third-party code, which we do not control.

function(onvif_emu_set_warnings target)
    if(MSVC)
        set(warnings
            /W4             # high warning level
            /permissive-    # standard-conforming mode
        )
        if(ONVIF_EMU_WARNINGS_AS_ERRORS)
            list(APPEND warnings /WX)
        endif()
    else()
        # GCC and Clang share these flags.
        set(warnings
            -Wall
            -Wextra
            -Wpedantic
            -Wshadow                # a variable hides another one with the same name
            -Wnon-virtual-dtor      # class with virtual functions but no virtual destructor
            -Woverloaded-virtual    # a function hides a virtual function of the base class
            -Wcast-align
            -Wnull-dereference
            -Wformat=2
        )
        if(ONVIF_EMU_WARNINGS_AS_ERRORS)
            list(APPEND warnings -Werror)
        endif()
    endif()

    target_compile_options(${target} PRIVATE ${warnings})
endfunction()
