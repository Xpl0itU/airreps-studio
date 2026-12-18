/*
 * fn_082ced90 — S605 CM4 image, flash 0x082CED90, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   ldr r4, [pc, #0x1c]
 *   ldr r2, [r4]
 *   ldr r0, [r2, #0x18]
 *   .L82ced98_082ced90:
 *   ldr r3, [r4]
 *   adds r3, #0x14
 *   cmp r0, r3
 *   bne .L82ceda2_082ced90
 *   pop {r3, r4, r5, pc}
 *   .L82ceda2_082ced90:
 *   ldr r5, [r0, #4]
 *   ldr r3, [r0, #0xc]
 *   adds r0, #0x10
 *   blx r3
 *   mov r0, r5
 *   b .L82ced98_082ced90
 *   .word 0x14244634
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ced90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0;
    uint32_t r5 = 0;

    r4 = 0x14244634u;
    r2 = *(uint32_t *)(uintptr_t)r4;
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x18);

L82ced98_082ced90:
    r3 = *(uint32_t *)(uintptr_t)r4;
    r3 += 0x14u;
    if (r0 != r3)
        goto L82ceda2_082ced90;
    return r0;

L82ceda2_082ced90:
    r5 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x4);
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0xc);
    r0 += 0x10u;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r0 = r5;
    goto L82ced98_082ced90;
}
