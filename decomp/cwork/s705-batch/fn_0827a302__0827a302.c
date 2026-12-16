/*
 * fn_0827a302 — S705 CM4 image, flash 0x0827a302, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb.w r3, [r0, #0x55]
 *   cbz r3, .L827a310_0827a302
 *   cmp r3, #1
 *   beq .L827a314_0827a302
 *   movs r0, #0
 *   bx lr
 * .L827a310_0827a302:
 *   b.w ext_0827a170
 * .L827a314_0827a302:
 *   b.w ext_0827a260
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827a170(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a260(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827a302(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x55);
    if (r3 == 0) {
        return ext_0827a170(a0, a1, a2, a3);
    }
    if (r3 == 1) {
        return ext_0827a260(a0, a1, a2, a3);
    }
    return 0;
}
