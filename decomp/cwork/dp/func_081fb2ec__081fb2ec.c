/*
 * func_081fb2ec — S865 CM4 image, flash 0x081FB2EC, 22 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081fb2ec  movs r3, #0
 *   0x081fb2ee  push {r4, lr}
 *   0x081fb2f0  mov r4, r3
 *   0x081fb2f2  sxtb r2, r3
 *   0x081fb2f4  cmp r1, r2
 *   0x081fb2f6  bgt #0x81fb2fa
 *   0x081fb2f8  pop {r4, pc}
 *   0x081fb2fa  str.w r4, [r0, r3, lsl #2]
 *   0x081fb2fe  adds r3, #1
 *   0x081fb300  b #0x81fb2f2
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_081fb2ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fb2ec;
L081fb2ec:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r3;
L081fb2f2:
    r2 = (uint32_t)((int32_t)(r3 << 24) >> 24);
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L081fb2fa;
L081fb2f8:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L081fb2fa:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + (r3 << 2))) = (uint32_t)r4;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L081fb2f2;
    return r0;
}
