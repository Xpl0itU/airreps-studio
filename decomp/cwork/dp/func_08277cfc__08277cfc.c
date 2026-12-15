/*
 * func_08277cfc — S865 CM4 image, flash 0x08277CFC, 46 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08277cfc  push {r0, r1, r2, r3, r4, lr}
 *   0x08277cfe  movs r2, #4
 *   0x08277d00  movs r3, #0
 *   0x08277d02  str r3, [sp, #8]
 *   0x08277d04  add.w r1, sp, r2
 *   0x08277d08  str r0, [sp, #4]
 *   0x08277d0a  strb.w r3, [sp, #0xc]
 *   0x08277d0e  add.w r0, sp, #9
 *   0x08277d12  movs r3, #3
 *   0x08277d14  strb.w r3, [sp, #8]
 *   0x08277d18  bl #0x8283798
 *   0x08277d1c  movs r1, #5
 *   0x08277d1e  add r0, sp, #8
 *   0x08277d20  bl #0x8277c78
 *   0x08277d24  add sp, #0x14
 *   0x08277d26  ldr pc, [sp], #4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08277c78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08277cfc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08277cfc;
L08277cfc:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r3;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + r2;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r0;
    *(volatile uint8_t *)((_frame + 1012)) = (uint8_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000009u;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 1008)) = (uint8_t)r3;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = 0x00000005u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000008u;
    r0 = ext_08277c78(r0, r1, r2, r3);
    return r0; /* ldr pc, [sp..] */
    return r0;
}
