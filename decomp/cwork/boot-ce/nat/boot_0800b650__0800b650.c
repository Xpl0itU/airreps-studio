/*
 * boot_0800b650 — boot region, flash 0x0800B650, 52 bytes.
 * GENERATED candidate (Task CE, gen_bootregion_ce.py / gen_band.py nat backend:
 * register-file simulation) from the original:
 *   0x0800b650  push {r4, r5, r6, lr}
 *   0x0800b652  mov r4, r0
 *   0x0800b654  ldrh.w r0, [r0, #0xc6]
 *   0x0800b658  ldr r6, [pc, #0x20]
 *   0x0800b65a  mov r5, r1
 *   0x0800b65c  bl #0x800b634
 *   0x0800b660  ldr r3, [pc, #0x1c]
 *   0x0800b662  str r5, [r6]
 *   0x0800b664  movs r2, #1
 *   0x0800b666  str r2, [r3, #0x10]
 *   0x0800b668  str r2, [r3, #0x14]
 *   0x0800b66a  ldrh.w r0, [r4, #0xc6]
 *   0x0800b66e  bl #0x800b5e8
 *   0x0800b672  ldr r0, [r6]
 *   0x0800b674  ubfx r0, r0, #8, #8
 *   0x0800b678  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800b5e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b634(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_0800b650"), used))
uint32_t boot_0800b650(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t1;
    uint32_t c2;
    uint32_t t3;
    uint32_t c4;
    uint32_t t5;
    t1 = *(uint16_t *)(((uint8_t *)(uintptr_t)a0 + 198));
    c2 = ext_0800b634(t1, a1, a2, a3);
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xA0070800u)) = (uint32_t)a1;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xA0070000u + 16)) = (uint32_t)0x00000001u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0xA0070000u + 20)) = (uint32_t)0x00000001u;
    t3 = *(uint16_t *)(((uint8_t *)(uintptr_t)a0 + 198));
    c4 = ext_0800b5e8(t3, a1, 0x00000001u, 0xA0070000u);
    t5 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xA0070800u));
    return ((t5 >> 8) & 0x000000FFu);
}
