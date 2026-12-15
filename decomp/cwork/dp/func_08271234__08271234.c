/*
 * func_08271234 — S865 CM4 image, flash 0x08271234, 58 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08271234  push {r4, lr}
 *   0x08271236  cbnz r0, #0x827125a
 *   0x08271238  ldr r4, [pc, #0x34]
 *   0x0827123a  ldr r1, [pc, #0x38]
 *   0x0827123c  ldrb.w r3, [r4, #0x15f]
 *   0x08271240  ldr r0, [pc, #0x34]
 *   0x08271242  movs r2, #1
 *   0x08271244  bl #0x81fc2e4
 *   0x08271248  ldrb.w r3, [r4, #0x15f]
 *   0x0827124c  cbnz r3, #0x827126c
 *   0x0827124e  movs r3, #1
 *   0x08271250  strb.w r3, [r4, #0x15f]
 *   0x08271254  bl #0x82972c0
 *   0x08271258  b #0x827126c
 *   0x0827125a  movs r0, #1
 *   0x0827125c  bl #0x82829f0
 *   0x08271260  cmp r0, #1
 *   0x08271262  bls #0x827126c
 *   0x08271264  ldr r3, [pc, #8]
 *   0x08271266  ldr r3, [r3, #0x30]
 *   0x08271268  cmp r3, #0
 *   0x0827126a  bne #0x8271238
 *   0x0827126c  pop {r4, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082829f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082972c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08271234(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08271234;
L08271234:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    if (r0 != 0) goto L0827125a;
L08271238:
    r4 = 0x14241518u;
    r1 = 0x0604AD4Au;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 351));
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 351));
    if (r3 != 0) goto L0827126c;
L0827124e:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 351)) = (uint8_t)r3;
    r0 = ext_082972c0(r0, r1, r2, r3);
    goto L0827126c;
L0827125a:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082829f0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0827126c;
L08271264:
    r3 = 0x14241518u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 48));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08271238;
L0827126c:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
