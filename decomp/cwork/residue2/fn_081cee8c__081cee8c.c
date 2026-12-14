/*
 * fn_081cee8c — S865 CM4 image, flash 0x081cee8c, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   adds r3, r0, #4
 *   movs r0, #0
 * .L81cee90_081cee8c:
 *   ldr.w r2, [r3, #-0x4]
 *   adds r3, #8
 *   cbnz r2, .L81cee9a_081cee8c
 *   bx lr
 * .L81cee9a_081cee8c:
 *   ldr.w r1, [r3, #-0x8]
 *   mla.w r0, r1, r2, r0
 *   b .L81cee90_081cee8c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cee8c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0 + 4;
    uint32_t r0 = 0;
    uint32_t r1;
    uint32_t r2;

L81cee90_081cee8c:
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 - 4);
    r3 = r3 + 8;
    if (r2 != 0) {
        goto L81cee9a_081cee8c;
    }
    return r0;

L81cee9a_081cee8c:
    r1 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 - 8);
    r0 = r1 * r2 + r0; /* mla.w r0, r1, r2, r0 */
    goto L81cee90_081cee8c;
}
