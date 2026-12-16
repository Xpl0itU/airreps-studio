/*
 * fn_082ccd88 — S705 CM4 image, flash 0x082ccd88, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   mov.w r2, #0x248
 *   mla.w r0, r2, r0, r3
 *   bx lr
 *   .word 0x14242b20  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ccd88(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r2, r3;
    r3 = 0x14242b20;
    r2 = 0x248;
    r0 = r2 * a0 + r3;
    return r0;
}
