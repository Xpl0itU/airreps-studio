/*
 * fn_0826e90c — S865 CM4 image, flash 0x0826e90c, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0
 *   strb.w r3, [r0, #0x38]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0826e90c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;

    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x38) = (uint8_t)r3;
    return a0;
}
