/*
 * func_0825b8f8 — S865 CM4 image, flash 0x0825B8F8, 30 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0825b8f8  push {r4, r5, r6, lr}
 *   0x0825b8fa  movs r3, #0
 *   0x0825b8fc  movs r5, #0x2a
 *   0x0825b8fe  cmp r3, r2
 *   0x0825b900  bne #0x825b904
 *   0x0825b902  pop {r4, r5, r6, pc}
 *   0x0825b904  ldrb r4, [r0, r3]
 *   0x0825b906  sub.w r6, r4, #0x30
 *   0x0825b90a  cmp r6, #0x4a
 *   0x0825b90c  ite hi
 *   0x0825b90e  strb r5, [r1, r3]
 *   0x0825b910  strb r4, [r1, r3]
 *   0x0825b912  adds r3, #1
 *   0x0825b914  b #0x825b8fe
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_0825b8f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0825b8f8;
L0825b8f8:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0x0000002Au;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0825b8fe:
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825b904;
L0825b902:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0825b904:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r3));
    r6 = r4 - 0x00000030u;
    { int64_t _d = (int64_t)(r6) - (0x0000004Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000004Au)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r3)) = (uint8_t)r5;
    }
    if ((!fC || fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r3)) = (uint8_t)r4;
    }
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0825b8fe;
    return r0;
}
