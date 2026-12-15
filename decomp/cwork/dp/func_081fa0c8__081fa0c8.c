/*
 * func_081fa0c8 — S865 CM4 image, flash 0x081FA0C8, 106 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081fa0c8  push.w {r0, r1, r2, r4, r5, r6, r7, r8, sb, lr}
 *   0x081fa0cc  mov r5, r1
 *   0x081fa0ce  mov r4, r0
 *   0x081fa0d0  cbnz r0, #0x81fa0f8
 *   0x081fa0d2  ldr r6, [pc, #0x60]
 *   0x081fa0d4  ldr r1, [pc, #0x60]
 *   0x081fa0d6  ldrb r3, [r6, #6]
 *   0x081fa0d8  ldr r0, [pc, #0x60]
 *   0x081fa0da  movs r2, #1
 *   0x081fa0dc  bl #0x8309e10
 *   0x081fa0e0  bl #0x81fc7d8
 *   0x081fa0e4  str r0, [r6, #0x10]
 *   0x081fa0e6  ldr r7, [pc, #0x58]
 *   0x081fa0e8  ldr.w sb, [pc, #0x48]
 *   0x081fa0ec  movs r6, #0x41
 *   0x081fa0ee  subs r6, #1
 *   0x081fa0f0  bne #0x81fa118
 *   0x081fa0f2  add sp, #0xc
 *   0x081fa0f4  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x081fa0f8  cmp r0, #2
 *   0x081fa0fa  bne #0x81fa0e6
 *   0x081fa0fc  bl #0x81fc7d8
 *   0x081fa100  ldr r3, [pc, #0x30]
 *   0x081fa102  ldr r1, [pc, #0x40]
 *   0x081fa104  ldr r2, [r3, #0x10]
 *   0x081fa106  subs r0, r0, r2
 *   0x081fa108  strd r5, r0, [sp]
 *   0x081fa10c  movs r2, #3
 *   0x081fa10e  ldrb r3, [r3, #6]
 *   0x081fa110  ldr r0, [pc, #0x28]
 *   0x081fa112  bl #0x8309e10
 *   0x081fa116  b #0x81fa0e6
 *   0x081fa118  ldr.w r8, [r7, #0x10]
 *   0x081fa11c  cmp.w r8, #0
 *   0x081fa120  beq #0x81fa12e
 *   0x081fa122  ldrb.w r1, [sb, #6]
 *   0x081fa126  ldr r0, [pc, #0xc]
 *   0x081fa128  mov r3, r5
 *   0x081fa12a  mov r2, r4
 *   0x081fa12c  blx r8
 *   0x081fa12e  adds r7, #0x14
 *   0x081fa130  b #0x81fa0ee
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081fa0c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fa0c8;
L081fa0c8:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r1;
    r4 = r0;
    if (r0 != 0) goto L081fa0f8;
L081fa0d2:
    r6 = 0x142318B0u;
    r1 = 0x06026BD4u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 6));
    r0 = 0x08338D4Cu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    r0 = ext_081fc7d8(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 16)) = (uint32_t)r0;
L081fa0e6:
    r7 = 0x142313B0u;
    r9 = 0x142318B0u;
    r6 = 0x00000041u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081fa0ee:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    if (!fZ) goto L081fa118;
L081fa0f2:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L081fa0f8:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fa0e6;
L081fa0fc:
    r0 = ext_081fc7d8(r0, r1, r2, r3);
    r3 = 0x142318B0u;
    r1 = 0x06026C1Fu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 984)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r0;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6));
    r0 = 0x08338D4Cu;
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L081fa0e6;
L081fa118:
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 16));
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fa12e;
L081fa122:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 6));
    r0 = 0x142318B0u;
    r3 = r5;
    r2 = r4;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r8)(r0, r1, r2, r3);
L081fa12e:
    { uint64_t _s = (uint64_t)(r7) + (0x00000014u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000014u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L081fa0ee;
    return r0;
}
