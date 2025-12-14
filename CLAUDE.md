# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This project is an updated version of the Memfault + NRF5 SDK bare metal example (original: https://github.com/memfault/memfault-firmware-sdk/tree/master/examples/nrf5), adapted for the newly-released "Bare Metal" SDK from Nordic designed for the nRF54 series parts.

## Technology Stack

- **Target Hardware**: Nordic nRF54 series microcontrollers
- **SDK**: Nordic Bare Metal SDK (newer generation for nRF54 series)
- **Firmware Framework**: Memfault firmware SDK for crash reporting and diagnostics
- **Programming Model**: Bare metal (no RTOS)

## Architecture Notes

This is a bare metal embedded firmware project, meaning:
- No operating system or RTOS abstraction
- Direct hardware register access and peripheral control
- Event-driven or polling-based architecture typical for bare metal systems
- Integration with Memfault SDK for device monitoring, crash reporting, and OTA updates

## Expected Project Structure

When code is added, expect:
- Memfault SDK integration files (coredump handlers, metrics, events)
- Nordic nRF54 peripheral drivers and initialization code
- Linker scripts for memory layout specific to the target nRF54 variant
- Startup code and interrupt vector tables
- Main application loop and initialization sequence

## Development Considerations

- Follow Nordic's Bare Metal SDK conventions for the nRF54 series
- Maintain compatibility with Memfault SDK integration patterns
- Be mindful of memory constraints typical in embedded systems
- Ensure proper initialization ordering for peripherals and Memfault components
