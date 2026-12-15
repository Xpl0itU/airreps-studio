/*
 * func_0820e268 — S865 CM4 image, flash 0x0820E268, 38 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0820e268  push {r0, r1, r2, lr}
 *   0x0820e26a  mov.w r3, #-1
 *   0x0820e26e  cmp r1, #1
 *   0x0820e270  str r3, [sp, #4]
 *   0x0820e272  bne #0x820e282
 *   0x0820e274  add r1, sp, #4
 *   0x0820e276  bl #0x8211fb4
 *   0x0820e27a  ldr r0, [sp, #4]
 *   0x0820e27c  add sp, #0xc
 *   0x0820e27e  ldr pc, [sp], #4
 *   0x0820e282  cmp r1, #2
 *   0x0820e284  bne #0x820e27a
 *   0x0820e286  add r1, sp, #4
 *   0x0820e288  bl #0x82166b8
 *   0x0820e28c  b #0x820e27a
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08211fb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082166b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0820e268(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0820e268;
L0820e268:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r2;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0xFFFFFFFFu;
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 1012)) = (uint32_t)r3;
    if (!fZ) goto L0820e282;
L0820e274:
    r1 = (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000004u;
    r0 = ext_08211fb4(r0, r1, r2, r3);
L0820e27a:
    r0 = *(volatile uint32_t *)((_frame + 1012));
    return r0; /* ldr pc, [sp..] */
L0820e282:
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820e27a;
L0820e286:
    r1 = (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000004u;
    r0 = ext_082166b8(r0, r1, r2, r3);
    goto L0820e27a;
    return r0;
}
