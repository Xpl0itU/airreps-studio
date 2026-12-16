/*
 * fn_0828949c — S705 CM4 image, flash 0x0828949c, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r1, [pc, #4]
 *   b.w ext_08281b78
 *   .word 0x08288f8d  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281b78(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828949c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08281b78(a0, 0x08288f8d, a2, a3);
}
