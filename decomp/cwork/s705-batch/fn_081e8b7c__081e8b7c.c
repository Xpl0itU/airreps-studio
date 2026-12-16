/*
 * fn_081e8b7c — S705 CM4 image, flash 0x081e8b7c, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldr r3, [r3, #8]
 *   movs r2, #0x1c
 *   mla.w r0, r2, r0, r3
 *   ldr r3, [r0, #8]
 *   ldr r0, [r0, #4]
 *   add r1, r3
 *   cmp r1, r0
 *   ite hi
 *   movhi r0, #0
 *   movls r0, #1
 *   bx lr
 *   .word 0x142306f8  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e8b7c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x142306f8;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8);
    uint32_t r2 = 0x1c;
    uint32_t r0 = r2 * a0 + r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 8);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4);
    uint32_t r1 = a1 + r3;
    if (r1 > r0) {
        return 0;
    }
    return 1;
}
