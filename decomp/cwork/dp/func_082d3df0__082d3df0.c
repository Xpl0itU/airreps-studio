/*
 * func_082d3df0 — S865 CM4 image, flash 0x082D3DF0, 30 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082d3df0  ldr.w r0, [r0, #0x2ac]
 *   0x082d3df4  cbz r0, #0x82d3e0c
 *   0x082d3df6  ldrb.w r3, [r0, #0x31]
 *   0x082d3dfa  cmp r3, #1
 *   0x082d3dfc  bne #0x82d3e0a
 *   0x082d3dfe  ldrb r3, [r0]
 *   0x082d3e00  cmp r3, #3
 *   0x082d3e02  ite eq
 *   0x082d3e04  ldrb r0, [r0, #0xe]
 *   0x082d3e06  ldrb r0, [r0, #0xd]
 *   0x082d3e08  bx lr
 *   0x082d3e0a  movs r0, #0
 *   0x082d3e0c  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_082d3df0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d3df0;
L082d3df0:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 684));
    if (r0 == 0) goto L082d3e0c;
L082d3df6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 49));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d3e0a;
L082d3dfe:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 14));
    }
    if (!fZ) {
        r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 13));
    }
    return r0;
L082d3e0a:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082d3e0c:
    return r0;
    return r0;
}
