/*
 * Memfault platform port for nRF54L15 Bare Metal SDK
 */

#include "memfault/components.h"
#include "memfault/ports/reboot_reason.h"
#include <nrf.h>
#include <stdio.h>
#include <stdarg.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(memfault, CONFIG_BLE_LBS_SAMPLE_LOG_LEVEL);

// Platform initialization
int memfault_platform_boot(void) {
    // Initialize Memfault SDK
    memfault_build_info_dump();
    memfault_device_info_dump();
    return 0;
}

// Device information - customize these for your product
void memfault_platform_get_device_info(sMemfaultDeviceInfo *info) {
    // Hardware version
    info->device_serial = "nRF54L15-DEMO";
    info->software_type = "nrf54l-ble-lbs";
    info->software_version = "1.0.0+memfault";
    info->hardware_version = "nrf54l15dk";
}

// Reboot reason tracking (using Nordic's RESETREAS register)
void memfault_reboot_reason_get(sResetBootupInfo *info) {
    const uint32_t reset_reason = NRF_RESET->RESETREAS;

    eMemfaultRebootReason reason = kMfltRebootReason_Unknown;

    if (reset_reason & RESET_RESETREAS_RESETPIN_Msk) {
        reason = kMfltRebootReason_PinReset;
    // nRF54L15 has multiple watchdog instances (DOG0, DOG1, etc.)
    } else if ((reset_reason & RESET_RESETREAS_DOG0_Msk) ||
               (reset_reason & RESET_RESETREAS_DOG1_Msk)) {
        reason = kMfltRebootReason_HardwareWatchdog;
    } else if (reset_reason & RESET_RESETREAS_SREQ_Msk) {
        reason = kMfltRebootReason_SoftwareReset;
    } else if (reset_reason & RESET_RESETREAS_LOCKUP_Msk) {
        reason = kMfltRebootReason_Lockup;
    }

    *info = (sResetBootupInfo){
        .reset_reason_reg = reset_reason,
        .reset_reason = reason,
    };

    // Clear the reset reason register
    NRF_RESET->RESETREAS = reset_reason;
}

// Minimal logging implementation
void memfault_platform_log(eMemfaultPlatformLogLevel level, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);

    // Format the log message into a buffer
    char log_buf[128];
    vsnprintf(log_buf, sizeof(log_buf), fmt, args);

    // Log using Zephyr's logging backend
    switch (level) {
        case kMemfaultPlatformLogLevel_Debug:
            LOG_DBG("%s", log_buf);
            break;
        case kMemfaultPlatformLogLevel_Info:
            LOG_INF("%s", log_buf);
            break;
        case kMemfaultPlatformLogLevel_Warning:
            LOG_WRN("%s", log_buf);
            break;
        case kMemfaultPlatformLogLevel_Error:
            LOG_ERR("%s", log_buf);
            break;
        default:
            break;
    }

    va_end(args);
}

// System time (milliseconds since boot)
uint64_t memfault_platform_get_time_since_boot_ms(void) {
    // TODO: Implement using a timer - for now return 0
    return 0;
}

// Halt if debugger is attached
void memfault_platform_halt_if_debugging(void) {
    if (CoreDebug->DHCSR & CoreDebug_DHCSR_C_DEBUGEN_Msk) {
        __asm("bkpt 0");
    }
}

// System reboot
void memfault_platform_reboot(void) {
    NVIC_SystemReset();
    while (1) {} // Should never reach here
}
