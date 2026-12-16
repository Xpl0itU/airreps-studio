/*
 * fn_081e5d78 — S705 CM4 image, flash 0x081e5d78, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r1, [pc, #4]
 *   movs r0, #0
 *   b.w ext_08301ad8
 *   .word 0x142306e4  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301ad8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e5d78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x142306e4;
    return ext_08301ad8(0, r1, a2, a3);
}
