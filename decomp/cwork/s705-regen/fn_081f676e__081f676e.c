/*
 * fn_081f676e — S705 CM4 image, flash 0x081F676E, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {lr}
 *   ldrd.w r1, r2, [sp, #0x28]
 *   ldrb.w r3, [sp, #0x1f]
 *   movs r0, #0
 *   bl ext_081f65a4
 *   add sp, #0x54
 *   pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   strb.w r8, [sl]
 *   b ext_081f6684
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f65a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f6684(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f676e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r8 = 0;
    uint32_t sl = 0;
    uint32_t stack[0x80] = {0};
    uintptr_t sp = (uintptr_t)stack + 0x100;

    sp -= 4;
    a1 = *(uint32_t *)((uint8_t *)(uintptr_t)sp + 0x28);
    a2 = *(uint32_t *)((uint8_t *)(uintptr_t)sp + 0x2c);
    a3 = (uint32_t)*(uint8_t *)((uint8_t *)(uintptr_t)sp + 0x1f);
    a0 = 0;
    a0 = ext_081f65a4(a0, a1, a2, a3);
    sp += 0x54;
    return a0;
    *(uint8_t *)((uint8_t *)(uintptr_t)sl) = (uint8_t)r8;
    return ext_081f6684(a0, a1, a2, a3);
}
