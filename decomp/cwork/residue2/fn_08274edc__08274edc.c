/*
 * fn_08274edc — S865 CM4 image, flash 0x08274edc, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrh r2, [r0, #0x14]
 *   ldrh r3, [r1]
 *   tst r2, r3
 *   ite ne
 *   movne r0, #1
 *   moveq r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08274edc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x14);
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 0);
    uint32_t r0;

    if ((r2 & r3) != 0) {
        r0 = 1;
    } else {
        r0 = 0;
    }
    return r0;
}
