/*
 * func_0821ece4 — S865 CM4 image, flash 0x0821ECE4, 36 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0821ece4  push {r3, r4, r5, lr}
 *   0x0821ece6  mov r5, r0
 *   0x0821ece8  bl #0x821ec18
 *   0x0821ecec  movs r4, #0
 *   0x0821ecee  cmp r4, #0x14
 *   0x0821ecf0  bne #0x821ecfa
 *   0x0821ecf2  pop.w {r3, r4, r5, lr}
 *   0x0821ecf6  b.w #0x821ec48
 *   0x0821ecfa  mov r0, r4
 *   0x0821ecfc  mov r1, r5
 *   0x0821ecfe  adds r4, #1
 *   0x0821ed00  bl #0x821ec58
 *   0x0821ed04  uxtb r4, r4
 *   0x0821ed06  b #0x821ecee
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821ec18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ec58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0821ece4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821ece4;
L0821ece4:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r0 = ext_0821ec18(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0821ecee:
    { int64_t _d = (int64_t)(r4) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000014u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821ecfa;
L0821ecf2:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L0821ecfa:
    r0 = r4;
    r1 = r5;
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r0 = ext_0821ec58(r0, r1, r2, r3);
    r4 = r4 & 0xFFu;
    goto L0821ecee;
    return r0;
}
