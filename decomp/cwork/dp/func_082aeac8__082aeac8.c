/*
 * func_082aeac8 — S865 CM4 image, flash 0x082AEAC8, 26 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082aeac8  ldrsb.w r2, [r0]
 *   0x082aeacc  ldrsb.w r3, [r1]
 *   0x082aead0  cmp r2, r3
 *   0x082aead2  bgt #0x82aeade
 *   0x082aead4  ite lt
 *   0x082aead6  mov.w r0, #-1
 *   0x082aeada  movs r0, #0
 *   0x082aeadc  bx lr
 *   0x082aeade  movs r0, #1
 *   0x082aeae0  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_082aeac8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082aeac8;
L082aeac8:
    r2 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r0)));
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r1)));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L082aeade;
L082aead4:
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r0 = 0xFFFFFFFFu;
    }
    if ((fN == fV)) {
        r0 = 0x00000000u;
    }
    return r0;
L082aeade:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
    return r0;
}
