/*
 * fn_081f728a — S605 CM4 image, flash 0x081F728A, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {lr}
 *   ldrd.w r1, r2, [sp, #0x28]
 *   ldrb.w r3, [sp, #0x1f]
 *   movs r0, #0
 *   bl ext_081f70c0
 *   add sp, #0x54
 *   pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   strb.w r8, [sl]
 *   b ext_081f71a0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f70c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f71a0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f728a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r10 = 0, r11 = 0;
    uint32_t sp = 0;
    a1 = *(uint32_t *)((uint8_t *)&sp + 0x28);
    a2 = *(uint32_t *)((uint8_t *)&sp + 0x2c);
    a3 = *(uint8_t *)((uint8_t *)&sp + 0x1f);
    a0 = 0;
    ext_081f70c0(a0, a1, a2, a3);
    sp += 0x54;
    *(uint8_t *)((uint8_t *)(uintptr_t)r10) = (uint8_t)r8;
    return ext_081f71a0(a0, a1, a2, a3);
}
