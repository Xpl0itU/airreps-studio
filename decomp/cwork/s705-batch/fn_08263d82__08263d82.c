/*
 * fn_08263d82 — S705 CM4 image, flash 0x08263d82, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4}
 *   mov r2, r3
 *   ldrd.w r4, r3, [sp, #8]
 *   str r4, [sp, #0xc]
 *   ldr r4, [sp, #4]
 *   str r4, [sp, #8]
 *   ldr r4, [sp, #0x10]
 *   str r4, [sp, #4]
 *   ldr.w r4, [sp], #4
 *   b.w ext_08263134
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08263134(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08263d82(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t st[4] = { 0, 0, 0, 0 };
    uint32_t r4;
    uint32_t r3;
    uint32_t r2 = a3;
    r4 = st[1];
    r3 = st[2];
    st[2] = r4;
    r4 = st[0];
    st[1] = r4;
    r4 = st[3];
    st[0] = r4;
    return ext_08263134(a0, a1, r2, r3);
}
