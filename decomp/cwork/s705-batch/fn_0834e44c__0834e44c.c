/*
 * fn_0834e44c — S705 CM4 image, flash 0x0834e44c, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   cbnz r0, .L834e456_0834e44c
 *   strb.w r0, [r3, #0x30e]
 *   bx lr
 *   .L834e456_0834e44c:
 *   movs r2, #1
 *   strb.w r2, [r3, #0x30e]
 *   ldr r3, [pc, #0xc]
 *   ldr r2, [r1]
 *   str r2, [r3]
 *   ldrh r2, [r1, #4]
 *   strh r2, [r3, #4]
 *   bx lr
 *   .word 0xb0010000  @ pool +0x1c
 *   .word 0xb0010308  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0834e44c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    if (r0 != 0) {
        *(uint8_t *)((uintptr_t)0xb0010000 + 0x30e) = 1;
        uint32_t r2 = *(uint32_t *)(uintptr_t)a1;
        *(uint32_t *)(uintptr_t)0xb0010308 = r2;
        r2 = *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 4);
        *(uint16_t *)((uintptr_t)0xb0010308 + 4) = (uint16_t)r2;
        return r0;
    }
    *(uint8_t *)((uintptr_t)0xb0010000 + 0x30e) = (uint8_t)r0;
    return r0;
}
