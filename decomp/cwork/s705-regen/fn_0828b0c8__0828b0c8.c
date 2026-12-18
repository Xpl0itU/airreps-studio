/*
 * fn_0828b0c8 — S705 CM4 image, flash 0x0828B0C8, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r6, #0x1a
 *   ite eq
 *   moveq r3, #7
 *   movne r3, #0
 *   strb r3, [r4]
 *   b ext_0828b00c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828b00c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828b0c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3;
    uint32_t r4 = 0;
    uint32_t r6 = 0;
    (void)a3;
    if (r6 == 0x1a) {
        r3 = 7;
    } else {
        r3 = 0;
    }
    *(uint8_t *)((uint8_t *)(uintptr_t)r4) = (uint8_t)r3;
    return ext_0828b00c(r0, r1, r2, r3);
}
