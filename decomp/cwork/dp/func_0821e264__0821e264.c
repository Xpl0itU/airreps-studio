/*
 * func_0821e264 — S865 CM4 image, flash 0x0821E264, 94 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0821e264  push {r0, r1, r2, r4, r5, r6, r7, lr}
 *   0x0821e266  ldr r4, [pc, #0x5c]
 *   0x0821e268  mov r5, r0
 *   0x0821e26a  movs r6, #0
 *   0x0821e26c  movs r2, #0x14
 *   0x0821e26e  cmp r6, #6
 *   0x0821e270  bne #0x821e276
 *   0x0821e272  movs r4, #0
 *   0x0821e274  b #0x821e284
 *   0x0821e276  mul r3, r2, r6
 *   0x0821e27a  ldr r1, [r3, r4]
 *   0x0821e27c  cmp r1, r5
 *   0x0821e27e  bne #0x821e2be
 *   0x0821e280  adds r4, r4, r3
 *   0x0821e282  bne #0x821e2a8
 *   0x0821e284  mov r0, r5
 *   0x0821e286  bl #0x8295e70
 *   0x0821e28a  ldr r1, [pc, #0x3c]
 *   0x0821e28c  mov r7, r0
 *   0x0821e28e  mov r3, r0
 *   0x0821e290  movs r2, #1
 *   0x0821e292  ldr r0, [pc, #0x38]
 *   0x0821e294  bl #0x8309260
 *   0x0821e298  cbnz r7, #0x821e2a8
 *   0x0821e29a  ldr r1, [pc, #0x34]
 *   0x0821e29c  mov.w r2, #0x160
 *   0x0821e2a0  add.w r0, r1, #0x40
 *   0x0821e2a4  bl #0x8267e20
 *   0x0821e2a8  strd r4, r6, [sp]
 *   0x0821e2ac  ldr r1, [pc, #0x24]
 *   0x0821e2ae  ldr r0, [pc, #0x1c]
 *   0x0821e2b0  mov r3, r5
 *   0x0821e2b2  movs r2, #3
 *   0x0821e2b4  bl #0x8309260
 *   0x0821e2b8  mov r0, r4
 *   0x0821e2ba  add sp, #0xc
 *   0x0821e2bc  pop {r4, r5, r6, r7, pc}
 *   0x0821e2be  adds r6, #1
 *   0x0821e2c0  b #0x821e26e
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295e70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0821e264(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821e264;
L0821e264:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x142339C8u;
    r5 = r0;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0821e26e:
    { int64_t _d = (int64_t)(r6) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000006u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821e276;
L0821e272:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821e284;
L0821e276:
    r3 = r2 * r6;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r4));
    { int64_t _d = (int64_t)(r1) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r5)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821e2be;
L0821e280:
    { uint64_t _s = (uint64_t)(r4) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if (!fZ) goto L0821e2a8;
L0821e284:
    r0 = r5;
    r0 = ext_08295e70(r0, r1, r2, r3);
    r1 = 0x06081684u;
    r7 = r0;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r7 != 0) goto L0821e2a8;
L0821e29a:
    r1 = 0x060816BDu;
    r2 = 0x00000160u;
    r0 = r1 + 0x00000040u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0821e2a8:
    *(volatile uint32_t *)((_frame + 992)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r6;
    r1 = 0x06081738u;
    r0 = 0x08339484u;
    r3 = r5;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0821e2be:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L0821e26e;
    return r0;
}
