/*
 * func_082b7c30 — S865 CM4 image, flash 0x082B7C30, 28 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082b7c30  push {r4, lr}
 *   0x082b7c32  ldrd r2, r4, [r0, #0x1c]
 *   0x082b7c36  ldrb r3, [r0, #9]
 *   0x082b7c38  subs r1, r2, r1
 *   0x082b7c3a  ldrb r2, [r0]
 *   0x082b7c3c  ldr r0, [r0, #0x24]
 *   0x082b7c3e  subs r3, #1
 *   0x082b7c40  mla r3, r4, r3, r1
 *   0x082b7c44  subs r2, #1
 *   0x082b7c46  mla r0, r0, r2, r3
 *   0x082b7c4a  pop {r4, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_082b7c30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082b7c30;
L082b7c30:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 28));
    r4 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0 + 28)) + 4);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 9));
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 36));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r4 * r3 + r1;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = r0 * r2 + r3;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
