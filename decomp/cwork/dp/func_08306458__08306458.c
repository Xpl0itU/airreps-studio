/*
 * func_08306458 — S865 CM4 image, flash 0x08306458, 38 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08306458  push {r4, lr}
 *   0x0830645a  subs r1, #1
 *   0x0830645c  mov r3, r0
 *   0x0830645e  cbz r2, #0x830646e
 *   0x08306460  ldrb r4, [r1, #1]!
 *   0x08306464  strb r4, [r3], #1
 *   0x08306468  subs r2, #1
 *   0x0830646a  cmp r4, #0
 *   0x0830646c  bne #0x830645e
 *   0x0830646e  add r2, r3
 *   0x08306470  movs r1, #0
 *   0x08306472  cmp r3, r2
 *   0x08306474  bne #0x8306478
 *   0x08306476  pop {r4, pc}
 *   0x08306478  strb r1, [r3], #1
 *   0x0830647c  b #0x8306472
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_08306458(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08306458;
L08306458:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = r0;
L0830645e:
    if (r2 == 0) goto L0830646e;
L08306460:
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r1 + 1));
    r4 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r1 = (uint32_t)_ea;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    r3 += 1;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0830645e;
L0830646e:
    r2 = r2 + r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08306472:
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08306478;
L08306476:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08306478:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r1;
    r3 += 1;
    goto L08306472;
    return r0;
}
