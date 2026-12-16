/*
 * fn_082ab10c — S705 CM4 image, flash 0x082ab10c, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #0x22
 *   ldr r0, [pc, #8]
 *   it ne
 *   movne r0, #0
 *   bx lr
 *   .word 0x083278fe  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ab10c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x083278fe;
    if (a0 != 0x22) {
        r0 = 0;
    }
    return r0;
}
