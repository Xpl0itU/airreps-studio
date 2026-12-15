/*
 * func_081fa390 — S865 CM4 image, flash 0x081FA390, 86 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081fa390  push {r0, r1, r2, r4, r5, lr}
 *   0x081fa392  bl #0x81fdafc
 *   0x081fa396  ldr r5, [pc, #0x50]
 *   0x081fa398  mov r4, r0
 *   0x081fa39a  bl #0x81fc7d8
 *   0x081fa39e  ldr r3, [r5, #0x10]
 *   0x081fa3a0  ldr r1, [pc, #0x48]
 *   0x081fa3a2  subs r0, r0, r3
 *   0x081fa3a4  str r0, [sp]
 *   0x081fa3a6  ldrb r3, [r5, #6]
 *   0x081fa3a8  ldr r0, [pc, #0x44]
 *   0x081fa3aa  movs r2, #2
 *   0x081fa3ac  bl #0x8309e10
 *   0x081fa3b0  ldrb r3, [r5, #0x14]
 *   0x081fa3b2  cmp r3, #0x60
 *   0x081fa3b4  beq #0x81fa3c8
 *   0x081fa3b6  ldr r1, [pc, #0x3c]
 *   0x081fa3b8  ldr r0, [pc, #0x34]
 *   0x081fa3ba  ldr r4, [pc, #0x3c]
 *   0x081fa3bc  movs r2, #0
 *   0x081fa3be  bl #0x8309260
 *   0x081fa3c2  mov r0, r4
 *   0x081fa3c4  add sp, #0xc
 *   0x081fa3c6  pop {r4, r5, pc}
 *   0x081fa3c8  mov r1, r4
 *   0x081fa3ca  ldr r0, [r5, #8]
 *   0x081fa3cc  bl #0x8295d64
 *   0x081fa3d0  ldr r3, [pc, #0x28]
 *   0x081fa3d2  cmp r0, r3
 *   0x081fa3d4  mov r4, r0
 *   0x081fa3d6  bne #0x81fa3c2
 *   0x081fa3d8  ldr r0, [pc, #0x24]
 *   0x081fa3da  movs r2, #0x64
 *   0x081fa3dc  add.w r1, r5, #0x28
 *   0x081fa3e0  bl #0x81fa320
 *   0x081fa3e4  b #0x81fa3c2
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa320(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fdafc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295d64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081fa390(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fa390;
L081fa390:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_081fdafc(r0, r1, r2, r3);
    r5 = 0x142318B0u;
    r4 = r0;
    r0 = ext_081fc7d8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r1 = 0x06026F0Bu;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r0 = 0x08338D4Cu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    { int64_t _d = (int64_t)(r3) - (0x00000060u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000060u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fa3c8;
L081fa3b6:
    r1 = 0x06026F55u;
    r0 = 0x08338D4Cu;
    r4 = 0x03FFFFF1u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081fa3c2:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081fa3c8:
    r1 = r4;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r0 = ext_08295d64(r0, r1, r2, r3);
    r3 = 0x03FFFFFAu;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (!fZ) goto L081fa3c2;
L081fa3d8:
    r0 = 0x0830F61Au;
    r2 = 0x00000064u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x00000028u;
    r0 = ext_081fa320(r0, r1, r2, r3);
    goto L081fa3c2;
    return r0;
}
