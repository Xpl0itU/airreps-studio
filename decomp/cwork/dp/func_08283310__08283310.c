/*
 * func_08283310 — S865 CM4 image, flash 0x08283310, 12 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08283310  push {r3, lr}
 *   0x08283312  bl #0x8282d4c
 *   0x08283316  bl #0x829548c
 *   0x0828331a  pop {r3, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08282d4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829548c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08283310(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08283310;
L08283310:
    *(uint32_t *)(_frame + 1016) = r3;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_08282d4c(r0, r1, r2, r3);
    r0 = ext_0829548c(r0, r1, r2, r3);
    r3 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
