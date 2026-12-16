/*
 * fn_08203d98 — S705 CM4 image, flash 0x08203d98, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08221a10
 *   bl ext_081ff330
 *   ubfx.w r0, r0, #3, #1
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ff330(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221a10(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08203d98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08221a10(a0, a1, a2, a3);
    r0 = ext_081ff330(r0, a1, a2, a3);
    r0 = (r0 >> 3) & 1;
    return r0;
}
