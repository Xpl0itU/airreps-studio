/*
 * fn_0833c358 — S705 CM4 image, flash 0x0833c358, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #1
 *   itte ls
 *   ldrls r3, [pc, #8]
 *   ldrsbls.w r0, [r3, r0, lsl #2]
 *   movhi.w r0, #-1
 *   bx lr
 *   .word 0x0428fcdc  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833c358(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 <= 1) {
        uint32_t r3 = 0x0428fcdc;
        return (uint32_t)(int32_t)*(int8_t *)((uint8_t *)(uintptr_t)r3 + (a0 << 2));
    }
    return 0xffffffffu;
}
