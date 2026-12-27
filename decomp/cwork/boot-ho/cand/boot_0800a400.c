/*
 * boot_0800a400 — boot region, flash 0x0800A400, entry of shared-body
 * unit span [0x0800A3D0, 0x0800A40C).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x0800a3d0  push {r3, r4, r5, lr}
 *   0x0800a3d2  mov r4, r0
 *   0x0800a3d4  ldrh.w r0, [r0, #0xc6]
 *   0x0800a3d8  mov r5, r1
 *   0x0800a3da  bl #0x800b634
 *   0x0800a3de  ldr r3, [pc, #0x1c]
 *   0x0800a3e0  str r5, [r3]
 *   0x0800a3e2  sub.w r3, r3, #0x800
 *   0x0800a3e6  movs r2, #1
 *   0x0800a3e8  str r2, [r3, #0x10]
 *   0x0800a3ea  movs r2, #0
 *   0x0800a3ec  str r2, [r3, #0x14]
 *   0x0800a3ee  ldrh.w r0, [r4, #0xc6]
 *   0x0800a3f2  pop.w {r3, r4, r5, lr}
 *   0x0800a3f6  b.w #0x800b5e8
 *   0x0800a400  ldr.w r3, [r0, #0xb0]
 *   0x0800a404  ldrb r1, [r3, #1]
 *   0x0800a406  b.w #0x800a3d0
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800b634(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_0800a400"), used))
uint32_t boot_0800a400(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0800a400;
L0800a3d0:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 198));
    r5 = r1;
    r0 = ext_0800b634(r0, r1, r2, r3);
    r3 = 0xA0070800u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r5;
    r3 = r3 - 0x00000800u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint32_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint32_t)r2;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 198));
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L0800a400:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 176));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    goto L0800a3d0;
    return r0;
}
