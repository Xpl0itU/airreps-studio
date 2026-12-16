/*
 * fn_082cc4dc — S705 CM4 image, flash 0x082cc4dc, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   ldrb r0, [r3, #1]
 *   clz.w r0, r0
 *   lsrs r0, r0, #5
 *   bx lr
 *   .word 0x14244654  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082cc4dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r3;
    r3 = 0x14244654;
    r3 = *(uint32_t *)(uintptr_t)r3;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1);
    if (r0 == 0) {
        r0 = 32;
    } else {
        r0 = (uint32_t)__builtin_clz(r0);
    }
    r0 = r0 >> 5;
    return r0;
}
