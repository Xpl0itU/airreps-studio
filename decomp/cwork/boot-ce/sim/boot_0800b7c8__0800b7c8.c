/*
 * boot_0800b7c8 — boot region, flash 0x0800B7C8, 64 bytes.
 * GENERATED candidate (Task CE, gen_bootregion_ce.py / gen_band.py sim backend:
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
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r7 = 0;
    uint32_t r8 = 0;
    uint32_t r9 = 0;
    uint32_t r10 = 0;
    uint32_t r11 = 0;
    uint32_t r12 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    uint8_t _frame[2048];
    (void)_frame; (void)lr_;
    goto L0800b7c8;
L0800b7c8:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r1;
    r4 = r0;
    r0 = ext_0800a348(r0, r1, r2, r3);
    r5 = r0;
    r0 = *(uint16_t *)(((uint8_t *)(uintptr_t)r4 + 198));
    r7 = 0xA0070800u;
    r0 = ext_0800b634(r0, r1, r2, r3);
    r3 = 0xA0070000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r6;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint32_t)r2;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint32_t)r2;
    r0 = *(uint16_t *)(((uint8_t *)(uintptr_t)r4 + 198));
    r0 = ext_0800b5e8(r0, r1, r2, r3);
    r0 = r5;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = ext_0800b7b8(r0, r1, r2, r3);
    r0 = (r3 >> 8) & 0x000000FFu;
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
