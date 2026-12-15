/*
 * func_082d2f80 — S865 CM4 image, flash 0x082D2F80, 26 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082d2f80  ldr r3, [r1, #4]
 *   0x082d2f82  cmp r1, r3
 *   0x082d2f84  beq #0x82d2f96
 *   0x082d2f86  ldr r2, [r3, #0x1c]
 *   0x082d2f88  cmp r2, r0
 *   0x082d2f8a  bne #0x82d2f92
 *   0x082d2f8c  add.w r0, r3, #8
 *   0x082d2f90  bx lr
 *   0x082d2f92  ldr r3, [r3, #4]
 *   0x082d2f94  b #0x82d2f82
 *   0x082d2f96  movs r0, #0
 *   0x082d2f98  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_082d2f80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d2f80;
L082d2f80:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
L082d2f82:
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d2f96;
L082d2f86:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 28));
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d2f92;
L082d2f8c:
    r0 = r3 + 0x00000008u;
    return r0;
L082d2f92:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    goto L082d2f82;
L082d2f96:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
    return r0;
}
