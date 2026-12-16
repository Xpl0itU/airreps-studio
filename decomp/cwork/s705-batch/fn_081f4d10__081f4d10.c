/*
 * fn_081f4d10 — S705 CM4 image, flash 0x081f4d10, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   subs r0, #1
 *   uxtb r0, r0
 *   cmp r0, #4
 *   itttt ls
 *   ldrls r3, [pc, #0xc]
 *   movls r2, #0x18
 *   mlals.w r0, r2, r0, r3
 *   ldrbls r0, [r0, #4]
 *   it hi
 *   movhi r0, #0
 *   bx lr
 *   .word 0x14231648  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081f4d10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = (a0 - 1) & 0xff;
    if (r0 <= 4) {
        uint32_t r3 = 0x14231648;
        uint32_t r2 = 0x18;
        r0 = r2 * r0 + r3;
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 4);
    } else {
        r0 = 0;
    }
    return r0;
}
