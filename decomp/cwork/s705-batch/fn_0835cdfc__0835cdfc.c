/*
 * fn_0835cdfc — S705 CM4 image, flash 0x0835cdfc, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   strb r1, [r0, #6]
 *   subs r1, #1
 *   strb r1, [r0, #5]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835cdfc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 6) = a1;
    a1 -= 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 5) = a1;
    return a0;
}
