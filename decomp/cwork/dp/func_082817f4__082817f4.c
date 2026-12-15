/*
 * func_082817f4 — S865 CM4 image, flash 0x082817F4, 16 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082817f4  ldr r3, [pc, #0xc]
 *   0x082817f6  ldr.w r3, [r3, #0x164]
 *   0x082817fa  cmp r3, r0
 *   0x082817fc  bne #0x8281802
 *   0x082817fe  b.w #0x828176c
 *   0x08281802  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_082817f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082817f4;
L082817f4:
    r3 = 0x14241518u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 356));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08281802;
L082817fe:
    return r0;
L08281802:
    return r0;
    return r0;
}
