/*
 * fn_081cc354 — S865 CM4 image, flash 0x081cc354, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Task DM hand candidate from the listing (the batch-1 candidate
 * returned the loaded field; the listing returns a0 unchanged).
 *
 * Original disassembly:
 *   ldr r3, [r0, #0x50]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cc354(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    /* The load into scratch r3 is preserved (volatile): its fault
     * behaviour on a bad a0 is part of the function's semantics.
     * The return value is a0 unchanged. */
    volatile uint32_t loaded =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x50);
    (void)loaded;
    return a0;
}
