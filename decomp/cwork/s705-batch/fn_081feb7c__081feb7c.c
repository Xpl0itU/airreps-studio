/*
 * fn_081feb7c — S705 CM4 image, flash 0x081feb7c, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r0, [pc, #0xc]
 *   movw.w r2, #0x80f
 *   add.w r1, r0, #0x5a
 *   adds r0, #0xad
 *   b.w ext_08264098
 *   .word 0x0605ef94  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264098(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081feb7c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x0605ef94u, r1 = a1, r2 = a2, r3 = a3;
    r2 = 0x80fu;
    r1 = r0 + 0x5a;
    r0 = r0 + 0xad;
    return ext_08264098(r0, r1, r2, r3);
}
