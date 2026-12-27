/*
 * fn_0824e0dc — S865 CM4 image, flash 0x0824E0DC, 402 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0824e0dc  push.w {r0, r1, r2, r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x0824e0e0  bl #0x81fdb00
 *   0x0824e0e4  mov sl, r0
 *   0x0824e0e6  bl #0x8221600
 *   0x0824e0ea  ldr r4, [pc, #0x184]
 *   0x0824e0ec  ldrb.w sb, [r0]
 *   0x0824e0f0  ldrb r3, [r4, #1]
 *   0x0824e0f2  ldrb r5, [r4]
 *   0x0824e0f4  mov r7, r0
 *   0x0824e0f6  add r5, r3
 *   0x0824e0f8  bl #0x824e0b4
 *   0x0824e0fc  ldrb r3, [r7, #8]
 *   0x0824e0fe  cmp r3, #1
 *   0x0824e100  uxtb r5, r5
 *   0x0824e102  mov r6, r0
 *   0x0824e104  bne #0x824e1d4
 *   0x0824e106  ldrb r3, [r7, #0x10]
 *   0x0824e108  cmp r3, #1
 *   0x0824e10a  bne #0x824e1d4
 *   0x0824e10c  ldrb.w r8, [r7, #0x18]
 *   0x0824e110  add.w r1, r8, #-1
 *   0x0824e114  rsbs.w r8, r1, #0
 *   0x0824e118  adc.w r8, r8, r1
 *   0x0824e11c  strd sb, r6, [sp]
 *   0x0824e120  ldr r1, [pc, #0x150]
 *   0x0824e122  ldr r0, [pc, #0x154]
 *   0x0824e124  mov r3, r5
 *   0x0824e126  movs r2, #3
 *   0x0824e128  bl #0x830a300
 *   0x0824e12c  cmp r6, #3
 *   0x0824e12e  beq #0x824e13c
 *   0x0824e130  cmp sb, r5
 *   0x0824e132  bhi #0x824e13c
 *   0x0824e134  bne #0x824e1f4
 *   0x0824e136  cmp.w sb, #2
 *   0x0824e13a  bne #0x824e1ee
 *   0x0824e13c  ldr r0, [pc, #0x130]
 *   0x0824e13e  movs r2, #0x1a
 *   0x0824e140  movs r1, #0
 *   0x0824e142  bl #0x82665c0
 *   0x0824e146  add.w fp, r7, #1
 *   0x0824e14a  movs r5, #0
 *   0x0824e14c  cmp.w sb, #0
 *   0x0824e150  beq #0x824e1ea
 *   0x0824e152  ldrb.w r6, [fp, #7]
 *   0x0824e156  cmp r6, #1
 *   0x0824e158  beq #0x824e1da
 *   0x0824e15a  cmp r6, #0
 *   0x0824e15c  bne #0x824e1de
 *   0x0824e15e  strb r6, [r4, #0xa]
 *   0x0824e160  movs r5, #1
 *   0x0824e162  ldrb.w r3, [fp, #7]
 *   0x0824e166  strb r3, [r4, #2]
 *   0x0824e168  ldrb r3, [r7, #1]
 *   0x0824e16a  ldr r0, [pc, #0x110]
 *   0x0824e16c  strb r3, [r4, #3]
 *   0x0824e16e  movs r2, #6
 *   0x0824e170  add.w r1, fp, #1
 *   0x0824e174  bl #0x8309de0
 *   0x0824e178  cmp.w sb, #1
 *   0x0824e17c  ble #0x824e1bc
 *   0x0824e17e  ldrb.w r3, [fp, #0xf]
 *   0x0824e182  cmp r3, #1
 *   0x0824e184  add.w r1, fp, #8
 *   0x0824e188  beq #0x824e1e2
 *   0x0824e18a  cbnz r3, #0x824e192
 *   0x0824e18c  adds r5, #1
 *   0x0824e18e  uxtb r5, r5
 *   0x0824e190  strb r3, [r4, #0x16]
 *   0x0824e192  ldrb r3, [r1, #7]
 *   0x0824e194  strb r3, [r4, #0xe]
 *   0x0824e196  ldrb.w r3, [fp, #8]
 *   0x0824e19a  ldr r0, [pc, #0xe4]
 *   0x0824e19c  strb r3, [r4, #0xf]
 *   0x0824e19e  movs r2, #6
 *   0x0824e1a0  adds r1, #1
 *   0x0824e1a2  bl #0x8309de0
 *   0x0824e1a6  cmp.w sb, #2
 *   0x0824e1aa  ble #0x824e1bc
 *   0x0824e1ac  ldr r1, [pc, #0xd4]
 *   0x0824e1ae  ldr r0, [pc, #0xc8]
 *   0x0824e1b0  str.w sb, [sp]
 *   0x0824e1b4  mov r3, sl
 *   0x0824e1b6  movs r2, #2
 *   0x0824e1b8  bl #0x8309e10
 *   0x0824e1bc  strb r6, [r4]
 *   0x0824e1be  strb r5, [r4, #1]
 *   0x0824e1c0  cmp.w r8, #0
 *   0x0824e1c4  beq #0x824e1ca
 *   0x0824e1c6  movs r3, #3
 *   0x0824e1c8  strb r3, [r4]
 *   0x0824e1ca  add sp, #0xc
 *   0x0824e1cc  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x0824e1d0  b.w #0x824dc94
 *   0x0824e1d4  mov.w r8, #0
 *   0x0824e1d8  b #0x824e11c
 *   0x0824e1da  strb r5, [r4, #0xa]
 *   0x0824e1dc  b #0x824e162
 *   0x0824e1de  mov r6, r5
 *   0x0824e1e0  b #0x824e162
 *   0x0824e1e2  adds r6, #1
 *   0x0824e1e4  uxtb r6, r6
 *   0x0824e1e6  movs r3, #0
 *   0x0824e1e8  b #0x824e190
 *   0x0824e1ea  mov r6, r5
 *   0x0824e1ec  b #0x824e1bc
 *   0x0824e1ee  cmp.w sb, #1
 *   0x0824e1f2  beq #0x824e1fe
 *   0x0824e1f4  cmp sb, r5
 *   0x0824e1f6  bhs #0x824e1c0
 *   0x0824e1f8  cmp.w sb, #0
 *   0x0824e1fc  beq #0x824e1c0
 *   0x0824e1fe  ldrb r2, [r7, #8]
 *   0x0824e200  ldrb r3, [r4, #2]
 *   0x0824e202  cmp r2, r3
 *   0x0824e204  add.w r5, r7, #2
 *   0x0824e208  bne #0x824e22a
 *   0x0824e20a  ldr r1, [pc, #0x70]
 *   0x0824e20c  movs r2, #6
 *   0x0824e20e  mov r0, r5
 *   0x0824e210  bl #0x83056a8
 *   0x0824e214  cbnz r0, #0x824e22a
 *   0x0824e216  ldrh r3, [r4, #4]
 *   0x0824e218  str r3, [sp]
 *   0x0824e21a  ldr r1, [pc, #0x6c]
 *   0x0824e21c  ldr.w r3, [r4, #6]
 *   0x0824e220  ldr r0, [pc, #0x54]
 *   0x0824e222  movs r2, #2
 *   0x0824e224  bl #0x8309e10
 *   0x0824e228  b #0x824e1c0
 *   0x0824e22a  ldr r1, [pc, #0x60]
 *   0x0824e22c  movs r2, #0xc
 *   0x0824e22e  adds r0, r1, r2
 *   0x0824e230  bl #0x8309de0
 *   0x0824e234  ldrb r3, [r7, #1]
 *   0x0824e236  strb r3, [r4, #3]
 *   0x0824e238  ldr r0, [pc, #0x40]
 *   0x0824e23a  ldrb r3, [r7, #8]
 *   0x0824e23c  strb r3, [r4, #2]
 *   0x0824e23e  movs r2, #6
 *   0x0824e240  mov r1, r5
 *   0x0824e242  bl #0x8309de0
 *   0x0824e246  ldrb r3, [r4, #2]
 *   0x0824e248  cbz r3, #0x824e264
 *   0x0824e24a  subs r2, r3, #1
 *   0x0824e24c  rsbs r3, r2, #0
 *   0x0824e24e  adcs r3, r2
 *   0x0824e250  movs r2, #0
 *   0x0824e252  ldrb r1, [r4, #0xe]
 *   0x0824e254  cbz r1, #0x824e268
 *   0x0824e256  cmp r1, #1
 *   0x0824e258  bne #0x824e25e
 *   0x0824e25a  adds r3, #1
 *   0x0824e25c  uxtb r3, r3
 *   0x0824e25e  strb r3, [r4]
 *   0x0824e260  strb r2, [r4, #1]
 *   0x0824e262  b #0x824e1c0
 *   0x0824e264  movs r2, #1
 *   0x0824e266  b #0x824e252
 *   0x0824e268  adds r2, #1
 *   0x0824e26a  uxtb r2, r2
 *   0x0824e26c  b #0x824e25e
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221600(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824e0b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0824e0dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0824e0dc;
L0824e0dc:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_081fdb00(r0, r1, r2, r3);
    r10 = r0;
    r0 = ext_08221600(r0, r1, r2, r3);
    r4 = 0x1423AF82u;
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r7 = r0;
    r5 = r5 + r3;
    r0 = ext_0824e0b4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 & 0xFFu;
    r6 = r0;
    if (!fZ) goto L0824e1d4;
L0824e106:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 16));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e1d4;
L0824e10c:
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 24));
    r1 = r8 + 0xFFFFFFFFu;
    { int64_t _d = (int64_t)(0x00000000u) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r1)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = _res;
    { uint64_t _s = (uint64_t)(r8) + (r1) + fC;
      _res = (uint32_t)_s; }
    r8 = _res;
L0824e11c:
    *(volatile uint32_t *)((_frame + 976)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r6;
    r1 = 0x060A8F2Fu;
    r0 = 0x08339008u;
    r3 = r5;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e13c;
L0824e130:
    { int64_t _d = (int64_t)(r9) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r5)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0824e13c;
L0824e134:
    if (!fZ) goto L0824e1f4;
L0824e136:
    { int64_t _d = (int64_t)(r9) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000002u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e1ee;
L0824e13c:
    r0 = 0x1423AF82u;
    r2 = 0x0000001Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082665c0(r0, r1, r2, r3);
    r11 = r7 + 0x00000001u;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e1ea;
L0824e152:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 7));
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e1da;
L0824e15a:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e1de;
L0824e15e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10)) = (uint8_t)r6;
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0824e162:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r0 = 0x1423AF86u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r11 + 0x00000001u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r9) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000001u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L0824e1bc;
L0824e17e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 15));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r11 + 0x00000008u;
    if (fZ) goto L0824e1e2;
L0824e18a:
    if (r3 != 0) goto L0824e192;
L0824e18c:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = r5 & 0xFFu;
L0824e190:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 22)) = (uint8_t)r3;
L0824e192:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 8));
    r0 = 0x1423AF92u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 15)) = (uint8_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r9) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000002u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L0824e1bc;
L0824e1ac:
    r1 = 0x060A8F95u;
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r9;
    r3 = r10;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
L0824e1bc:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r5;
L0824e1c0:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e1ca;
L0824e1c6:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
L0824e1ca:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L0824e1d4:
    r8 = 0x00000000u;
    goto L0824e11c;
L0824e1da:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10)) = (uint8_t)r5;
    goto L0824e162;
L0824e1de:
    r6 = r5;
    goto L0824e162;
L0824e1e2:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r6 = r6 & 0xFFu;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824e190;
L0824e1ea:
    r6 = r5;
    goto L0824e1bc;
L0824e1ee:
    { int64_t _d = (int64_t)(r9) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000001u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e1fe;
L0824e1f4:
    { int64_t _d = (int64_t)(r9) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r5)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0824e1c0;
L0824e1f8:
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e1c0;
L0824e1fe:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r7 + 0x00000002u;
    if (!fZ) goto L0824e22a;
L0824e20a:
    r1 = 0x1423AF86u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_083056a8(r0, r1, r2, r3);
    if (r0 != 0) goto L0824e22a;
L0824e216:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r1 = 0x060A8FE9u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r0 = 0x08339008u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L0824e1c0;
L0824e22a:
    r1 = 0x1423AF84u;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r3;
    r0 = 0x1423AF86u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    if (r3 == 0) goto L0824e264;
L0824e24a:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r3) + (r2) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0824e252:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    if (r1 == 0) goto L0824e268;
L0824e256:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e25e;
L0824e25a:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
L0824e25e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r2;
    goto L0824e1c0;
L0824e264:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824e252;
L0824e268:
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 & 0xFFu;
    goto L0824e25e;
    return r0;
}
