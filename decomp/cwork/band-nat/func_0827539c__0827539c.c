/*
 * func_0827539c — S865 CM4 image, flash 0x0827539C, 54 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x0827539c  push {r3, r4, r5, lr}
 *   0x0827539e  mov r4, r0
 *   0x082753a0  bl #0x82832d0
 *   0x082753a4  ldr r3, [pc, #0x2c]
 *   0x082753a6  ldr r5, [pc, #0x30]
 *   0x082753a8  ldr r3, [r3]
 *   0x082753aa  str r4, [r5]
 *   0x082753ac  cmp r3, #1
 *   0x082753ae  bne #0x82753ca
 *   0x082753b0  ldr r0, [pc, #0x28]
 *   0x082753b2  bl #0x8282c98
 *   0x082753b6  cbz r0, #0x82753ca
 *   0x082753b8  ldr r0, [pc, #0x20]
 *   0x082753ba  bl #0x8282b50
 *   0x082753be  ldr r3, [pc, #0x20]
 *   0x082753c0  ldr r2, [r5]
 *   0x082753c2  ldr r0, [pc, #0x18]
 *   0x082753c4  movs r1, #0
 *   0x082753c6  bl #0x8282cb4
 *   0x082753ca  bl #0x82832ec
 *   0x082753ce  movs r0, #0
 *   0x082753d0  pop {r3, r4, r5, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08282b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282c98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282cb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0827539c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t c1;
    uint32_t t2;
    uint32_t c3;
    uint32_t c4;
    uint32_t c5;
    uint32_t c6;
    uint32_t t7;
    uint32_t m8;
    uint32_t m9;
    uint32_t c10;
    uint32_t c11;
    c1 = ext_082832d0(a0, a1, a2, a3);
    t2 = *(uint32_t *)(((uint8_t *)(uintptr_t)0x1424142Cu));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0x142086B0u)) = (uint32_t)a0;
    if (t2 != 0x00000001u) {
        c3 = ext_082832ec(c1, a1, a2, t2);
        return 0x00000000u;
    }
    c4 = ext_08282c98(0x1000FFFFu, a1, a2, t2);
    if (c4 == 0) {
        c5 = ext_082832ec(c4, a1, a2, a3);
        return 0x00000000u;
    }
    c6 = ext_08282b50(0x1000FFFFu, a1, a2, a3);
    t7 = *(uint32_t *)(((uint8_t *)(uintptr_t)0x142086B0u));
    m8 = 0x00000000u;
    m9 = t7;
    c10 = ext_08282cb4(0x1000FFFFu, m8, m9, 0x08274F8Du);
    c11 = ext_082832ec(c10, m8, m9, a3);
    return 0x00000000u;
}
