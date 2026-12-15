/*
 * func_082750e0 — S865 CM4 image, flash 0x082750E0, 58 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082750e0  push {r3, r4, r5, lr}
 *   0x082750e2  ldr r4, [pc, #0x38]
 *   0x082750e4  movs r5, #0
 *   0x082750e6  strb r5, [r0, #0x19]
 *   0x082750e8  ldr.w r3, [r4, #0x1b4]
 *   0x082750ec  cmp r3, r0
 *   0x082750ee  bne #0x8275118
 *   0x082750f0  ldr r1, [pc, #0x2c]
 *   0x082750f2  ldrh r3, [r3, #0x16]
 *   0x082750f4  ldr r0, [pc, #0x2c]
 *   0x082750f6  movs r2, #1
 *   0x082750f8  bl #0x81fc2e4
 *   0x082750fc  ldr.w r1, [r4, #0x1bc]
 *   0x08275100  str.w r5, [r4, #0x1b4]
 *   0x08275104  cbz r1, #0x8275118
 *   0x08275106  ldr r2, [pc, #0x20]
 *   0x08275108  mov.w r3, #0x270
 *   0x0827510c  subs r1, #0x13
 *   0x0827510e  mov r0, r5
 *   0x08275110  bl #0x82824b0
 *   0x08275114  str.w r5, [r4, #0x1bc]
 *   0x08275118  pop {r3, r4, r5, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082750e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082750e0;
L082750e0:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x14241518u;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 25)) = (uint8_t)r5;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 436));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08275118;
L082750f0:
    r1 = 0x0604C107u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 22));
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 444));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 436)) = (uint32_t)r5;
    if (r1 == 0) goto L08275118;
L08275106:
    r2 = 0x0832C5D9u;
    r3 = 0x00000270u;
    { int64_t _d = (int64_t)(r1) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000013u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r5;
    r0 = ext_082824b0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 444)) = (uint32_t)r5;
L08275118:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
