/*
 * fn_081e3b0c — S705 CM4 image, flash 0x081E3B0C, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   movs r2, #0x6c
 *   mla.w r0, r2, r0, r3
 *   adds r0, #0x18
 *   b.w ext_081e3080
 *   .word 0x14230430
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e3080(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e3b0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x081e3b1c;
    uint32_t r2 = 0x6c;
    uint32_t r0 = r2 * a0 + r3;
    r0 = r0 + 0x18;
    return ext_081e3080(r0, a1, r2, r3);
}
