/*
 * fn_08258ef0 — S705 CM4 image, flash 0x08258ef0, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   orrs.w r3, r0, r1
 *   beq .L8258f04_08258ef0
 *   cbz r0, .L8258f00_08258ef0
 *   clz.w r0, r1
 *   lsrs r0, r0, #5
 *   bx lr
 *   .L8258f00_08258ef0:
 *   movs r0, #2
 *   bx lr
 *   .L8258f04_08258ef0:
 *   movs r0, #3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08258ef0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if ((a0 | a1) == 0) return 3;
    if (a0 == 0) return 2;
    if (a1 == 0) return 1;
    return 0;
}
