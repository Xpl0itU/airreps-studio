/*
 * func_0821477c — S865 CM4 image, flash 0x0821477C, 36 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0821477c  push {r4, lr}
 *   0x0821477e  bl #0x8214650
 *   0x08214782  cbz r0, #0x821479e
 *   0x08214784  ldr r1, [pc, #0x18]
 *   0x08214786  ldr r0, [r0]
 *   0x08214788  bl #0x828cc18
 *   0x0821478c  mov r3, r0
 *   0x0821478e  cbz r0, #0x821479e
 *   0x08214790  pop.w {r4, lr}
 *   0x08214794  ldr r1, [pc, #0xc]
 *   0x08214796  ldr r0, [pc, #0x10]
 *   0x08214798  movs r2, #1
 *   0x0821479a  b.w #0x8309260
 *   0x0821479e  pop {r4, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08214650(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828cc18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0821477c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821477c;
L0821477c:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_08214650(r0, r1, r2, r3);
    if (r0 == 0) goto L0821479e;
L08214784:
    r1 = 0x08310EF9u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = ext_0828cc18(r0, r1, r2, r3);
    r3 = r0;
    if (r0 == 0) goto L0821479e;
L08214790:
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r1 = 0x06077845u;
    r0 = 0x08339484u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L0821479e:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
