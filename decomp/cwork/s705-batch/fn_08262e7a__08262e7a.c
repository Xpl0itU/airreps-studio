/*
 * fn_08262e7a — S705 CM4 image, flash 0x08262e7a, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08262e3c
 *   pop.w {r3, lr}
 *   b.w ext_081e47d4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e47d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08262e3c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08262e7a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08262e3c(a0, a1, a2, a3);
    return ext_081e47d4(r0, a1, a2, a3);
}
