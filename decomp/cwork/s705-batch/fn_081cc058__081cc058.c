/*
 * fn_081cc058 — S705 CM4 image, flash 0x081cc058, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #2
 *   ittte ls
 *   ldrls r3, [pc, #8]
 *   ldrbls r0, [r3, r0]
 *   ubfxls.w r0, r0, #1, #1
 *   movhi r0, #0
 *   bx lr
 *   .word 0x142093e6  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cc058(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3;
    (void)a1;
    (void)a2;
    (void)a3;
    if (r0 <= 2) {
        r3 = 0x142093e6;
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + r0);
        r0 = (r0 >> 1) & 1;
    } else {
        r0 = 0;
    }
    return r0;
}
