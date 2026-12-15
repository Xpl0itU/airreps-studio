/*
 * func_0835bec2 — S865 CM4 image, flash 0x0835BEC2, 26 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0835bec2  push {r4, lr}
 *   0x0835bec4  adds r2, r1, r0
 *   0x0835bec6  movs r3, #0
 *   0x0835bec8  cmp r1, r2
 *   0x0835beca  bne #0x835bed4
 *   0x0835becc  sdiv r0, r3, r0
 *   0x0835bed0  sxtb r0, r0
 *   0x0835bed2  pop {r4, pc}
 *   0x0835bed4  ldrsb r4, [r1], #1
 *   0x0835bed8  add r3, r4
 *   0x0835beda  b #0x835bec8
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_0835bec2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0835bec2;
L0835bec2:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    { uint64_t _s = (uint64_t)(r1) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0835bec8:
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835bed4;
L0835becc:
    r0 = (uint32_t)(r0 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r0 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r0);
    r0 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L0835bed4:
    r4 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r1)));
    r1 += 1;
    r3 = r3 + r4;
    goto L0835bec8;
    return r0;
}
