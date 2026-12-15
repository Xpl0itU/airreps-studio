/*
 * func_082b5f34 — S865 CM4 image, flash 0x082B5F34, 26 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082b5f34  push {r4, lr}
 *   0x082b5f36  ldrb.w r4, [sp, #8]
 *   0x082b5f3a  muls r2, r4, r2
 *   0x082b5f3c  movw r4, #0x4e2
 *   0x082b5f40  muls r2, r4, r2
 *   0x082b5f42  cbnz r3, #0x82b5f4a
 *   0x082b5f44  subs r0, r1, r0
 *   0x082b5f46  add r0, r2
 *   0x082b5f48  pop {r4, pc}
 *   0x082b5f4a  add r0, r1
 *   0x082b5f4c  b #0x82b5f46
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_082b5f34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082b5f34;
L082b5f34:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = *(volatile uint8_t *)((_frame + 1024));
    r2 = r4 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x04E2u;
    r2 = r4 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (r3 != 0) goto L082b5f4a;
L082b5f44:
    { int64_t _d = (int64_t)(r1) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r0)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L082b5f46:
    r0 = r0 + r2;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L082b5f4a:
    r0 = r0 + r1;
    goto L082b5f46;
    return r0;
}
