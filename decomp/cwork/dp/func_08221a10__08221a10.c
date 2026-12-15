/*
 * func_08221a10 — S865 CM4 image, flash 0x08221A10, 28 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08221a10  push {r0, r1, r2, lr}
 *   0x08221a12  mov r1, r0
 *   0x08221a14  str r0, [sp, #4]
 *   0x08221a16  movs r0, #2
 *   0x08221a18  bl #0x821e638
 *   0x08221a1c  ldr r1, [sp, #4]
 *   0x08221a1e  ldr r0, [pc, #0xc]
 *   0x08221a20  movs r2, #6
 *   0x08221a22  add sp, #0xc
 *   0x08221a24  ldr lr, [sp], #4
 *   0x08221a28  b.w #0x8309de0
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821e638(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08221a10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08221a10;
L08221a10:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r2;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = r0;
    *(volatile uint32_t *)((_frame + 1012)) = (uint32_t)r0;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0821e638(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 1012));
    r0 = 0x14234848u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = *(volatile uint32_t *)((_frame + 1020));
    return r0;
    return r0;
}
