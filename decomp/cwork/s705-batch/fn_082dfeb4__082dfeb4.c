/*
 * fn_082dfeb4 — S705 CM4 image, flash 0x082dfeb4, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrh r3, [r0]
 *   ldr r2, [pc, #0x18]
 *   add r3, r0
 *   mov.w r1, #0x24c
 *   ldrb r3, [r3, #4]
 *   mla.w r3, r1, r3, r2
 *   ldrb.w r3, [r3, #0xdc9]
 *   cbnz r3, .L82dfece_082dfeb4
 *   b.w ext_082dfe8c
 *   .L82dfece_082dfeb4:
 *   bx lr
 *   .word 0x04026c30  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082dfe8c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082dfeb4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1, r2, r3;

    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0);
    r2 = 0x04026c30u;
    r3 = r3 + r0;
    r1 = 0x24cu;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r3 = r1 * r3 + r2;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xdc9);
    if (r3 != 0) {
        goto L82dfece_082dfeb4;
    }
    return ext_082dfe8c(r0, r1, r2, r3);
L82dfece_082dfeb4:
    return r0;
}
