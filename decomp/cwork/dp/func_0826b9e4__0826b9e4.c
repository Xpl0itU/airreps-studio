/*
 * func_0826b9e4 — S865 CM4 image, flash 0x0826B9E4, 42 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0826b9e4  cmp r0, #2
 *   0x0826b9e6  push {r3, lr}
 *   0x0826b9e8  bne #0x826b9ee
 *   0x0826b9ea  ldr r0, [pc, #0x24]
 *   0x0826b9ec  pop {r3, pc}
 *   0x0826b9ee  cmp r0, #1
 *   0x0826b9f0  beq #0x826ba02
 *   0x0826b9f2  ldr r2, [pc, #0x20]
 *   0x0826b9f4  movw r3, #0x16f
 *   0x0826b9f8  add.w r1, r2, #0x46
 *   0x0826b9fc  movs r0, #0
 *   0x0826b9fe  bl #0x81fc7fc
 *   0x0826ba02  ldr r3, [pc, #0x14]
 *   0x0826ba04  ldrb r3, [r3]
 *   0x0826ba06  cmp r3, #0
 *   0x0826ba08  bne #0x826b9ea
 *   0x0826ba0a  ldr r0, [pc, #0x10]
 *   0x0826ba0c  b #0x826b9ec
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0826b9e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0826b9e4;
L0826b9e4:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(_frame + 1016) = r3;
    *(uint32_t *)(_frame + 1020) = lr_;
    if (!fZ) goto L0826b9ee;
L0826b9ea:
    r0 = 0x1424151Eu;
L0826b9ec:
    r3 = *(uint32_t *)(_frame + 1016);
    return r0;
L0826b9ee:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826ba02;
L0826b9f2:
    r2 = 0x060D3A14u;
    r3 = 0x016Fu;
    r1 = r2 + 0x00000046u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826ba02:
    r3 = 0x14241400u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826b9ea;
L0826ba0a:
    r0 = 0x14241522u;
    goto L0826b9ec;
    return r0;
}
