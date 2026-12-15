/*
 * func_08219dd4 — S865 CM4 image, flash 0x08219DD4, 36 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08219dd4  push {r3, lr}
 *   0x08219dd6  ldr r1, [pc, #0x20]
 *   0x08219dd8  movs r0, #0
 *   0x08219dda  bl #0x82174a8
 *   0x08219dde  cbnz r0, #0x8219de4
 *   0x08219de0  movs r0, #0
 *   0x08219de2  pop {r3, pc}
 *   0x08219de4  bl #0x8218d80
 *   0x08219de8  cmp r0, #0x44
 *   0x08219dea  beq #0x8219df4
 *   0x08219dec  cmp r0, #0x46
 *   0x08219dee  bne #0x8219de0
 *   0x08219df0  movs r0, #2
 *   0x08219df2  b #0x8219de2
 *   0x08219df4  movs r0, #1
 *   0x08219df6  b #0x8219de2
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082174a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08218d80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08219dd4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08219dd4;
L08219dd4:
    *(uint32_t *)(_frame + 1016) = r3;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0xF8150008u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082174a8(r0, r1, r2, r3);
    if (r0 != 0) goto L08219de4;
L08219de0:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08219de2:
    r3 = *(uint32_t *)(_frame + 1016);
    return r0;
L08219de4:
    r0 = ext_08218d80(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000044u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000044u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08219df4;
L08219dec:
    { int64_t _d = (int64_t)(r0) - (0x00000046u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000046u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08219de0;
L08219df0:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08219de2;
L08219df4:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08219de2;
    return r0;
}
