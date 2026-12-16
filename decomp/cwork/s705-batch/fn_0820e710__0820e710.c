/*
 * fn_0820e710 — S705 CM4 image, flash 0x0820e710, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x14]
 *   movs r0, #1
 *   bl ext_081ff254
 *   pop.w {r3, lr}
 *   ldr r1, [pc, #0xc]
 *   movs r0, #2
 *   b.w ext_081ff254
 *   .word 0x08211fd5  @ pool +0x18
 *   .word 0x08214eb9  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ff254(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820e710(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r1, r2 = a2, r3 = a3;
    r1 = 0x08211fd5;
    r0 = 1;
    (void)ext_081ff254(r0, r1, r2, r3);
    r1 = 0x08214eb9;
    r0 = 2;
    return ext_081ff254(r0, r1, r2, r3);
}
