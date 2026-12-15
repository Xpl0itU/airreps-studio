/*
 * func_08295ff8 — S865 CM4 image, flash 0x08295FF8, 50 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08295ff8  push {r3, r4, r5, lr}
 *   0x08295ffa  mov r2, r0
 *   0x08295ffc  ldr r1, [pc, #0x2c]
 *   0x08295ffe  mov r4, r0
 *   0x08296000  ldr r0, [pc, #0x2c]
 *   0x08296002  bl #0x8281ef2
 *   0x08296006  mov r5, r0
 *   0x08296008  cbnz r0, #0x8296018
 *   0x0829600a  ldr r2, [pc, #0x28]
 *   0x0829600c  movw r3, #0x4b5
 *   0x08296010  add.w r1, r2, #0x5e
 *   0x08296014  bl #0x81fc7fc
 *   0x08296018  mov r0, r5
 *   0x0829601a  movs r1, #0
 *   0x0829601c  bl #0x8281eba
 *   0x08296020  mov r0, r4
 *   0x08296022  pop.w {r3, r4, r5, lr}
 *   0x08296026  b.w #0x8295454
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281eba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08295ff8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08295ff8;
L08295ff8:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = r0;
    r1 = 0x08281EE9u;
    r4 = r0;
    r0 = 0x1424193Cu;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L08296018;
L0829600a:
    r2 = 0x060E3199u;
    r3 = 0x04B5u;
    r1 = r2 + 0x0000005Eu;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08296018:
    r0 = r5;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08281eba(r0, r1, r2, r3);
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
