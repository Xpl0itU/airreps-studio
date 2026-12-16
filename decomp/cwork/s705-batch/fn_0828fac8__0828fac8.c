/*
 * fn_0828fac8 — S705 CM4 image, flash 0x0828fac8, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #4
 *   beq .L828fada_0828fac8
 *   cmp r0, #0x16
 *   bhi .L828fade_0828fac8
 *   orr.w r0, r0, #0x38000000
 *   orr.w r0, r0, #0x30
 *   bx lr
 * .L828fada_0828fac8:
 *   movs r0, #0
 *   bx lr
 * .L828fade_0828fac8:
 *   ldr r0, [pc, #4]
 *   bx lr
 *   .word 0x03fffff1  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828fac8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 4) {
        return 0;
    }
    if (a0 > 0x16) {
        return 0x03fffff1;
    }
    return a0 | 0x38000000 | 0x30;
}
