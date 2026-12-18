/*
 * fn_08348422 — S705 CM4 image, flash 0x08348422, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r0, r4
 *   add sp, #0x1c
 *   pop.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   b.w ext_0833f284
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833f284(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08348422(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    (void)a0;
    r4 = r4;
    return ext_0833f284(r4, a1, a2, a3);
}
