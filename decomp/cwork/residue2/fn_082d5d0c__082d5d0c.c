/*
 * fn_082d5d0c — S865 CM4 image, flash 0x082d5d0c, 36 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   movw.w r2, #0x1094
 *   ldrb r1, [r3, r2]
 *   cbz r1, .L82d5d26_082d5d0c
 *   movs r1, #0
 *   strb r1, [r3, r2]
 *   movs r2, #1
 *   ldrb r3, [r3]
 *   ldr r1, [pc, #0xc]
 *   mov r0, r2
 *   b.w ext_081fd344
 * .L82d5d26_082d5d0c:
 *   bx lr
 *   .word 0x04025b98  @ pool +0x1c
 *   .word 0x060cd687  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d5d0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x04025b98u; /* ldr r3, [pc, #0x18] — literal pool value */
    uint32_t r2 = 0x1094;
    uint32_t r1;

    if (*(uint8_t *)((uint8_t *)(uintptr_t)r3 + r2) == 0) {
        goto L82d5d26_082d5d0c;
    }
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + r2) = 0;
    r2 = 1;
    r1 = *(uint8_t *)(uintptr_t)r3; /* ldrb r3, [r3] then ldr r1, [pc, #0xc] */
    return ext_081fd344(1, 0x060cd687u, r2, r1);

L82d5d26_082d5d0c:
    return a0;
}
