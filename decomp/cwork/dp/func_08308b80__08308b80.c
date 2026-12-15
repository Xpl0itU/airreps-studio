/*
 * func_08308b80 — S865 CM4 image, flash 0x08308B80, 26 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08308b80  cbz r1, #0x8308b96
 *   0x08308b82  cmp r2, #0xff
 *   0x08308b84  ittet hi
 *   0x08308b86  movs r3, #0x8a
 *   0x08308b88  str r3, [r0]
 *   0x08308b8a  strb r2, [r1]
 *   0x08308b8c  mov.w r0, #-1
 *   0x08308b90  it ls
 *   0x08308b92  movs r0, #1
 *   0x08308b94  bx lr
 *   0x08308b96  mov r0, r1
 *   0x08308b98  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_08308b80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08308b80;
L08308b80:
    if (r1 == 0) goto L08308b96;
L08308b82:
    { int64_t _d = (int64_t)(r2) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FFu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = 0x0000008Au;
    }
    if ((fC && !fZ)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r3;
    }
    if ((!fC || fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r2;
    }
    if ((fC && !fZ)) {
        r0 = 0xFFFFFFFFu;
    }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r0 = 0x00000001u;
    }
    return r0;
L08308b96:
    r0 = r1;
    return r0;
    return r0;
}
