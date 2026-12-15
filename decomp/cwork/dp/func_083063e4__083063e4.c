/*
 * func_083063e4 — S865 CM4 image, flash 0x083063E4, 26 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x083063e4  uxtb r1, r1
 *   0x083063e6  mov r3, r0
 *   0x083063e8  ldrb r2, [r0], #1
 *   0x083063ec  cbz r2, #0x83063f6
 *   0x083063ee  cmp r2, r1
 *   0x083063f0  bne #0x83063e6
 *   0x083063f2  mov r0, r3
 *   0x083063f4  bx lr
 *   0x083063f6  cmp r1, #0
 *   0x083063f8  it ne
 *   0x083063fa  movs r3, #0
 *   0x083063fc  b #0x83063f2
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_083063e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L083063e4;
L083063e4:
    r1 = r1 & 0xFFu;
L083063e6:
    r3 = r0;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r0 += 1;
    if (r2 == 0) goto L083063f6;
L083063ee:
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083063e6;
L083063f2:
    r0 = r3;
    return r0;
L083063f6:
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000000u;
    }
    goto L083063f2;
    return r0;
}
