/*
 * GNU Build ID linker section for Memfault firmware tracking
 *
 * This adds a unique build ID to the firmware binary that Memfault uses
 * for symbol correlation and version tracking.
 */

/* GNU Build ID section */
SECTION_PROLOGUE(.note.gnu.build-id,,)
{
    PROVIDE_HIDDEN(__start_gnu_build_id_start = .);
    KEEP(*(.note.gnu.build-id))
} GROUP_ROM_LINK_IN(FLASH, FLASH)

/* Memfault Build ID (uses GNU Build ID) */
SECTION_PROLOGUE(.mflt_build_id,,)
{
    KEEP(*(.mflt_build_id))
} GROUP_ROM_LINK_IN(FLASH, FLASH)
