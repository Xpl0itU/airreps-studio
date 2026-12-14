/*
 * fn_0828f146 — S865 CM4 image, flash 0x0828f146, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb.w r0, [r0, #0x2c]
 *   lsrs r0, r0, #4
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828f146(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x2c);

    r0 = r0 >> 4;
    return r0;
}
