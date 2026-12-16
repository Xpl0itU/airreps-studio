/*
 * fn_08289f24 — S705 CM4 image, flash 0x08289f24, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_0827f548
 *   uxth r1, r4
 *   movs r0, #0x19
 *   bl ext_08277a74
 *   pop.w {r4, lr}
 *   b.w ext_0827f564
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08277a74(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827f548(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827f564(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08289f24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_0827f548(a0, a1, a2, a3);
    uint32_t r1 = a0 & 0xffff;
    uint32_t r0 = ext_08277a74(0x19, r1, a2, a3);
    return ext_0827f564(r0, r1, a2, a3);
}
