/*
 * fn_0827dc60 — S705 CM4 image, flash 0x0827dc60, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r1, #0
 *   mov r4, r0
 *   bl ext_0827dbfc
 *   cbz r0, .L827dc70_0827dc60
 *   adds r0, #0xc
 * .L827dc6e_0827dc60:
 *   pop {r4, pc}
 * .L827dc70_0827dc60:
 *   uxth r0, r4
 *   bl ext_082714ec
 *   cmp r0, #0
 *   beq .L827dc6e_0827dc60
 *   adds r0, #8
 *   b .L827dc6e_0827dc60
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082714ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827dbfc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827dc60(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r1 = 0;
    uint32_t r0 = ext_0827dbfc(a0, r1, a2, a3);
    if (r0 != 0) {
        r0 = r0 + 0xc;
        return r0;
    }
    r0 = ext_082714ec(r4 & 0xffff, r1, a2, a3);
    if (r0 != 0) {
        r0 = r0 + 8;
    }
    return r0;
}
