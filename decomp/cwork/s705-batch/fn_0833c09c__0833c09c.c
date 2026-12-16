/*
 * fn_0833c09c — S705 CM4 image, flash 0x0833c09c, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r1, r0
 *   bl ext_0833c074
 *   pop.w {r3, lr}
 *   mov r0, r1
 *   b.w ext_0833c02c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833c02c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833c074(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833c09c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    uint32_t r3 = a3;
    uint32_t r0 = ext_0833c074(a0, r1, a2, r3);
    r3 = a3;
    r0 = r1;
    return ext_0833c02c(r0, r1, a2, r3);
}
