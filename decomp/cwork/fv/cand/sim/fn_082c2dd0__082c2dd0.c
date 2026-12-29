/*
 * fn_082c2dd0 — S865 CM4 image, flash 0x082C2DD0, 42 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082c2dd0  push {r3, r4, r5, lr}
 *   0x082c2dd2  ldr r4, [pc, #0x28]
 *   0x082c2dd4  ldrb r5, [r4, #8]
 *   0x082c2dd6  cmp r5, #2
 *   0x082c2dd8  bne #0x82c2df2
 *   0x082c2dda  movs r2, #1
 *   0x082c2ddc  mov r3, r5
 *   0x082c2dde  mov r1, r2
 *   0x082c2de0  movs r0, #0xff
 *   0x082c2de2  bl #0x829b58a
 *   0x082c2de6  cbz r0, #0x82c2df6
 *   0x082c2de8  movs r3, #3
 *   0x082c2dea  strb r5, [r4, #3]
 *   0x082c2dec  strb r3, [r4, #8]
 *   0x082c2dee  movs r0, #0
 *   0x082c2df0  pop {r3, r4, r5, pc}
 *   0x082c2df2  movs r0, #2
 *   0x082c2df4  b #0x82c2df0
 *   0x082c2df6  movs r0, #1
 *   0x082c2df8  b #0x82c2df0
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0829b58a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082c2dd0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082c2dd0;
L082c2dd0:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x14242EC8u;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c2df2;
L082c2dda:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r5;
    r1 = r2;
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b58a(r0, r1, r2, r3);
    if (r0 == 0) goto L082c2df6;
L082c2de8:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c2df0:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L082c2df2:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c2df0;
L082c2df6:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c2df0;
    return r0;
}
