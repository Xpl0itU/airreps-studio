/*
 * fn_081cc354 — S705 CM4 image, flash 0x081cc354, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r0, #0x50]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cc354(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    (void)a2;
    (void)a3;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x50);
    (void)r3;
    return a0;
}
