/*
 * func_08274edc — S865 CM4 image, flash 0x08274EDC, 14 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08274edc  ldrh r2, [r0, #0x14]
 *   0x08274ede  ldrh r3, [r1]
 *   0x08274ee0  tst r2, r3
 *   0x08274ee2  ite ne
 *   0x08274ee4  movs r0, #1
 *   0x08274ee6  movs r0, #0
 *   0x08274ee8  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_08274edc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08274edc;
L08274edc:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1));
    _res = (r2 & r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000001u;
    }
    if (fZ) {
        r0 = 0x00000000u;
    }
    return r0;
    return r0;
}
