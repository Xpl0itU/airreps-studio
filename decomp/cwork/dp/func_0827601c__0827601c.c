/*
 * func_0827601c — S865 CM4 image, flash 0x0827601C, 26 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0827601c  push {r4, lr}
 *   0x0827601e  ldr r1, [pc, #0x18]
 *   0x08276020  mov r4, r0
 *   0x08276022  movs r2, #0
 *   0x08276024  ldr r0, [pc, #0x14]
 *   0x08276026  bl #0x81fc2e4
 *   0x0827602a  mov r0, r4
 *   0x0827602c  movs r1, #0x13
 *   0x0827602e  pop.w {r4, lr}
 *   0x08276032  b.w #0x8275f1c
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0827601c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827601c;
L0827601c:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x0604C2C0u;
    r4 = r0;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0830F803u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = r4;
    r1 = 0x00000013u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
