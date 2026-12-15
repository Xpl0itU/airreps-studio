/*
 * func_081ff2b0 — S865 CM4 image, flash 0x081FF2B0, 34 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081ff2b0  push {r4, lr}
 *   0x081ff2b2  mov r1, r0
 *   0x081ff2b4  movs r0, #1
 *   0x081ff2b6  bl #0x81fed7c
 *   0x081ff2ba  cbz r0, #0x81ff2ce
 *   0x081ff2bc  ldr r4, [r0, #8]
 *   0x081ff2be  ldr r1, [pc, #0x14]
 *   0x081ff2c0  ldr r0, [pc, #0x14]
 *   0x081ff2c2  mov r3, r4
 *   0x081ff2c4  movs r2, #1
 *   0x081ff2c6  bl #0x8309260
 *   0x081ff2ca  mov r0, r4
 *   0x081ff2cc  pop {r4, pc}
 *   0x081ff2ce  mov r4, r0
 *   0x081ff2d0  b #0x81ff2be
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fed7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081ff2b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ff2b0;
L081ff2b0:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = r0;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    if (r0 == 0) goto L081ff2ce;
L081ff2bc:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
L081ff2be:
    r1 = 0x0605FA1Bu;
    r0 = 0x08338C50u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ff2ce:
    r4 = r0;
    goto L081ff2be;
    return r0;
}
