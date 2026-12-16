/*
 * fn_081d338c — S705 CM4 image, flash 0x081d338c, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #0xf
 *   movs r1, #1
 *   mov.w r0, #0x320
 *   bl ext_081d11ec
 *   uxtb r0, r0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d11ec(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d338c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081d11ec(0x320, 1, 0xf, a3);
    return r0 & 0xff;
}
