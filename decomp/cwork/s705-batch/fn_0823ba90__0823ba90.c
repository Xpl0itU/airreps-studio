/*
 * fn_0823ba90 — S705 CM4 image, flash 0x0823ba90, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   subs r0, #1
 *   uxtb r0, r0
 *   cmp r0, #3
 *   itte ls
 *   ldrls r3, [pc, #8]
 *   ldrls.w r0, [r3, r0, lsl #2]
 *   movhi r0, #0
 *   bx lr
 *   .word 0x0830d98c  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0823ba90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3;
    r0 = r0 - 1;
    r0 = r0 & 0xff;
    if (r0 <= 3) {
        r3 = 0x0830d98c;
        r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + (r0 << 2));
    } else {
        r0 = 0;
    }
    return r0;
}
