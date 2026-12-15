/*
 * func_081f6c78 — S865 CM4 image, flash 0x081F6C78, 30 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081f6c78  cbz r0, #0x81f6c94
 *   0x081f6c7a  ldrb r3, [r0, #3]
 *   0x081f6c7c  ldrb r0, [r0, #2]
 *   0x081f6c7e  cbnz r3, #0x81f6c8a
 *   0x081f6c80  ands r0, r0, #3
 *   0x081f6c84  it ne
 *   0x081f6c86  movs r0, #1
 *   0x081f6c88  bx lr
 *   0x081f6c8a  and r0, r0, #3
 *   0x081f6c8e  subs r3, r0, #3
 *   0x081f6c90  rsbs r0, r3, #0
 *   0x081f6c92  adcs r0, r3
 *   0x081f6c94  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_081f6c78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081f6c78;
L081f6c78:
    if (r0 == 0) goto L081f6c94;
L081f6c7a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 3));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    if (r3 != 0) goto L081f6c8a;
L081f6c80:
    r0 = (r0 & 0x00000003u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000001u;
    }
    return r0;
L081f6c8a:
    r0 = (r0 & 0x00000003u);
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(0x00000000u) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r3)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r0) + (r3) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L081f6c94:
    return r0;
    return r0;
}
