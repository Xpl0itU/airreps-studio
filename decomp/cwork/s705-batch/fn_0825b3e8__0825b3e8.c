/*
 * fn_0825b3e8 — S705 CM4 image, flash 0x0825b3e8, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldr r3, [r3]
 *   cbz r3, .L825b402_0825b3e8
 *   ldrb r2, [r3, #0xa]
 *   cmp r2, r0
 *   bne .L825b3fa_0825b3e8
 *   ldrb r2, [r3, #9]
 *   cmp r2, r1
 *   beq .L825b402_0825b3e8
 * .L825b3fa_0825b3e8:
 *   strb r0, [r3, #0xa]
 *   strb r1, [r3, #9]
 *   b.w ext_08258d9c
 * .L825b402_0825b3e8:
 *   bx lr
 *   .word 0x1423aec8  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08258d9c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825b3e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2;
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x1423aec8;
    if (r3 == 0) {
        goto L825b402_0825b3e8;
    }
    r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xa);
    if (r2 != r0) {
        goto L825b3fa_0825b3e8;
    }
    r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 9);
    if (r2 == r1) {
        goto L825b402_0825b3e8;
    }
L825b3fa_0825b3e8:
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xa) = (uint8_t)r0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 9) = (uint8_t)r1;
    return ext_08258d9c(r0, r1, r2, r3);
L825b402_0825b3e8:
    return r0;
}
