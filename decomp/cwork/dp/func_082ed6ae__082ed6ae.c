/*
 * func_082ed6ae — S865 CM4 image, flash 0x082ED6AE, 30 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082ed6ae  push {r4, r5, r6, lr}
 *   0x082ed6b0  mov r4, r0
 *   0x082ed6b2  movs r0, #0
 *   0x082ed6b4  mov r3, r0
 *   0x082ed6b6  cmp r3, r2
 *   0x082ed6b8  blt #0x82ed6bc
 *   0x082ed6ba  pop {r4, r5, r6, pc}
 *   0x082ed6bc  ldrh.w r6, [r4, r3, lsl #1]
 *   0x082ed6c0  ldrh.w r5, [r1, r3, lsl #1]
 *   0x082ed6c4  adds r3, #1
 *   0x082ed6c6  smlabb r0, r6, r5, r0
 *   0x082ed6ca  b #0x82ed6b6
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_082ed6ae(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082ed6ae;
L082ed6ae:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
L082ed6b6:
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L082ed6bc;
L082ed6ba:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ed6bc:
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + (r3 << 1)));
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + (r3 << 1)));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = (uint32_t)((int32_t)(int16_t)(r6 & 0xFFFFu) * (int32_t)(int16_t)(r5 & 0xFFFFu) + (int32_t)r0);
    goto L082ed6b6;
    return r0;
}
