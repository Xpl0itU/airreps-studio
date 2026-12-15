/*
 * func_081ff1cc — S865 CM4 image, flash 0x081FF1CC, 32 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081ff1cc  push {r4, lr}
 *   0x081ff1ce  movs r0, #1
 *   0x081ff1d0  bl #0x821f59c
 *   0x081ff1d4  mov r4, r0
 *   0x081ff1d6  cbz r0, #0x81ff1e8
 *   0x081ff1d8  ldr r3, [r0]
 *   0x081ff1da  ldr r1, [pc, #0x10]
 *   0x081ff1dc  ldr r0, [pc, #0x10]
 *   0x081ff1de  movs r2, #1
 *   0x081ff1e0  bl #0x8309260
 *   0x081ff1e4  mov r0, r4
 *   0x081ff1e6  pop {r4, pc}
 *   0x081ff1e8  mov r3, r0
 *   0x081ff1ea  b #0x81ff1da
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821f59c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081ff1cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ff1cc;
L081ff1cc:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0821f59c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L081ff1e8;
L081ff1d8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
L081ff1da:
    r1 = 0x0605F907u;
    r0 = 0x08338C50u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ff1e8:
    r3 = r0;
    goto L081ff1da;
    return r0;
}
