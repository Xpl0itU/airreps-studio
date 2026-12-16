/*
 * fn_0825e010 — S705 CM4 image, flash 0x0825E010, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r0, #2
 *   bl ext_0822b9b4
 *   bl ext_0825e360
 *   bl ext_081d73e0
 *   pop.w {r3, lr}
 *   b.w ext_08235458
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d73e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822b9b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08235458(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825e360(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825e010(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 2;
    r0 = ext_0822b9b4(r0, a1, a2, a3);
    r0 = ext_0825e360(r0, a1, a2, a3);
    r0 = ext_081d73e0(r0, a1, a2, a3);
    return ext_08235458(r0, a1, a2, a3);
}
