/**
 * Linker script for nRF54L15 (Cortex-M33)
 *
 * Memory configuration:
 * - FLASH: 1.5 MB RRAM starting at 0x00000000
 * - RAM:   256 KB SRAM starting at 0x20000000
 *
 * NOTE: These values are based on nRF54L15 specifications but may need
 * adjustment based on your specific configuration and bootloader requirements.
 * Consult the nRF54L15 Product Specification for exact memory layout.
 */

MEMORY
{
  /* Resistive RAM (RRAM) - used as flash */
  FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 0x180000  /* 1.5 MB */

  /* SRAM */
  RAM (rwx)   : ORIGIN = 0x20000000, LENGTH = 0x40000   /* 256 KB */

  /* Reserve space for Memfault coredump storage at end of flash */
  COREDUMP_STORAGE (r) : ORIGIN = 0x00178000, LENGTH = 0x8000  /* 32 KB */
}

/* Stack size - adjust as needed for your application */
_stack_size = 0x2000;  /* 8 KB */

/* Heap size */
_heap_size = 0x4000;   /* 16 KB */

ENTRY(Reset_Handler)

SECTIONS
{
  .text :
  {
    KEEP(*(.isr_vector))
    *(.text*)
    *(.rodata*)

    /* C++ exception handling */
    *(.eh_frame*)

    /* Build ID for Memfault */
    . = ALIGN(4);
    PROVIDE(__start_gnu_build_id_start = .);
    KEEP(*(.note.gnu.build-id))
    PROVIDE(__stop_gnu_build_id_stop = .);

    . = ALIGN(4);
    _etext = .;
  } > FLASH

  /* ARM exception handling */
  .ARM.extab :
  {
    *(.ARM.extab* .gnu.linkonce.armextab.*)
  } > FLASH

  .ARM.exidx :
  {
    __exidx_start = .;
    *(.ARM.exidx* .gnu.linkonce.armexidx.*)
    __exidx_end = .;
  } > FLASH

  /* Data that needs to be initialized */
  .data :
  {
    _sdata = .;
    *(.data*)
    . = ALIGN(4);
    _edata = .;
  } > RAM AT > FLASH

  _sidata = LOADADDR(.data);

  /* Uninitialized data */
  .bss :
  {
    _sbss = .;
    *(.bss*)
    *(COMMON)
    . = ALIGN(4);
    _ebss = .;
  } > RAM

  /* Heap */
  .heap (NOLOAD) :
  {
    . = ALIGN(8);
    _heap_start = .;
    . = . + _heap_size;
    _heap_end = .;
  } > RAM

  /* Stack */
  .stack (NOLOAD) :
  {
    . = ALIGN(8);
    _stack_start = .;
    . = . + _stack_size;
    . = ALIGN(8);
    _stack_end = .;
  } > RAM

  /* Set stack pointer to end of RAM */
  _estack = ORIGIN(RAM) + LENGTH(RAM);

  /* Memfault coredump storage section */
  .mflt_coredump_storage (NOLOAD) :
  {
    . = ALIGN(4);
    _mflt_coredump_storage_start = .;
    KEEP(*(.mflt_coredump_storage))
    . = ALIGN(4);
    _mflt_coredump_storage_end = .;
  } > COREDUMP_STORAGE

  /* Remove debug information */
  /DISCARD/ :
  {
  }
}
