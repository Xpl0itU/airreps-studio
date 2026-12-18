/*
 * fn_08286088 — S605 CM4 image, flash 0x08286088, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   cbz r3, .L8286096_08286088
 *   cbz r0, .L8286096_08286088
 *   ldrh r0, [r0, #4]
 *   b.w ext_08286064
 * .L8286096_08286088:
 *   bx lr
 *   .word 0x142413c5
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08286064(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08286088(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;

    r3 = *(uint32_t *)(uintptr_t)0x142413c5;
    if (r3 == 0) return a0;
    if (a0 == 0) return a0;
    a0 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 4);
    return ext_08286064(a0, a1, a2, r3);
}
