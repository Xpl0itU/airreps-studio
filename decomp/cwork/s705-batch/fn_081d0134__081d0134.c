/*
 * fn_081d0134 — S705 CM4 image, flash 0x081d0134, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_081d003c
 *   mov r0, r4
 *   bl ext_081d0004
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_081d00fc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0004(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d003c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d00fc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d0134(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081d003c(a0, a1, a2, a3);
    r0 = a0;
    r0 = ext_081d0004(r0, a1, a2, a3);
    r0 = a0;
    return ext_081d00fc(r0, a1, a2, a3);
}
