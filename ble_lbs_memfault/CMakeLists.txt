#
# Copyright (c) 2025 Nordic Semiconductor ASA
#
# SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
#

cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(ble_lbs_memfault)

# Memfault SDK integration
set(MEMFAULT_SDK_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/../memfault-firmware-sdk)

# Add Memfault components
# Note: panics component excluded due to HardFault_Handler conflict with SoftDevice
set(MEMFAULT_COMPONENTS
    core
    metrics
    util
)

# Collect Memfault source files
foreach(component ${MEMFAULT_COMPONENTS})
    file(GLOB MEMFAULT_${component}_SOURCES
        ${MEMFAULT_SDK_ROOT}/components/${component}/src/*.c)
    list(APPEND MEMFAULT_SOURCES ${MEMFAULT_${component}_SOURCES})
endforeach()

# Note: Not using nRF5 SDK port files as they are incompatible with Bare Metal SDK
# All platform-specific implementations are in src/memfault_platform/memfault_platform_port.c

# Add Memfault include paths
target_include_directories(app PRIVATE
    ${MEMFAULT_SDK_ROOT}/components/include
    ${MEMFAULT_SDK_ROOT}/ports/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src/memfault_platform
)

# Add application sources
target_sources(app PRIVATE
    src/main.c
    src/memfault_platform/memfault_platform_port.c
    ${MEMFAULT_SOURCES}
)

# Note: GNU build ID linker script commented out for now
# The build ID is useful for firmware version tracking but not required for basic functionality
# zephyr_linker_sources(RODATA sections-builtin-id.ld)
