/*
 * func_082ec7dc — S865 CM4 image, flash 0x082EC7DC, 22 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082ec7dc  movs r3, #0
 *   0x082ec7de  push {r4, lr}
 *   0x082ec7e0  cmp r3, r2
 *   0x082ec7e2  blt #0x82ec7e6
 *   0x082ec7e4  pop {r4, pc}
 *   0x082ec7e6  ldrsh.w r4, [r1, r3, lsl #1]
 *   0x082ec7ea  strh.w r4, [r0, r3, lsl #1]
 *   0x082ec7ee  adds r3, #1
 *   0x082ec7f0  b #0x82ec7e0
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_082ec7dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082ec7dc;
L082ec7dc:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
L082ec7e0:
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L082ec7e6;
L082ec7e4:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ec7e6:
    r4 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r1 + (r3 << 1))));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + (r3 << 1))) = (uint16_t)r4;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L082ec7e0;
    return r0;
}
