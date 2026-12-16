/*
 * fn_08292e28 — S705 CM4 image, flash 0x08292e28, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [pc, #4]
 *   movs r3, #0x48
 *   b.w ext_0827e728
 *   .word 0x0832657c  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827e728(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08292e28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x0832657c;
    uint32_t r3 = 0x48;
    return ext_0827e728(a0, a1, r2, r3);
}
