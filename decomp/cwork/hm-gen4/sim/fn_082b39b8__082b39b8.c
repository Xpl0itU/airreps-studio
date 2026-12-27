/*
 * fn_082b39b8 — S865 CM4 image, flash 0x082B39B8, 908 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082b39b8  add.w fp, r7, #0x190
 *   0x082b39bc  movw r1, #0x2020
 *   0x082b39c0  mov r0, fp
 *   0x082b39c2  bl #0x82d2ac4
 *   0x082b39c6  mov r4, r0
 *   0x082b39c8  cbz r0, #0x82b39f0
 *   0x082b39ca  ldrb.w sl, [r7, #5]
 *   0x082b39ce  cmp.w sl, #1
 *   0x082b39d2  bne #0x82b39e2
 *   0x082b39d4  movs r0, #0x22
 *   0x082b39d6  bl #0x829b5d8
 *   0x082b39da  movs r3, #5
 *   0x082b39dc  strh r0, [r5, #8]
 *   0x082b39de  strb r3, [r5]
 *   0x082b39e0  b #0x82b3902
 *   0x082b39e2  movs r3, #3
 *   0x082b39e4  strb r3, [r5]
 *   0x082b39e6  movs r0, #0x16
 *   0x082b39e8  bl #0x829b5d8
 *   0x082b39ec  strh r0, [r5, #8]
 *   0x082b39ee  b #0x82b3924
 *   0x082b39f0  movw r1, #0x2021
 *   0x082b39f4  mov r0, fp
 *   0x082b39f6  bl #0x82d2ac4
 *   0x082b39fa  mov r4, r0
 *   0x082b39fc  cbz r0, #0x82b3a5a
 *   0x082b39fe  ldrh.w sl, [r0]
 *   0x082b3a02  add sl, r0
 *   0x082b3a04  movs r3, #1
 *   0x082b3a06  ldrb.w r2, [sl, #5]
 *   0x082b3a0a  movs r1, #0xf
 *   0x082b3a0c  mov r0, sb
 *   0x082b3a0e  bl #0x82aeae2
 *   0x082b3a12  cmp r0, #0
 *   0x082b3a14  beq.w #0x82b3cc4
 *   0x082b3a18  ldrb.w r3, [sl, #5]
 *   0x082b3a1c  strb r3, [r6, #2]
 *   0x082b3a1e  movs r3, #0xc
 *   0x082b3a20  strb r3, [r5]
 *   0x082b3a22  b #0x82b39b2
 *   0x082b3a5a  mov r0, r8
 *   0x082b3a5c  add sp, #0x14
 *   0x082b3a5e  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082b3cc4  mov r1, r4
 *   0x082b3cc6  mov r0, fp
 *   0x082b3cc8  bl #0x83090a0
 *   0x082b3ccc  mov.w r8, #1
 *   0x082b3cd0  b #0x82b3a5a
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0829b5d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082aeae2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2ac4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083090a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082b39b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082b39b8;
L082b39b8:
    r11 = r7 + 0x00000190u;
    r1 = 0x2020u;
    r0 = r11;
    r0 = ext_082d2ac4(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082b39f0;
L082b39ca:
    r10 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 5));
    { int64_t _d = (int64_t)(r10) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000001u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b39e2;
L082b39d4:
    r0 = 0x00000022u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5d8(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint16_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    return r0;
L082b39e2:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    r0 = 0x00000016u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5d8(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint16_t)r0;
    return r0;
L082b39f0:
    r1 = 0x2021u;
    r0 = r11;
    r0 = ext_082d2ac4(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082b3a5a;
L082b39fe:
    r10 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r10 = r10 + r0;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 5));
    r1 = 0x0000000Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    r0 = ext_082aeae2(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b3cc4;
L082b3a18:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2)) = (uint8_t)r3;
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    return r0;
L082b3a5a:
    r0 = r8;
    r4 = *(uint32_t *)(_frame + 1044);
    r5 = *(uint32_t *)(_frame + 1048);
    r6 = *(uint32_t *)(_frame + 1052);
    r7 = *(uint32_t *)(_frame + 1056);
    r8 = *(uint32_t *)(_frame + 1060);
    r9 = *(uint32_t *)(_frame + 1064);
    r10 = *(uint32_t *)(_frame + 1068);
    r11 = *(uint32_t *)(_frame + 1072);
    return r0;
L082b3cc4:
    r1 = r4;
    r0 = r11;
    r0 = ext_083090a0(r0, r1, r2, r3);
    r8 = 0x00000001u;
    goto L082b3a5a;
    return r0;
}
