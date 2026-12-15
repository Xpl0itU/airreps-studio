/*
 * func_081cee8c — S865 CM4 image, flash 0x081CEE8C, 24 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081cee8c  adds r3, r0, #4
 *   0x081cee8e  movs r0, #0
 *   0x081cee90  ldr r2, [r3, #-0x4]
 *   0x081cee94  adds r3, #8
 *   0x081cee96  cbnz r2, #0x81cee9a
 *   0x081cee98  bx lr
 *   0x081cee9a  ldr r1, [r3, #-0x8]
 *   0x081cee9e  mla r0, r1, r2, r0
 *   0x081ceea2  b #0x81cee90
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_081cee8c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081cee8c;
L081cee8c:
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081cee90:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -4));
    { uint64_t _s = (uint64_t)(r3) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if (r2 != 0) goto L081cee9a;
L081cee98:
    return r0;
L081cee9a:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -8));
    r0 = r1 * r2 + r0;
    goto L081cee90;
    return r0;
}
