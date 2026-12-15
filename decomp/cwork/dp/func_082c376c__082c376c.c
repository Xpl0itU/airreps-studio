/*
 * func_082c376c — S865 CM4 image, flash 0x082C376C, 20 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082c376c  add r2, r1
 *   0x082c376e  subs r0, #1
 *   0x082c3770  cmp r2, r1
 *   0x082c3772  bne #0x82c3776
 *   0x082c3774  bx lr
 *   0x082c3776  ldrb r3, [r2, #-0x1]!
 *   0x082c377a  strb r3, [r0, #1]!
 *   0x082c377e  b #0x82c3770
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_082c376c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082c376c;
L082c376c:
    r2 = r2 + r1;
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L082c3770:
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c3776;
L082c3774:
    return r0;
L082c3776:
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r2 + -1));
    r3 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r2 = (uint32_t)_ea;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r0 + 1));
    *(volatile uint8_t *)(((uint8_t *)_ea)) = (uint8_t)r3;
    r0 = (uint32_t)_ea;
    goto L082c3770;
    return r0;
}
