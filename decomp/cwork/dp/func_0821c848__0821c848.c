/*
 * func_0821c848 — S865 CM4 image, flash 0x0821C848, 44 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0821c848  push {r4, r5, r6, lr}
 *   0x0821c84a  movs r1, #3
 *   0x0821c84c  mov r5, r0
 *   0x0821c84e  movs r0, #0xc
 *   0x0821c850  bl #0x82186b8
 *   0x0821c854  mov r4, r0
 *   0x0821c856  cbz r0, #0x821c864
 *   0x0821c858  movs r3, #0
 *   0x0821c85a  mov r2, r3
 *   0x0821c85c  mov r1, r5
 *   0x0821c85e  movs r0, #1
 *   0x0821c860  bl #0x821c0a4
 *   0x0821c864  mov r3, r4
 *   0x0821c866  ldr r1, [pc, #0xc]
 *   0x0821c868  ldr r0, [pc, #0xc]
 *   0x0821c86a  pop.w {r4, r5, r6, lr}
 *   0x0821c86e  movs r2, #1
 *   0x0821c870  b.w #0x8309260
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082186b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821c0a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0821c848(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821c848;
L0821c848:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0821c864;
L0821c858:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = r5;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0821c0a4(r0, r1, r2, r3);
L0821c864:
    r3 = r4;
    r1 = 0x0607F889u;
    r0 = 0x08339484u;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
    return r0;
}
