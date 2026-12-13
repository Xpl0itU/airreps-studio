/*
 * func_082750e0 — S865 CM4 image, flash 0x082750E0, 58 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x082750e0  push {r3, r4, r5, lr}
 *   0x082750e2  ldr r4, [pc, #0x38]
 *   0x082750e4  movs r5, #0
 *   0x082750e6  strb r5, [r0, #0x19]
 *   0x082750e8  ldr.w r3, [r4, #0x1b4]
 *   0x082750ec  cmp r3, r0
 *   0x082750ee  bne #0x8275118
 *   0x082750f0  ldr r1, [pc, #0x2c]
 *   0x082750f2  ldrh r3, [r3, #0x16]
 *   0x082750f4  ldr r0, [pc, #0x2c]
 *   0x082750f6  movs r2, #1
 *   0x082750f8  bl #0x81fc2e4
 *   0x082750fc  ldr.w r1, [r4, #0x1bc]
 *   0x08275100  str.w r5, [r4, #0x1b4]
 *   0x08275104  cbz r1, #0x8275118
 *   0x08275106  ldr r2, [pc, #0x20]
 *   0x08275108  mov.w r3, #0x270
 *   0x0827510c  subs r1, #0x13
 *   0x0827510e  mov r0, r5
 *   0x08275110  bl #0x82824b0
 *   0x08275114  str.w r5, [r4, #0x1bc]
 *   0x08275118  pop {r3, r4, r5, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082750e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t1;
    uint32_t t2;
    uint32_t m3;
    uint32_t m4;
    uint32_t c5;
    uint32_t t6;
    uint32_t c7;
    *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 25)) = (uint8_t)0x00000000u;
    t1 = *(uint32_t *)(((uint8_t *)(uintptr_t)0x14241518u + 436));
    if (t1 != a0) {
        return a0;
    }
    t2 = *(uint16_t *)(((uint8_t *)(uintptr_t)t1 + 22));
    m3 = 0x0604C107u;
    m4 = 0x00000001u;
    c5 = ext_081fc2e4(0x0830F803u, m3, m4, t2);
    t6 = *(uint32_t *)(((uint8_t *)(uintptr_t)0x14241518u + 444));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0x14241518u + 436)) = (uint32_t)0x00000000u;
    if (t6 == 0) {
        return c5;
    }
    c7 = ext_082824b0(0x00000000u, (t6 - 0x00000013u), 0x0832C5D9u, 0x00000270u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)0x14241518u + 444)) = (uint32_t)0x00000000u;
    return c7;
}
