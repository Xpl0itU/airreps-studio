/*
 * fn_0827c462 — S605 CM4 image, flash 0x0827C462, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb.w r3, [r0, #0x55]
 *   cbz r3, .L827c470_0827c462
 *   cmp r3, #1
 *   beq .L827c474_0827c462
 *   movs r0, #0
 *   bx lr
 * .L827c470_0827c462:
 *   b.w ext_0827c2d0
 * .L827c474_0827c462:
 *   b.w ext_0827c3c0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827c2d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827c3c0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827c462(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;

    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x55);
    if (r3 == 0) {
        return ext_0827c2d0(a0, a1, a2, r3);
    }
    if (r3 == 1) {
        return ext_0827c3c0(a0, a1, a2, r3);
    }
    return 0;
}
