/*
 * fn_08293a78 — S705 CM4 image, flash 0x08293a78, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r1, r0
 *   movs r2, #0x10
 *   ldr r0, [pc, #4]
 *   b.w ext_0827fa10
 *   .word 0x14241528  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827fa10(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08293a78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0827fa10(0x14241528, a0, 0x10, a3);
}
