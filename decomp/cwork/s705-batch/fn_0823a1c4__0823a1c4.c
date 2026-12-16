/*
 * fn_0823a1c4 — S705 CM4 image, flash 0x0823a1c4, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r0, [r3]
 *   cbz r0, .L823a1d2_0823a1c4
 *   movs r2, #0x28
 *   movs r1, #0
 *   b.w ext_08262838
 * .L823a1d2_0823a1c4:
 *   bx lr
 *   .word 0x1423a094  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823a1c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = 0x1423a094u;
    r0 = *(uint32_t *)(uintptr_t)r3;
    if (r0 == 0u)
        return r0;
    r2 = 0x28u;
    r1 = 0u;
    return ext_08262838(r0, r1, r2, r3);
}
