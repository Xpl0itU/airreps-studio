/*
 * fn_0828dbfc — S705 CM4 image, flash 0x0828dbfc, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L828dc14_0828dbfc
 *   movs r3, #1
 *   lsl.w r2, r3, r1
 *   ldrh r3, [r0, #0x24]
 *   add r1, r0
 *   bic.w r3, r3, r2
 *   strh r3, [r0, #0x24]
 *   movs r3, #0
 *   strb.w r3, [r1, #0x26]
 * .L828dc14_0828dbfc:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828dbfc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2, r3;
    (void)a2;
    (void)a3;
    if (r0 != 0) {
        r3 = 1;
        r2 = r3 << r1;
        r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0x24);
        r1 = r1 + r0;
        r3 = r3 & ~r2;
        *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0x24) = (uint16_t)r3;
        r3 = 0;
        *(uint8_t *)((uint8_t *)(uintptr_t)r1 + 0x26) = (uint8_t)r3;
    }
    return r0;
}
