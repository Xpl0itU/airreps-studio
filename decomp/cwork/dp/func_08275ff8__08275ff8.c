/*
 * func_08275ff8 — S865 CM4 image, flash 0x08275FF8, 28 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08275ff8  push {r3, r4, r5, lr}
 *   0x08275ffa  movs r2, #0
 *   0x08275ffc  mov r4, r0
 *   0x08275ffe  mov r5, r1
 *   0x08276000  ldr r0, [pc, #0x10]
 *   0x08276002  ldr r1, [pc, #0x14]
 *   0x08276004  bl #0x81fc2e4
 *   0x08276008  mov r1, r5
 *   0x0827600a  mov r0, r4
 *   0x0827600c  pop.w {r3, r4, r5, lr}
 *   0x08276010  b.w #0x8275f1c
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08275ff8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08275ff8;
L08275ff8:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r5 = r1;
    r0 = 0x0830F803u;
    r1 = 0x0604C2F1u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r1 = r5;
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
