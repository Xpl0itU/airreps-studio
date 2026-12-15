/*
 * func_081e63e0 — S865 CM4 image, flash 0x081E63E0, 34 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081e63e0  push {r0, r1, r2, r4, r5, lr}
 *   0x081e63e2  mov r3, r0
 *   0x081e63e4  mov r4, r1
 *   0x081e63e6  mov r5, r2
 *   0x081e63e8  movs r1, #5
 *   0x081e63ea  ldr r2, [pc, #0x18]
 *   0x081e63ec  mov r0, sp
 *   0x081e63ee  bl #0x83062e0
 *   0x081e63f2  mov r3, r5
 *   0x081e63f4  mov r2, r4
 *   0x081e63f6  mov r1, sp
 *   0x081e63f8  ldr r0, [pc, #0xc]
 *   0x081e63fa  bl #0x81e6a38
 *   0x081e63fe  add sp, #0xc
 *   0x081e6400  pop {r4, r5, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e6a38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081e63e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e63e0;
L081e63e0:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = r0;
    r4 = r1;
    r5 = r2;
    r1 = 0x00000005u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0830EA0Du;
    r0 = (uint32_t)(uintptr_t)(_frame + 1000);
    r0 = ext_083062e0(r0, r1, r2, r3);
    r3 = r5;
    r2 = r4;
    r1 = (uint32_t)(uintptr_t)(_frame + 1000);
    r0 = 0x0830EA10u;
    r0 = ext_081e6a38(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
