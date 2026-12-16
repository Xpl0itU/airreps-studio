/*
 * fn_081d7694 — S705 CM4 image, flash 0x081d7694, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   subs r0, #1
 *   uxtb r0, r0
 *   cmp r0, #0xb
 *   itte ls
 *   ldrls r3, [pc, #8]
 *   ldrls.w r0, [r3, r0, lsl #2]
 *   movhi.w r0, #0x1f40
 *   bx lr
 *   .word 0x08304ac8  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d7694(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = (a0 - 1) & 0xffu;
    if (r0 <= 0xbu) {
        uint32_t r3 = 0x08304ac8;
        r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + (r0 << 2));
    } else {
        r0 = 0x1f40;
    }
    return r0;
}
