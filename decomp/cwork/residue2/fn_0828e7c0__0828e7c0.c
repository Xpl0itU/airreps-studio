/*
 * fn_0828e7c0 — S865 CM4 image, flash 0x0828e7c0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb r3, [r0, #8]
 *   cmp r3, #7
 *   bhi .L828e7d0_0828e7c0
 *   cmp r3, #0x3f
 *   beq .L828e7d0_0828e7c0
 *   ldrb r0, [r0, r3]
 *   lsrs r0, r0, #2
 *   bx lr
 * .L828e7d0_0828e7c0:
 *   movs r0, #0x3f
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828e7c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 8);
    uint32_t r0;

    if (r3 > 7) {
        goto L828e7d0_0828e7c0;
    }
    if (r3 == 0x3f) {
        goto L828e7d0_0828e7c0;
    }
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r3);
    r0 = r0 >> 2;
    return r0;

L828e7d0_0828e7c0:
    return 0x3f;
}
