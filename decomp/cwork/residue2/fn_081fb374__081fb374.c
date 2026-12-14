/*
 * fn_081fb374 — S865 CM4 image, flash 0x081fb374, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r3, #0
 * .L81fb378_081fb374:
 *   sxtb r4, r3
 *   cmp r2, r4
 *   bgt .L81fb380_081fb374
 *   pop {r4, pc}
 * .L81fb380_081fb374:
 *   ldr.w r4, [r1, r3, lsl #2]
 *   str.w r4, [r0, r3, lsl #2]
 *   adds r3, #1
 *   b .L81fb378_081fb374
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fb374(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r4;

L81fb378_081fb374:
    r4 = (uint32_t)(int32_t)(int8_t)(uint8_t)r3; /* sxtb r4, r3 */
    if ((int32_t)a2 > (int32_t)r4) {
        goto L81fb380_081fb374;
    }
    return a0;

L81fb380_081fb374:
    r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + (r3 << 2));
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + (r3 << 2)) = r4;
    r3 = r3 + 1;
    goto L81fb378_081fb374;
}
