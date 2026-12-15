/*
 * func_08272070 — S865 CM4 image, flash 0x08272070, 124 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08272070  push {r3, r4, r5, lr}
 *   0x08272072  movs r2, #0
 *   0x08272074  mov r4, r0
 *   0x08272076  ldr r1, [pc, #0x74]
 *   0x08272078  ldr r0, [pc, #0x74]
 *   0x0827207a  ldr r5, [pc, #0x78]
 *   0x0827207c  bl #0x81fc310
 *   0x08272080  movs r1, #1
 *   0x08272082  mov r0, r4
 *   0x08272084  bl #0x8281984
 *   0x08272088  mov r4, r0
 *   0x0827208a  bl #0x829688c
 *   0x0827208e  add.w r1, r4, #0xc
 *   0x08272092  ldr r0, [r5]
 *   0x08272094  bl #0x8281a08
 *   0x08272098  ldr r3, [pc, #0x5c]
 *   0x0827209a  ldr r2, [r5]
 *   0x0827209c  ldr r3, [r3]
 *   0x0827209e  str r2, [r3, #0x24]
 *   0x082720a0  bl #0x82968cc
 *   0x082720a4  ldr r1, [r4, #0x68]
 *   0x082720a6  cbz r1, #0x82720b8
 *   0x082720a8  movw r3, #0x726
 *   0x082720ac  ldr r2, [pc, #0x4c]
 *   0x082720ae  movs r0, #0
 *   0x082720b0  bl #0x82824b0
 *   0x082720b4  movs r3, #0
 *   0x082720b6  str r3, [r4, #0x68]
 *   0x082720b8  mov r1, r4
 *   0x082720ba  ldr r4, [pc, #0x44]
 *   0x082720bc  ldr r2, [pc, #0x3c]
 *   0x082720be  movw r3, #0x729
 *   0x082720c2  movs r0, #1
 *   0x082720c4  bl #0x828298c
 *   0x082720c8  ldr.w r1, [r4, #0x130]
 *   0x082720cc  cbz r1, #0x82720ea
 *   0x082720ce  movw r3, #0x72d
 *   0x082720d2  movs r0, #0
 *   0x082720d4  ldr r2, [pc, #0x24]
 *   0x082720d6  bl #0x82824b0
 *   0x082720da  movs r0, #0
 *   0x082720dc  str.w r0, [r4, #0x130]
 *   0x082720e0  pop.w {r3, r4, r5, lr}
 *   0x082720e4  movs r1, #1
 *   0x082720e6  b.w #0x827117c
 *   0x082720ea  pop {r3, r4, r5, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281984(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281a08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828298c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829688c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082968cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08272070(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08272070;
L08272070:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r1 = 0x06049BFBu;
    r0 = 0x0830F803u;
    r5 = 0x14241898u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08281984(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_0829688c(r0, r1, r2, r3);
    r1 = r4 + 0x0000000Cu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_08281a08(r0, r1, r2, r3);
    r3 = 0x142416FCu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36)) = (uint32_t)r2;
    r0 = ext_082968cc(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 104));
    if (r1 == 0) goto L082720b8;
L082720a8:
    r3 = 0x0726u;
    r2 = 0x0832C40Du;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 104)) = (uint32_t)r3;
L082720b8:
    r1 = r4;
    r4 = 0x14241518u;
    r2 = 0x0832C40Du;
    r3 = 0x0729u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828298c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 304));
    if (r1 == 0) goto L082720ea;
L082720ce:
    r3 = 0x072Du;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0832C40Du;
    r0 = ext_082824b0(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 304)) = (uint32_t)r0;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L082720ea:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
