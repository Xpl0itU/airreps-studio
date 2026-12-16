/*
 * fn_0824d20a — S705 CM4 image, flash 0x0824d20a, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #1
 *   movs r1, #0
 *   movs r0, #5
 *   bl ext_08253684
 *   pop.w {r3, lr}
 *   movs r2, #1
 *   movs r1, #0
 *   movs r0, #0x13
 *   b.w ext_08253684
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08253684(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824d20a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_08253684(5, 0, 1, a3);
    return ext_08253684(0x13, 0, 1, a3);
}
