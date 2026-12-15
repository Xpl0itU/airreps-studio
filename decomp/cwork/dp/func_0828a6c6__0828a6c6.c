/*
 * func_0828a6c6 — S865 CM4 image, flash 0x0828A6C6, 22 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0828a6c6  ldrh r4, [r7, #8]
 *   0x0828a6c8  cmp r4, #0
 *   0x0828a6ca  beq.w #0x828a436
 *   0x0828a6ce  ldr r3, [r7, #0xc]
 *   0x0828a6d0  ldr r0, [pc, #0x74]
 *   0x0828a6d2  str r5, [sp, #0x44]
 *   0x0828a6d4  str r3, [sp, #0x48]
 *   0x0828a6d6  add r2, sp, #0x44
 *   0x0828a6d8  movs r1, #0
 *   0x0828a6da  b #0x828a430
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_0828a6c6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828a6c6;
L0828a6c6:
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) return r0;
L0828a6ce:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 12));
    r0 = 0x3000001Bu;
    *(volatile uint32_t *)((_frame + 1092)) = (uint32_t)r5;
    *(volatile uint32_t *)((_frame + 1096)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 1024) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
    return r0;
}
