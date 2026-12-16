/*
 * fn_081dad10 — S705 CM4 image, flash 0x081DAD10, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #3
 *   itttt ls
 *   ldrls r3, [pc, #0xc]
 *   ldrbls r3, [r3, r0]
 *   strbls r3, [r1]
 *   movls r0, #0
 *   it hi
 *   movhi.w r0, #-1
 *   bx lr
 *   .word 0x08304b54  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081dad10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 <= 3) {
        uint32_t r3 = 0x08304b54;
        r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + a0);
        *(uint8_t *)(uintptr_t)a1 = (uint8_t)r3;
        return 0;
    }
    return 0xffffffff;
}
