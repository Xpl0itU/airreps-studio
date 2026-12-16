/*
 * fn_082bcc7c — S705 CM4 image, flash 0x082bcc7c, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   and.w r0, r0, #3
 *   ldrb r0, [r3, r0]
 *   bx lr
 *   .word 0x08327e5f  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082bcc7c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = 0x08327e5f;

    r0 &= 3u;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + r0);
    return r0;
}
