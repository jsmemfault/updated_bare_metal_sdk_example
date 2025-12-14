/*
 * Memfault logging configuration for nRF54L15 Bare Metal SDK
 */

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

// Map Memfault log levels to Zephyr log levels
#define MEMFAULT_LOG_LEVEL_DEBUG 0
#define MEMFAULT_LOG_LEVEL_INFO 1
#define MEMFAULT_LOG_LEVEL_WARN 2
#define MEMFAULT_LOG_LEVEL_ERROR 3

// Set minimum log level
#ifndef MEMFAULT_LOG_LEVEL
#define MEMFAULT_LOG_LEVEL MEMFAULT_LOG_LEVEL_INFO
#endif

// Define log macros - these will use the Zephyr logging backend
#define MEMFAULT_LOG_DEBUG(fmt, ...)
#define MEMFAULT_LOG_INFO(fmt, ...)
#define MEMFAULT_LOG_WARN(fmt, ...)
#define MEMFAULT_LOG_ERROR(fmt, ...)

// Raw log macro (used internally by Memfault)
#define MEMFAULT_LOG_RAW(fmt, ...)

#ifdef __cplusplus
}
#endif
