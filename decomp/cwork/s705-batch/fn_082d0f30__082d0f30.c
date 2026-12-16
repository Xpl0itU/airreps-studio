/*
 * fn_082d0f30 — S705 CM4 image, flash 0x082d0f30, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r1, [pc, #8]
 *   movs r2, #0
 *   movs r0, #2
 *   b.w ext_081fd324
 *   .word 0x060cab3d  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd324(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d0f30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x060cab3d;
    uint32_t r2 = 0;
    uint32_t r0 = 2;
    return ext_081fd324(r0, r1, r2, a3);
}
