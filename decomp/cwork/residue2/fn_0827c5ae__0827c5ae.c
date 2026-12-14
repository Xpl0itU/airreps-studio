/*
 * fn_0827c5ae — S865 CM4 image, flash 0x0827c5ae, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   adds r0, #4
 * .L827c5b0_0827c5ae:
 *   ldr r0, [r0]
 *   cbz r0, .L827c5ba_0827c5ae
 *   ldrh r3, [r0, #0x16]
 *   cmp r3, r1
 *   bne .L827c5b0_0827c5ae
 * .L827c5ba_0827c5ae:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827c5ae(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 + 4;
    uint32_t r3;

L827c5b0_0827c5ae:
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0);
    if (r0 == 0) {
        goto L827c5ba_0827c5ae;
    }
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0x16);
    if (r3 != a1) {
        goto L827c5b0_0827c5ae;
    }

L827c5ba_0827c5ae:
    return r0;
}
