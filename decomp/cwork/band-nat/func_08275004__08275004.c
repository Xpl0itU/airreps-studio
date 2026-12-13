/*
 * func_08275004 — S865 CM4 image, flash 0x08275004, 34 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x08275004  push {r4, lr}
 *   0x08275006  mov r4, r0
 *   0x08275008  bl #0x82832d0
 *   0x0827500c  ldr r3, [pc, #0x18]
 *   0x0827500e  ldrh r2, [r4]
 *   0x08275010  strh r2, [r3, #2]
 *   0x08275012  ldrh r2, [r4, #2]
 *   0x08275014  strh r2, [r3, #4]
 *   0x08275016  ldrh r2, [r4, #4]
 *   0x08275018  strh r2, [r3, #6]
 *   0x0827501a  ldrh r2, [r4, #6]
 *   0x0827501c  strh r2, [r3, #8]
 *   0x0827501e  bl #0x82832ec
 *   0x08275022  movs r0, #0
 *   0x08275024  pop {r4, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08275004(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t c1;
    uint32_t t2;
    uint32_t t3;
    uint32_t t4;
    uint32_t t5;
    uint32_t c6;
    c1 = ext_082832d0(a0, a1, a2, a3);
    t2 = *(uint16_t *)(((uint8_t *)(uintptr_t)a0));
    *(uint16_t *)(((uint8_t *)(uintptr_t)0x142086B4u + 2)) = (uint16_t)t2;
    t3 = *(uint16_t *)(((uint8_t *)(uintptr_t)a0 + 2));
    *(uint16_t *)(((uint8_t *)(uintptr_t)0x142086B4u + 4)) = (uint16_t)t3;
    t4 = *(uint16_t *)(((uint8_t *)(uintptr_t)a0 + 4));
    *(uint16_t *)(((uint8_t *)(uintptr_t)0x142086B4u + 6)) = (uint16_t)t4;
    t5 = *(uint16_t *)(((uint8_t *)(uintptr_t)a0 + 6));
    *(uint16_t *)(((uint8_t *)(uintptr_t)0x142086B4u + 8)) = (uint16_t)t5;
    c6 = ext_082832ec(c1, a1, t5, 0x142086B4u);
    return 0x00000000u;
}
