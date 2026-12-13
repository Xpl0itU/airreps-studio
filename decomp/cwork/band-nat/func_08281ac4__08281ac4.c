/*
 * func_08281ac4 — S865 CM4 image, flash 0x08281AC4, 40 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x08281ac4  push {r4, lr}
 *   0x08281ac6  add.w r4, r0, #0x13
 *   0x08281aca  ldr r2, [pc, #0x20]
 *   0x08281acc  mov.w r3, #0x13e
 *   0x08281ad0  mov r1, r4
 *   0x08281ad2  movs r0, #1
 *   0x08281ad4  bl #0x82822e4
 *   0x08281ad8  cbz r0, #0x8281aea
 *   0x08281ada  movs r3, #1
 *   0x08281adc  movs r2, #0
 *   0x08281ade  strh r4, [r0, #4]
 *   0x08281ae0  strb r3, [r0, #0x10]
 *   0x08281ae2  strb r2, [r0, #6]
 *   0x08281ae4  strb r2, [r0, #7]
 *   0x08281ae6  strb r3, [r0, #0x11]
 *   0x08281ae8  adds r0, #0x13
 *   0x08281aea  pop {r4, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082822e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08281ac4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t m1;
    uint32_t m2;
    uint32_t c3;
    m1 = 0x0832D055u;
    m2 = 0x0000013Eu;
    c3 = ext_082822e4(0x00000001u, (a0 + 0x00000013u), m1, m2);
    if (c3 == 0) {
        return c3;
    }
    *(uint16_t *)(((uint8_t *)(uintptr_t)c3 + 4)) = (uint16_t)(a0 + 0x00000013u);
    *(uint8_t *)(((uint8_t *)(uintptr_t)c3 + 16)) = (uint8_t)0x00000001u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)c3 + 6)) = (uint8_t)0x00000000u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)c3 + 7)) = (uint8_t)0x00000000u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)c3 + 17)) = (uint8_t)0x00000001u;
    return (c3 + 0x00000013u);
}
