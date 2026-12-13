/*
 * func_08274f34 — S865 CM4 image, flash 0x08274F34, 80 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x08274f34  push {r3, r4, r5, r6, r7, lr}
 *   0x08274f36  mov.w r2, #0x170
 *   0x08274f3a  mov r7, r0
 *   0x08274f3c  mov r5, r1
 *   0x08274f3e  movs r0, #2
 *   0x08274f40  ldr r1, [pc, #0x40]
 *   0x08274f42  bl #0x82828f4
 *   0x08274f46  mov r4, r0
 *   0x08274f48  cbz r0, #0x8274f80
 *   0x08274f4a  ldr r6, [pc, #0x3c]
 *   0x08274f4c  movs r2, #0x70
 *   0x08274f4e  movs r1, #0
 *   0x08274f50  bl #0x828380c
 *   0x08274f54  ldrb.w r3, [r6, #0x1c0]
 *   0x08274f58  and r3, r3, #1
 *   0x08274f5c  movs r2, #6
 *   0x08274f5e  mov r1, r7
 *   0x08274f60  strb.w r3, [r4, #0x42]
 *   0x08274f64  add.w r0, r4, #0x23
 *   0x08274f68  bl #0x8283798
 *   0x08274f6c  ldrb.w r1, [r6, #0x1c2]
 *   0x08274f70  orrs r5, r1
 *   0x08274f72  strb r5, [r4, #0x18]
 *   0x08274f74  movs r2, #0
 *   0x08274f76  mov r1, r4
 *   0x08274f78  add.w r0, r6, #0x170
 *   0x08274f7c  bl #0x8281ea4
 *   0x08274f80  mov r0, r4
 *   0x08274f82  pop {r3, r4, r5, r6, r7, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082828f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08274f34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t m1;
    uint32_t m2;
    uint32_t c3;
    uint32_t m4;
    uint32_t m5;
    uint32_t c6;
    uint32_t t7;
    uint32_t m8;
    uint32_t m9;
    uint32_t c10;
    uint32_t t11;
    uint32_t c12;
    m1 = 0x0832C5A9u;
    m2 = 0x00000170u;
    c3 = ext_082828f4(0x00000002u, m1, m2, a3);
    if (c3 == 0) {
        return c3;
    }
    m4 = 0x00000000u;
    m5 = 0x00000070u;
    c6 = ext_0828380c(c3, m4, m5, a3);
    t7 = *(uint8_t *)(((uint8_t *)(uintptr_t)0x14241518u + 448));
    *(uint8_t *)(((uint8_t *)(uintptr_t)c3 + 66)) = (uint8_t)(t7 & 0x00000001u);
    m8 = a0;
    m9 = 0x00000006u;
    c10 = ext_08283798((c3 + 0x00000023u), m8, m9, (t7 & 0x00000001u));
    t11 = *(uint8_t *)(((uint8_t *)(uintptr_t)0x14241518u + 450));
    *(uint8_t *)(((uint8_t *)(uintptr_t)c3 + 24)) = (uint8_t)(a1 | t11);
    c12 = ext_08281ea4((0x14241518u + 0x00000170u), c3, 0x00000000u, a3);
    return c3;
}
