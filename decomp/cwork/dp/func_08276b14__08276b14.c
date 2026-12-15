/*
 * func_08276b14 — S865 CM4 image, flash 0x08276B14, 12 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08276b14  push {r3, lr}
 *   0x08276b16  bl #0x82757dc
 *   0x08276b1a  cbz r0, #0x8276b1e
 *   0x08276b1c  ldrh r0, [r0, #4]
 *   0x08276b1e  pop {r3, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082757dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08276b14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08276b14;
L08276b14:
    *(uint32_t *)(_frame + 1016) = r3;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_082757dc(r0, r1, r2, r3);
    if (r0 == 0) goto L08276b1e;
L08276b1c:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 4));
L08276b1e:
    r3 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
