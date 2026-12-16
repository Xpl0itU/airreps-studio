/*
 * fn_0827dc80 — S705 CM4 image, flash 0x0827dc80, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r2, r1
 *   ldr r1, [pc, #0x10]
 *   bl ext_0827e16a
 *   cbz r0, .L827dc96_0827dc80
 *   pop.w {r3, lr}
 *   movs r1, #0
 *   b.w ext_0827e132
 * .L827dc96_0827dc80:
 *   pop {r3, pc}
 *   .word 0x0827e161  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827e132(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827e16a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827dc80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a1;
    uint32_t r1 = 0x0827e161;
    uint32_t r0 = ext_0827e16a(a0, r1, r2, a3);
    if (r0 == 0) {
        return r0;
    }
    return ext_0827e132(r0, 0, r2, a3);
}
