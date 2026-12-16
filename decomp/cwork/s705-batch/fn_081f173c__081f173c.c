/*
 * fn_081f173c — S705 CM4 image, flash 0x081F173C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081f0f7a
 *   cmp r0, #1
 *   pop.w {r3, lr}
 *   mov.w r1, #0
 *   ite ne
 *   movne r0, #3
 *   moveq r0, #2
 *   b.w ext_081f0d14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f0d14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0f7a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f173c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081f0f7a(a0, a1, a2, a3);
    uint32_t r1 = 0;
    if (r0 != 1) {
        r0 = 3;
    } else {
        r0 = 2;
    }
    return ext_081f0d14(r0, r1, a2, a3);
}
