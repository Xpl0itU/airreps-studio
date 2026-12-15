/*
 * func_0836121a — S865 CM4 image, flash 0x0836121A, 22 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0836121a  ldrd r2, r3, [r0]
 *   0x0836121e  ldrd r0, r1, [r1]
 *   0x08361222  cmp r1, r3
 *   0x08361224  it eq
 *   0x08361226  cmp r0, r2
 *   0x08361228  ite lo
 *   0x0836122a  movs r0, #1
 *   0x0836122c  movs r0, #0
 *   0x0836122e  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_0836121a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0836121a;
L0836121a:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0)) + 4);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r1)) + 4);
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        { int64_t _d = (int64_t)(r0) - (r2);
          _res = (uint32_t)_d; fC = (_d >= 0);
          fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r0 = 0x00000001u;
    }
    if (fC) {
        r0 = 0x00000000u;
    }
    return r0;
    return r0;
}
