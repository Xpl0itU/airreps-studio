/*
 * fn_08356bf4 — S705 CM4 image, flash 0x08356bf4, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r4, r0
 *   mov r5, r2
 *   mov r2, r0
 *   bl ext_08356bd4
 *   mov r1, r5
 *   mov r0, r4
 *   pop.w {r3, r4, r5, lr}
 *   b.w ext_08356bbc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08356bbc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08356bd4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08356bf4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_08356bd4(a0, a1, a0, a3);
    return ext_08356bbc(a0, a2, a0, a3);
}
