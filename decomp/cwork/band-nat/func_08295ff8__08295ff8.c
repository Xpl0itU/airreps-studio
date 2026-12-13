/*
 * func_08295ff8 — S865 CM4 image, flash 0x08295FF8, 50 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x08295ff8  push {r3, r4, r5, lr}
 *   0x08295ffa  mov r2, r0
 *   0x08295ffc  ldr r1, [pc, #0x2c]
 *   0x08295ffe  mov r4, r0
 *   0x08296000  ldr r0, [pc, #0x2c]
 *   0x08296002  bl #0x8281ef2
 *   0x08296006  mov r5, r0
 *   0x08296008  cbnz r0, #0x8296018
 *   0x0829600a  ldr r2, [pc, #0x28]
 *   0x0829600c  movw r3, #0x4b5
 *   0x08296010  add.w r1, r2, #0x5e
 *   0x08296014  bl #0x81fc7fc
 *   0x08296018  mov r0, r5
 *   0x0829601a  movs r1, #0
 *   0x0829601c  bl #0x8281eba
 *   0x08296020  mov r0, r4
 *   0x08296022  pop.w {r3, r4, r5, lr}
 *   0x08296026  b.w #0x8295454
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281eba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08295ff8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t m1;
    uint32_t m2;
    uint32_t c3;
    uint32_t c4;
    uint32_t m5;
    uint32_t m6;
    uint32_t c7;
    uint32_t c8;
    m1 = 0x08281EE9u;
    m2 = a0;
    c3 = ext_08281ef2(0x1424193Cu, m1, m2, a3);
    if (c3 != 0) {
        c4 = ext_08281eba(c3, 0x00000000u, m2, a3);
        return a0;
    }
    m5 = (0x060E3199u + 0x0000005Eu);
    m6 = 0x060E3199u;
    c7 = ext_081fc7fc(c3, m5, m6, 0x04B5u);
    c8 = ext_08281eba(c3, 0x00000000u, m6, a3);
    return a0;
}
