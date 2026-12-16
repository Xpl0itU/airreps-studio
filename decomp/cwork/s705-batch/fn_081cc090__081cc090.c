/*
 * fn_081cc090 — S705 CM4 image, flash 0x081cc090, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #5
 *   bhi .L81cc0a6_081cc090
 *   tbb.w [pc, r0]
 *   lsls r7, r1, #0xc
 *   lsrs r1, r2, #0x20
 *   lsrs r5, r2, #0xc
 *   movs r3, #1
 *   strb r3, [r1]
 *   movs r3, #0
 *   strb r3, [r1, #1]
 * .L81cc0a6_081cc090:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cc090(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    if (r0 > 5) {
        goto L81cc0a6_081cc090;
    }
    if (r0 == 1) {
        r3 = 1;
        *(uint8_t *)(uintptr_t)r1 = (uint8_t)r3;
        r3 = 0;
        *(uint8_t *)((uint8_t *)(uintptr_t)r1 + 1) = (uint8_t)r3;
    }
L81cc0a6_081cc090:
    (void)r2;
    return r0;
}
