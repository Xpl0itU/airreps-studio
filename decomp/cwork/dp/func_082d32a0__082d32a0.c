/*
 * func_082d32a0 — S865 CM4 image, flash 0x082D32A0, 26 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082d32a0  ldr r3, [r1, #4]
 *   0x082d32a2  cmp r1, r3
 *   0x082d32a4  beq #0x82d32b6
 *   0x082d32a6  ldr r2, [r3, #8]
 *   0x082d32a8  cmp r2, r0
 *   0x082d32aa  bne #0x82d32b2
 *   0x082d32ac  add.w r0, r3, #8
 *   0x082d32b0  bx lr
 *   0x082d32b2  ldr r3, [r3, #4]
 *   0x082d32b4  b #0x82d32a2
 *   0x082d32b6  movs r0, #0
 *   0x082d32b8  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_082d32a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d32a0;
L082d32a0:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
L082d32a2:
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d32b6;
L082d32a6:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d32b2;
L082d32ac:
    r0 = r3 + 0x00000008u;
    return r0;
L082d32b2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    goto L082d32a2;
L082d32b6:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
    return r0;
}
