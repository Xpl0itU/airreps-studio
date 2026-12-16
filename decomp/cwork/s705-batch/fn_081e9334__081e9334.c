/*
 * fn_081e9334 — S705 CM4 image, flash 0x081e9334, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #0
 *   bl ext_081e6370
 *   pop.w {r3, lr}
 *   b.w ext_081e6044
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e6044(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e6370(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e9334(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0;
    uint32_t r0 = ext_081e6370(a0, a1, r2, a3);
    return ext_081e6044(r0, a1, r2, a3);
}
