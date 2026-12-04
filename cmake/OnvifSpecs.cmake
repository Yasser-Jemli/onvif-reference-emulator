# SPDX-License-Identifier: Apache-2.0
# Copyright (c) the onvif-reference-emulator contributors
#
# Official ONVIF WSDL and XSD files (see ADR-0011).
#
# Downloads the release archive of https://github.com/onvif/specs, checks its
# SHA-256 checksum, and unpacks it into third_party/onvif-specs/ (ignored by
# git). The files are never modified: they are published under the ONVIF
# no-derivatives licence.
#
# Result: ONVIF_EMU_SPECS_DIR points to the unpacked release, for example
#   ${ONVIF_EMU_SPECS_DIR}/wsdl/ver10/device/wsdl/devicemgmt.wsdl
#
# To move to a newer spec release: change the version and the checksum below
# (sha256sum of the .tar.gz), and say so in the pull request.

set(ONVIF_EMU_SPECS_VERSION "26.06")
set(ONVIF_EMU_SPECS_SHA256  "ce23dda11234a006327884edd9c275379c8f11b486b5ec56a26960240e4f4edc")

include(FetchContent)

FetchContent_Declare(onvif_specs
    URL      "https://github.com/onvif/specs/archive/refs/tags/${ONVIF_EMU_SPECS_VERSION}.tar.gz"
    URL_HASH "SHA256=${ONVIF_EMU_SPECS_SHA256}"
    # Unpack into the source tree rather than the build directory, so the
    # files are easy to find and read, and shared by every build preset.
    SOURCE_DIR "${PROJECT_SOURCE_DIR}/third_party/onvif-specs")

# The archive has no CMakeLists.txt, so MakeAvailable only downloads and
# unpacks it: these are data files, nothing is added to the build.
message(STATUS "ONVIF specifications ${ONVIF_EMU_SPECS_VERSION}: third_party/onvif-specs")
FetchContent_MakeAvailable(onvif_specs)

set(ONVIF_EMU_SPECS_DIR "${onvif_specs_SOURCE_DIR}")

# Fail early with a clear message if the archive layout ever changes.
if(NOT EXISTS "${ONVIF_EMU_SPECS_DIR}/wsdl/ver10/device/wsdl/devicemgmt.wsdl")
    message(FATAL_ERROR
        "ONVIF specifications not found in ${ONVIF_EMU_SPECS_DIR}. "
        "Delete that directory and configure again.")
endif()
