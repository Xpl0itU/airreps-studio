/*
 * fn_0835bec2 — S865 CM4 image, flash 0x0835bec2, 26 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   adds r2, r1, r0
 *   movs r3, #0
 * .L835bec8_0835bec2:
 *   cmp r1, r2
 *   bne .L835bed4_0835bec2
 *   sdiv.w r0, r3, r0
 *   sxtb r0, r0
 *   pop {r4, pc}
 * .L835bed4_0835bec2:
 *   ldrsb.w r4, [r1], #1
 *   add r3, r4
 *   b .L835bec8_0835bec2
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835bec2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a1 + a0;
    uint32_t r3 = 0;
    uint32_t r1 = a1;
    uint32_t r4;
    uint32_t r0 = a0;

L835bec8_0835bec2:
    if (r1 != r2) {
        goto L835bed4_0835bec2;
    }
    r0 = (uint32_t)((int32_t)r3 / (int32_t)r0); /* sdiv.w r0, r3, r0 */
    r0 = (uint32_t)(int32_t)(int8_t)(uint8_t)r0; /* sxtb r0, r0 */
    return r0;

L835bed4_0835bec2:
    r4 = (uint32_t)(int32_t)*(int8_t *)(uintptr_t)r1; /* ldrsb.w r4, [r1], #1 */
    r1 = r1 + 1;
    r3 = r3 + r4;
    goto L835bec8_0835bec2;
}
