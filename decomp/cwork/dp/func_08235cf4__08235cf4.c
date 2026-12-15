/*
 * func_08235cf4 — S865 CM4 image, flash 0x08235CF4, 18 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08235cf4  mov r2, r0
 *   0x08235cf6  ldrd r0, r3, [r0, #0xc]
 *   0x08235cfa  subs r3, r3, r0
 *   0x08235cfc  subs r0, r3, #1
 *   0x08235cfe  itt mi
 *   0x08235d00  ldr r3, [r2, #8]
 *   0x08235d02  adds r0, r0, r3
 *   0x08235d04  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_08235cf4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08235cf4;
L08235cf4:
    r2 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12)) + 4);
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    }
    if (fN) {
        r0 = r0 + r3;
    }
    return r0;
    return r0;
}
