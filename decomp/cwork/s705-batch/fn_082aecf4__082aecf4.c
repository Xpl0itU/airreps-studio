/*
 * fn_082aecf4 — S705 CM4 image, flash 0x082aecf4, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r0, [pc, #4]
 *   b.w ext_082cdbba
 *   .word 0x14242710  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cdbba(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082aecf4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x14242710;
    return ext_082cdbba(r0, a1, a2, a3);
}
