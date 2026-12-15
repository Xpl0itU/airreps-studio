/*
 * func_08296600 — S865 CM4 image, flash 0x08296600, 52 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08296600  push {r0, r1, r4, r5, r6, lr}
 *   0x08296602  movs r3, #0
 *   0x08296604  mov r4, r2
 *   0x08296606  mov r5, r0
 *   0x08296608  str r2, [sp]
 *   0x0829660a  movs r0, #0x40
 *   0x0829660c  mov r2, r3
 *   0x0829660e  mov r6, r1
 *   0x08296610  bl #0x8282e60
 *   0x08296614  movs r3, #0
 *   0x08296616  mov r2, r3
 *   0x08296618  mov r1, r6
 *   0x0829661a  str r4, [sp]
 *   0x0829661c  movs r0, #0x40
 *   0x0829661e  bl #0x826e2f8
 *   0x08296622  movs r3, #0
 *   0x08296624  mov r2, r4
 *   0x08296626  movs r1, #0x40
 *   0x08296628  mov r0, r5
 *   0x0829662a  add sp, #8
 *   0x0829662c  pop.w {r4, r5, r6, lr}
 *   0x08296630  b.w #0x8296578
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826e2f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282e60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08296600(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08296600;
L08296600:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r2;
    r5 = r0;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r2;
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r6 = r1;
    r0 = ext_08282e60(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = r6;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r4;
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826e2f8(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4;
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
