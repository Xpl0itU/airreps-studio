/*
 * fn_0824223c — S705 CM4 image, flash 0x0824223c, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   add.w r0, r3, r0, lsl #4
 *   strh r1, [r0, #6]
 *   bx lr
 *   .word 0x1423a87e  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0824223c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x1423a87e + (a0 << 4);
    *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 6) = (uint16_t)a1;
    return r0;
}
