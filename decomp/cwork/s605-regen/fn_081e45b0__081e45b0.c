/*
 * fn_081e45b0 — S605 CM4 image, flash 0x081E45B0, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   movs r2, #0x4c
 *   mla.w r0, r0, r2, r3
 *   b.w ext_081e30c0
 *   .word 0x0428f270
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e30c0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e45b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a3 = *(uint32_t *)(uintptr_t)0x081e45bc;
    a2 = 0x4c;
    a0 = a0 * a2 + a3;
    return ext_081e30c0(a0, a1, a2, a3);
}
