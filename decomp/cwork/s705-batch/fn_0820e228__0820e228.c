/*
 * fn_0820e228 — S705 CM4 image, flash 0x0820e228, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x14]
 *   movs r0, #0x31
 *   bl ext_0820c750
 *   pop.w {r3, lr}
 *   ldr r1, [pc, #0xc]
 *   movs r0, #0x32
 *   b.w ext_0820c750
 *   .word 0x0821c5d1  @ pool +0x18
 *   .word 0x08213891  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c750(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820e228(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r1, r2 = a2, r3 = a3;
    r1 = 0x0821c5d1;
    r0 = 0x31;
    (void)ext_0820c750(r0, r1, r2, r3);
    r1 = 0x08213891;
    r0 = 0x32;
    return ext_0820c750(r0, r1, r2, r3);
}
