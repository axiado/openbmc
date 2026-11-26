require kw-hal-src.inc
require ax-hal-src.inc
require ax-osal-src.inc
require external-libs-src.inc
require sysmgr-src.inc
require sbl-src.inc
require cmake-tool-src.inc

inherit deploy cmake

OECMAKE_GENERATOR = "Unix Makefiles"

DEPENDS = "cmake-native gcc-arm-none-eabi-native ax-bsp-headers libcaliptra"

SRCREV_FORMAT = "kw-hal_ax-hal_ext-libs_sysmgr_sbl_cmake-tools"

SRC_URI = "${SRC_URI_KW_HAL};name=kw-hal \
           ${SRC_URI_AX_HAL};name=ax-hal;destsuffix=${P}/ax_hal \
           ${SRC_URI_AX_OSAL};name=ax-osal;destsuffix=${P}/ax_osal \
           ${SRC_URI_EXT_LIBS};name=ext-libs;destsuffix=${P}/external_libs \
           ${SRC_URI_SYSMGR};name=sysmgr;destsuffix=${P}/sysmgr_ultra \
           ${SRC_URI_SBL};name=sbl;destsuffix=${P}/boot \
           ${SRC_URI_TOOL};name=cmake-tools;destsuffix=${P}/cmake_tools \
           file://0001-freertos_r52_kernel_support.patch;patchdir=${S}/external_libs/freertos/FreeRTOS-Kernel \
           file://0001-mbedtls-export-montgomery-helpers.patch;patchdir=${S}/external_libs/crypto/mbedtls/Mbed-TLS \
           file://0003-ax_hal-Add-sysroot-into-the-list-of-headers-path.patch;patchdir=${S}/ax_hal \
           file://0004-r52-compile-args-limit-ffreestanding-to-C-and-ASM-on.patch;patchdir=${S} \
           file://0007-ax_hal-allow-caliptra-paths-to-be-set-externally.patch;patchdir=${S}/ax_hal \
           file://0008-base-allow-caliptra-paths-to-be-set-and-skip-in-tree.patch;patchdir=${S} \
           file://0009-boot-Correct-BOOT_BUILD_ROOT-in-CMakeLists.patch;patchdir=${S}/boot \
           file://0010-boot-allow-caliptra-paths-to-be-set-and-skip-in-tree.patch;patchdir=${S}/boot \
           "
