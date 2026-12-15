/*
 * func_0822e704 — S865 CM4 image, flash 0x0822E704, 28 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0822e704  push {r4, lr}
 *   0x0822e706  subs r2, r0, #1
 *   0x0822e708  movs r4, #0xa
 *   0x0822e70a  movs r0, #0
 *   0x0822e70c  ldrb r3, [r2, #1]!
 *   0x0822e710  subs r3, #0x30
 *   0x0822e712  uxtb r1, r3
 *   0x0822e714  cmp r1, #9
 *   0x0822e716  bls #0x822e71a
 *   0x0822e718  pop {r4, pc}
 *   0x0822e71a  mla r0, r4, r0, r3
 *   0x0822e71e  b #0x822e70c
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_0822e704(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0822e704;
L0822e704:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r4 = 0x0000000Au;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0822e70c:
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r2 + 1));
    r3 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r2 = (uint32_t)_ea;
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r1) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000009u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0822e71a;
L0822e718:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L0822e71a:
    r0 = r4 * r0 + r3;
    goto L0822e70c;
    return r0;
}
