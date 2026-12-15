/*
 * func_08275274 — S865 CM4 image, flash 0x08275274, 28 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08275274  push {r0, r1, r2, lr}
 *   0x08275276  ldr r3, [pc, #0x18]
 *   0x08275278  strh.w r0, [sp, #6]
 *   0x0827527c  ldr r1, [pc, #0x14]
 *   0x0827527e  ldr.w r0, [r3, #0x170]
 *   0x08275282  add.w r2, sp, #6
 *   0x08275286  bl #0x8281ef2
 *   0x0827528a  add sp, #0xc
 *   0x0827528c  ldr pc, [sp], #4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08275274(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08275274;
L08275274:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r2;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x14241518u;
    *(volatile uint16_t *)((_frame + 1014)) = (uint16_t)r0;
    r1 = 0x08274ED1u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 368));
    r2 = (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000006u;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    return r0; /* ldr pc, [sp..] */
    return r0;
}
