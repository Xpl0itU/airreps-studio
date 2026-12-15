/*
 * func_083475ec — S865 CM4 image, flash 0x083475EC, 28 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x083475ec  mov r3, r0
 *   0x083475ee  ldr r0, [r0, #4]
 *   0x083475f0  cmp r3, r0
 *   0x083475f2  itttt ne
 *   0x083475f4  ldrd r2, r3, [r0]
 *   0x083475f8  str r3, [r2, #4]
 *   0x083475fa  ldr r2, [r0]
 *   0x083475fc  str r2, [r3]
 *   0x083475fe  ite eq
 *   0x08347600  movs r0, #0
 *   0x08347602  strd r0, r0, [r0]
 *   0x08347606  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_083475ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L083475ec;
L083475ec:
    r3 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
        r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0)) + 4);
    }
    if (!fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint32_t)r3;
    }
    if (!fZ) {
        r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    }
    if (!fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    }
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = 0x00000000u;
    }
    if (!fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = r0;
        *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0)) + 4) = r0;
    }
    return r0;
    return r0;
}
