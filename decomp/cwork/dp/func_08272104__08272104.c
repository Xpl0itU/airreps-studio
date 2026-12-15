/*
 * func_08272104 — S865 CM4 image, flash 0x08272104, 34 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08272104  push {r4, r5, r6, lr}
 *   0x08272106  mov r4, r0
 *   0x08272108  mov r5, r1
 *   0x0827210a  mov r6, r2
 *   0x0827210c  bl #0x8234638
 *   0x08272110  ldr r3, [pc, #0x14]
 *   0x08272112  cmp r0, r3
 *   0x08272114  bne #0x8272124
 *   0x08272116  mov r2, r6
 *   0x08272118  mov r1, r5
 *   0x0827211a  mov r0, r4
 *   0x0827211c  pop.w {r4, r5, r6, lr}
 *   0x08272120  b.w #0x81fd558
 *   0x08272124  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08234638(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08272104(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08272104;
L08272104:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r5 = r1;
    r6 = r2;
    r0 = ext_08234638(r0, r1, r2, r3);
    r3 = 0x03FFFFF5u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08272124;
L08272116:
    r2 = r6;
    r1 = r5;
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L08272124:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
