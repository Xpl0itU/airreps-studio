/*
 * func_082953b0 — S865 CM4 image, flash 0x082953B0, 52 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x082953b0  push {r4, lr}
 *   0x082953b2  ldr r1, [pc, #0x30]
 *   0x082953b4  movs r2, #0x66
 *   0x082953b6  movs r0, #0xd
 *   0x082953b8  bl #0x82828f4
 *   0x082953bc  ldr r1, [pc, #0x28]
 *   0x082953be  mov r4, r0
 *   0x082953c0  mov r3, r0
 *   0x082953c2  movs r2, #1
 *   0x082953c4  ldr r0, [pc, #0x24]
 *   0x082953c6  bl #0x81fc310
 *   0x082953ca  cbz r4, #0x82953e0
 *   0x082953cc  movs r2, #0x14
 *   0x082953ce  movs r1, #0
 *   0x082953d0  mov r0, r4
 *   0x082953d2  bl #0x828380c
 *   0x082953d6  ldrb r3, [r4, #0xf]
 *   0x082953d8  movs r2, #7
 *   0x082953da  bfi r3, r2, #0, #4
 *   0x082953de  strb r3, [r4, #0xf]
 *   0x082953e0  mov r0, r4
 *   0x082953e2  pop {r4, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082828f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082953b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t m1;
    uint32_t m2;
    uint32_t c3;
    uint32_t m4;
    uint32_t m5;
    uint32_t m6;
    uint32_t c7;
    uint32_t m8;
    uint32_t c9;
    uint32_t t10;
    m1 = 0x0832E2EEu;
    m2 = 0x00000066u;
    c3 = ext_082828f4(0x0000000Du, m1, m2, a3);
    m4 = 0x060319C7u;
    m5 = 0x00000001u;
    m6 = c3;
    c7 = ext_081fc310(0x0832E2E4u, m4, m5, m6);
    if (c3 == 0) {
        return c3;
    }
    m8 = 0x00000014u;
    c9 = ext_0828380c(c3, 0x00000000u, m8, m6);
    t10 = *(uint8_t *)(((uint8_t *)(uintptr_t)c3 + 15));
    *(uint8_t *)(((uint8_t *)(uintptr_t)c3 + 15)) = (uint8_t)((t10 & ~0x0000000Fu) | ((0x00000007u << 0) & 0x0000000Fu));
    return c3;
}
