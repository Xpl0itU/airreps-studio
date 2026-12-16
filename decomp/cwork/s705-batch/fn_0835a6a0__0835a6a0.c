/*
 * fn_0835a6a0 — S705 CM4 image, flash 0x0835a6a0, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x1c]
 *   add.w r0, r1, r0, lsl #4
 *   ldrh.w r3, [r3, r0, lsl #1]
 *   lsls r2, r3, #0x14
 *   bmi .L835a6ba_0835a6a0
 *   tst.w r3, #0x400
 *   ite ne
 *   movne r0, #3
 *   moveq r0, #1
 *   bx lr
 *   .L835a6ba_0835a6a0:
 *   movs r0, #5
 *   bx lr
 *   .word 0x14208fec  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835a6a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2;
    uint32_t r3 = 0x14208fec;
    r0 = r1 + (r0 << 4);
    r3 = *(uint16_t *)(uintptr_t)(r3 + (r0 << 1));
    r2 = r3 << 0x14;
    if ((int32_t)r2 < 0) {
        return 5;
    }
    if ((r3 & 0x400) != 0) {
        r0 = 3;
    } else {
        r0 = 1;
    }
    return r0;
}
