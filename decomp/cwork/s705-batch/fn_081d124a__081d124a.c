/*
 * fn_081d124a — S705 CM4 image, flash 0x081d124a, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #0
 *   movw.w r1, #0xffff
 *   mov.w r0, #0x608
 *   bl ext_081d11ec
 *   ubfx.w r0, r0, #1, #1
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d11ec(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d124a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081d11ec(0x608, 0xffff, 0, a3);
    return (r0 >> 1) & 1;
}
