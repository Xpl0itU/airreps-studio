/*
 * func_081ff2dc — S865 CM4 image, flash 0x081FF2DC, 98 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081ff2dc  push.w {r3, r4, r5, r6, r7, r8, sb, lr}
 *   0x081ff2e0  ldr r3, [pc, #0x5c]
 *   0x081ff2e2  ldr r4, [r3]
 *   0x081ff2e4  mov r6, r0
 *   0x081ff2e6  mov r7, r1
 *   0x081ff2e8  mov r8, r2
 *   0x081ff2ea  cbnz r4, #0x81ff2fc
 *   0x081ff2ec  ldr r1, [pc, #0x54]
 *   0x081ff2ee  ldr r0, [pc, #0x58]
 *   0x081ff2f0  mov r2, r4
 *   0x081ff2f2  bl #0x8309260
 *   0x081ff2f6  mov r0, r4
 *   0x081ff2f8  pop.w {r3, r4, r5, r6, r7, r8, sb, pc}
 *   0x081ff2fc  ldr r5, [r4, #0xc]
 *   0x081ff2fe  mov.w sb, #6
 *   0x081ff302  movs r4, #0
 *   0x081ff304  cbnz r5, #0x81ff314
 *   0x081ff306  ldr r1, [pc, #0x44]
 *   0x081ff308  ldr r0, [pc, #0x3c]
 *   0x081ff30a  mov r3, r4
 *   0x081ff30c  movs r2, #1
 *   0x081ff30e  bl #0x8309260
 *   0x081ff312  b #0x81ff2f6
 *   0x081ff314  cbz r6, #0x81ff31c
 *   0x081ff316  ldr r3, [r5, #0x20]
 *   0x081ff318  tst r6, r3
 *   0x081ff31a  beq #0x81ff33a
 *   0x081ff31c  adds r4, #1
 *   0x081ff31e  cbz r7, #0x81ff33a
 *   0x081ff320  cmp.w r8, #0
 *   0x081ff324  beq #0x81ff33a
 *   0x081ff326  mla r0, sb, r4, r7
 *   0x081ff32a  movs r2, #6
 *   0x081ff32c  add.w r1, r5, #0xc
 *   0x081ff330  subs r0, #6
 *   0x081ff332  bl #0x820c1e6
 *   0x081ff336  cmp r4, r8
 *   0x081ff338  beq #0x81ff306
 *   0x081ff33a  ldr r5, [r5, #4]
 *   0x081ff33c  b #0x81ff304
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081ff2dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ff2dc;
L081ff2dc:
    *(uint32_t *)(_frame + 992) = r3;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x14231F50u;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r6 = r0;
    r7 = r1;
    r8 = r2;
    if (r4 != 0) goto L081ff2fc;
L081ff2ec:
    r1 = 0x0605FA53u;
    r0 = 0x08338C50u;
    r2 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
L081ff2f6:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 992);
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ff2fc:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r9 = 0x00000006u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081ff304:
    if (r5 != 0) goto L081ff314;
L081ff306:
    r1 = 0x0605FA94u;
    r0 = 0x08338C50u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081ff2f6;
L081ff314:
    if (r6 == 0) goto L081ff31c;
L081ff316:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32));
    _res = (r6 & r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ff33a;
L081ff31c:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if (r7 == 0) goto L081ff33a;
L081ff320:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ff33a;
L081ff326:
    r0 = r9 * r4 + r7;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x0000000Cu;
    { int64_t _d = (int64_t)(r0) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000006u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r8)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ff306;
L081ff33a:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    goto L081ff304;
    return r0;
}
