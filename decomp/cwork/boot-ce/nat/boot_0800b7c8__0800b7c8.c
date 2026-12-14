/*
 * boot_0800b7c8 — boot region, flash 0x0800B7C8, 64 bytes.
 * GENERATED candidate (Task CE, gen_bootregion_ce.py / gen_band.py nat backend:
 * register-file simulation) from the original:
 *   0x0800b7c8  push {r3, r4, r5, r6, r7, lr}
 *   0x0800b7ca  mov r6, r1
 *   0x0800b7cc  mov r4, r0
 *   0x0800b7ce  bl #0x800a348
 *   0x0800b7d2  mov r5, r0
 *   0x0800b7d4  ldrh.w r0, [r4, #0xc6]
 *   0x0800b7d8  ldr r7, [pc, #0x24]
 *   0x0800b7da  bl #0x800b634
 *   0x0800b7de  ldr r3, [pc, #0x24]
 *   0x0800b7e0  str r6, [r7]
 *   0x0800b7e2  movs r2, #1
 *   0x0800b7e4  str r2, [r3, #0x10]
 *   0x0800b7e6  str r2, [r3, #0x14]
 *   0x0800b7e8  ldrh.w r0, [r4, #0xc6]
 *   0x0800b7ec  bl #0x800b5e8
 *   0x0800b7f0  mov r0, r5
 *   0x0800b7f2  ldr r3, [r7]
 *   0x0800b7f4  bl #0x800b7b8
 *   0x0800b7f8  ubfx r0, r3, #8, #8
 *   0x0800b7fc  pop {r3, r4, r5, r6, r7, pc}
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800a348(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b5e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b634(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b7b8(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_0800b7c8"), used))
uint32_t boot_0800b7c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t c1;
    uint32_t t2;
    uint32_t c3;
    uint32_t t4;
    uint32_t m5;
    uint32_t c6;
    uint32_t t7;
    uint32_t c8;
    c1 = ext_0800a348(a0, a1, a2, a3);
    t2 = *(uint16_t *)(((uint8_t *)(uintptr_t)a0 + 198));
    c3 = ext_0800b634(t2, a1, a2, a3);
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xA0070800u)) = (uint32_t)a1;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xA0070000u + 16)) = (uint32_t)0x00000001u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xA0070000u + 20)) = (uint32_t)0x00000001u;
    t4 = *(uint16_t *)(((uint8_t *)(uintptr_t)a0 + 198));
    m5 = 0x00000001u;
    c6 = ext_0800b5e8(t4, a1, m5, 0xA0070000u);
    t7 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xA0070800u));
    c8 = ext_0800b7b8(c1, a1, m5, t7);
    return ((a3 >> 8) & 0x000000FFu);
}
