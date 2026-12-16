/*
 * fn_08297738 — S705 CM4 image, flash 0x08297738, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov.w r2, #-0x4f000000
 *   movs r1, #3
 *   ldr r3, [r2]
 *   bic.w r3, r3, #0x30
 *   orr.w r3, r3, #0x10
 *   str r3, [r2]
 *   mov.w r0, #0x15a
 *   movs r3, #0xf
 *   movs r2, #0
 *   b.w ext_08301dc8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301dc8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08297738(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0xb1000000u;
    r3 = (r3 & ~0x30u) | 0x10u;
    *(uint32_t *)(uintptr_t)0xb1000000u = r3;
    return ext_08301dc8(0x15a, 3, 0, 0xf);
}
