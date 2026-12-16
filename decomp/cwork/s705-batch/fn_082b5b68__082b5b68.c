/*
 * fn_082b5b68 — S705 CM4 image, flash 0x082b5b68, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   mov r0, r1
 *   bl ext_082b5b34
 *   mov r1, r0
 *   mov r0, r4
 *   bl ext_082b5ab0
 *   pop.w {r4, lr}
 *   b.w ext_082b5b0c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082b5ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5b0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5b34(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b5b68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = a1;
    r0 = ext_082b5b34(r0, a1, a2, a3);
    uint32_t r1 = r0;
    r0 = r4;
    r0 = ext_082b5ab0(r0, r1, a2, a3);
    return ext_082b5b0c(r0, r1, a2, a3);
}
