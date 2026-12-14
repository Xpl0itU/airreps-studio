/*
 * fn_0827898c — S865 CM4 image, flash 0x0827898c, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r0, [r0]
 *   cbz r0, .L827899c_0827898c
 *   ldr r3, [r0, #4]
 *   bics.w r3, r1, r3
 *   ite eq
 *   moveq r0, #1
 *   movne r0, #0
 * .L827899c_0827898c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827898c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)(uintptr_t)a0;

    if (r0 == 0) {
        goto L827899c_0827898c;
    }
    {
        uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4);
        uint32_t t = a1 & ~r3;

        if (t == 0) {
            r0 = 1;
        } else {
            r0 = 0;
        }
    }
L827899c_0827898c:
    return r0;
}
