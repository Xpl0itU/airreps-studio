/*
 * func_0827c5ae — S865 CM4 image, flash 0x0827C5AE, 14 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0827c5ae  adds r0, #4
 *   0x0827c5b0  ldr r0, [r0]
 *   0x0827c5b2  cbz r0, #0x827c5ba
 *   0x0827c5b4  ldrh r3, [r0, #0x16]
 *   0x0827c5b6  cmp r3, r1
 *   0x0827c5b8  bne #0x827c5b0
 *   0x0827c5ba  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_0827c5ae(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827c5ae;
L0827c5ae:
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L0827c5b0:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    if (r0 == 0) goto L0827c5ba;
L0827c5b4:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 22));
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827c5b0;
L0827c5ba:
    return r0;
    return r0;
}
