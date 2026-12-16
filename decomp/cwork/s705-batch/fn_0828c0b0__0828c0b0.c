/*
 * fn_0828c0b0 — S705 CM4 image, flash 0x0828c0b0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4}
 *   ldrb r4, [r2, #4]
 *   cmp r4, #0x33
 *   bne .L828c0c0_0828c0b0
 *   ldr.w r4, [sp], #4
 *   b.w ext_0828bda0
 * .L828c0c0_0828c0b0:
 *   mov r1, r4
 *   adds r2, #8
 *   ldr.w r4, [sp], #4
 *   b.w ext_0828bd74
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828bd74(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828bda0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828c0b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4;
    r4 = *(uint8_t *)((uint8_t *)(uintptr_t)a2 + 4);
    if (r4 == 0x33) {
        return ext_0828bda0(a0, a1, a2, a3);
    }
    a1 = r4;
    a2 = a2 + 8;
    return ext_0828bd74(a0, a1, a2, a3);
}
