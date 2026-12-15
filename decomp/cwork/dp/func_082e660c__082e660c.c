/*
 * func_082e660c — S865 CM4 image, flash 0x082E660C, 26 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082e660c  ldrb r2, [r0, #8]
 *   0x082e660e  ldrh r3, [r0, #6]
 *   0x082e6610  cmp r2, #0x87
 *   0x082e6612  bne #0x82e6622
 *   0x082e6614  sub.w r0, r3, #8
 *   0x082e6618  cmp r0, #1
 *   0x082e661a  ite hi
 *   0x082e661c  movs r0, #0
 *   0x082e661e  movs r0, #1
 *   0x082e6620  bx lr
 *   0x082e6622  movs r0, #0
 *   0x082e6624  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_082e660c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082e660c;
L082e660c:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 6));
    { int64_t _d = (int64_t)(r2) - (0x00000087u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000087u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e6622;
L082e6614:
    r0 = r3 - 0x00000008u;
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r0 = 0x00000000u;
    }
    if ((!fC || fZ)) {
        r0 = 0x00000001u;
    }
    return r0;
L082e6622:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
    return r0;
}
