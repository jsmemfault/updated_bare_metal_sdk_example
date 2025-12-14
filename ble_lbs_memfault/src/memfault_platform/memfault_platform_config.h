/*
 * Memfault platform configuration for nRF54L15 Bare Metal SDK
 */

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <zephyr/sys/__assert.h>

// Define platform features
#define MEMFAULT_PLATFORM_HAS_LOG_CONFIG 1

// Coredump configuration
#define MEMFAULT_COREDUMP_COLLECT_LOG_REGIONS 0
#define MEMFAULT_COREDUMP_COLLECT_MEMORY_REGIONS 1

// Event storage configuration
#define MEMFAULT_EVENT_STORAGE_SIZE 512

// Metrics configuration
#define MEMFAULT_METRICS_HEARTBEAT_INTERVAL_SECS 3600

// Assert configuration (simple implementation for now)
#define MEMFAULT_ASSERT(expr) do { if (!(expr)) while(1); } while(0)
#define MEMFAULT_ASSERT_RECORD(reason) do { while(1); } while(0)

// Platform specific log level
#define MEMFAULT_SDK_LOG_SAVE_DISABLE 1

// Disable unused components
#define MEMFAULT_COREDUMP_COLLECT_BSS_REGIONS 0
#define MEMFAULT_COREDUMP_COLLECT_DATA_REGIONS 0

// Disable trace events (not needed for basic integration)
#define MEMFAULT_EVENT_INCLUDE_TRACE_EVENTS 0

// Disable Memfault's fault handler (conflict with SoftDevice handler)
#define MEMFAULT_PLATFORM_FAULT_HANDLER_CUSTOM 1

#ifdef __cplusplus
}
#endif
