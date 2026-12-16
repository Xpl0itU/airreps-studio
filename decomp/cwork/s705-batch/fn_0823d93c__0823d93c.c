/*
 * fn_0823d93c — S705 CM4 image, flash 0x0823d93c, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #9
 *   itte ls
 *   ldrls r3, [pc, #4]
 *   ldrbls r0, [r3, r0]
 *   movhi r0, #0xff
 *   bx lr
 *   .word 0x0830e0d0  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0823d93c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3;
    if (r0 <= 9) {
        r3 = 0x0830e0d0;
        r0 = (uint32_t)*(uint8_t *)((uint8_t *)(uintptr_t)r3 + r0);
    } else {
        r0 = 0xff;
    }
    return r0;
}
