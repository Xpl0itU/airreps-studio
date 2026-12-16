/*
 * fn_0821428c — S705 CM4 image, flash 0x0821428c, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r1, [pc, #4]
 *   movs r0, #5
 *   b.w ext_081fa44c
 *   .word 0x14207320  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa44c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821428c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0;
    (void)a1;
    return ext_081fa44c(5, 0x14207320, a2, a3);
}
