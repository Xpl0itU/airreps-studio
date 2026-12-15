/*
 * func_08295434 — S865 CM4 image, flash 0x08295434, 28 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08295434  push {r3, lr}
 *   0x08295436  bl #0x82953fc
 *   0x0829543a  cbnz r0, #0x829544c
 *   0x0829543c  ldr r3, [pc, #0x10]
 *   0x0829543e  ldrb r3, [r3, #8]
 *   0x08295440  tst.w r3, #0xbf
 *   0x08295444  ite eq
 *   0x08295446  movs r0, #1
 *   0x08295448  movs r0, #0
 *   0x0829544a  pop {r3, pc}
 *   0x0829544c  movs r0, #0
 *   0x0829544e  b #0x829544a
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082953fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08295434(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08295434;
L08295434:
    *(uint32_t *)(_frame + 1016) = r3;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_082953fc(r0, r1, r2, r3);
    if (r0 != 0) goto L0829544c;
L0829543c:
    r3 = 0x1424193Cu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    _res = (r3 & 0x000000BFu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = 0x00000001u;
    }
    if (!fZ) {
        r0 = 0x00000000u;
    }
L0829544a:
    r3 = *(uint32_t *)(_frame + 1016);
    return r0;
L0829544c:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829544a;
    return r0;
}
