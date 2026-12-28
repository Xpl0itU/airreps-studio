/*
 * func_082eca14 — S865 CM4 image, flash 0x082ECA14, 670 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082eca14  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082eca18  vpush {d8}
 *   0x082eca1c  vmov s16, r2
 *   0x082eca20  ldr r2, [pc, #0x290]
 *   0x082eca22  sub.w sp, sp, #0x2fc
 *   0x082eca26  ldr r2, [r2]
 *   0x082eca28  mov fp, r0
 *   0x082eca2a  ldrd r4, r7, [sp, #0x338]
 *   0x082eca2e  str r2, [sp, #0x54]
 *   0x082eca30  ldr r2, [sp, #0x348]
 *   0x082eca32  str r1, [sp, #0x2c]
 *   0x082eca34  ldr r2, [r2]
 *   0x082eca36  str r2, [sp, #0x48]
 *   0x082eca38  vmov r2, s16
 *   0x082eca3c  sub.w r8, r2, r1
 *   0x082eca40  ldr r2, [sp, #0x34c]
 *   0x082eca42  cmp r2, #0
 *   0x082eca44  bne.w #0x82ecc2e
 *   0x082eca48  mul sb, r8, r7
 *   0x082eca4c  ldr r2, [sp, #0x48]
 *   0x082eca4e  cmp.w r2, sb, lsl #1
 *   0x082eca52  ble.w #0x82ecc34
 *   0x082eca56  ldr r2, [sp, #0x344]
 *   0x082eca58  cmp sb, r2
 *   0x082eca5a  ite ge
 *   0x082eca5c  mov.w sb, #0
 *   0x082eca60  mov.w sb, #1
 *   0x082eca64  ldr.w r2, [fp, #8]
 *   0x082eca68  str r2, [sp, #0x28]
 *   0x082eca6a  movs r2, #0
 *   0x082eca6c  mov r5, r2
 *   0x082eca6e  mov r6, r2
 *   0x082eca70  ldr r1, [sp, #0x328]
 *   0x082eca72  ldr r0, [sp, #0x2c]
 *   0x082eca74  add.w sl, r1, r2, lsl #1
 *   0x082eca78  ldr r1, [sp, #0x32c]
 *   0x082eca7a  add.w lr, r1, r2, lsl #1
 *   0x082eca7e  cmp r3, r0
 *   0x082eca80  bgt.w #0x82ecc3a
 *   0x082eca84  ldr r1, [sp, #0x28]
 *   0x082eca86  adds r6, #1
 *   0x082eca88  cmp r7, r6
 *   0x082eca8a  add r2, r1
 *   0x082eca8c  bgt #0x82eca70
 *   0x082eca8e  asrs r3, r5, #0xe
 *   0x082eca90  cmp r3, #0xc8
 *   0x082eca92  it ge
 *   0x082eca94  movs r3, #0xc8
 *   0x082eca96  ldr r0, [r4, #0x1c]
 *   0x082eca98  ldr r5, [r4, #0x14]
 *   0x082eca9a  str r3, [sp, #0x28]
 *   0x082eca9c  bl #0x82eb394
 *   0x082ecaa0  ldr r2, [sp, #0x330]
 *   0x082ecaa2  subs r3, r5, r0
 *   0x082ecaa4  str r3, [sp, #0x34]
 *   0x082ecaa6  adds r3, #3
 *   0x082ecaa8  cmp r3, r2
 *   0x082ecaaa  itt hi
 *   0x082ecaac  mov.w sb, #0
 *   0x082ecab0  str.w sb, [sp, #0x34c]
 *   0x082ecab4  cmp.w r8, #0xa
 *   0x082ecab8  ble.w #0x82ecc50
 *   0x082ecabc  ldr r3, [sp, #0x344]
 *   0x082ecabe  lsls r3, r3, #7
 *   0x082ecac0  cmp.w r3, #0x4000
 *   0x082ecac4  it ge
 *   0x082ecac6  mov.w r3, #0x4000
 *   0x082ecaca  sxth r3, r3
 *   0x082ecacc  mov r8, fp
 *   0x082ecace  mov.w r2, #0x150
 *   0x082ecad2  mov r1, r4
 *   0x082ecad4  add r0, sp, #0x58
 *   0x082ecad6  str r3, [sp, #0x30]
 *   0x082ecad8  bl #0x8309de0
 *   0x082ecadc  ldr r3, [r4, #0x18]
 *   0x082ecade  str r3, [sp, #0x38]
 *   0x082ecae0  ldr r3, [pc, #0x1d0]
 *   0x082ecae2  ldr r5, [r3]
 *   0x082ecae4  and r2, r5, #1
 *   0x082ecae8  add r5, r2
 *   0x082ecaea  ldr r2, [r8, #8]!
 *   0x082ecaee  and r1, r5, #1
 *   0x082ecaf2  muls r2, r7, r2
 *   0x082ecaf4  add.w r6, r5, r2, lsl #1
 *   0x082ecaf8  add r6, r1
 *   0x082ecafa  add.w r1, r6, r2, lsl #1
 *   0x082ecafe  str r1, [r3]
 *   0x082ecb00  mov r0, r5
 *   0x082ecb02  ldr r1, [sp, #0x32c]
 *   0x082ecb04  bl #0x82ec7dc
 *   0x082ecb08  movs r3, #0x54
 *   0x082ecb0a  ldr r2, [sp, #0x340]
 *   0x082ecb0c  muls r3, r2, r3
 *   0x082ecb0e  str r3, [sp, #0x4c]
 *   0x082ecb10  ldr r3, [sp, #0x34c]
 *   0x082ecb12  orrs.w r3, r3, sb
 *   0x082ecb16  str r3, [sp, #0x3c]
 *   0x082ecb18  beq #0x82ecb52
 *   0x082ecb1a  ldr r3, [sp, #0x30]
 *   0x082ecb1c  strd r7, r2, [sp, #0x18]
 *   0x082ecb20  str r3, [sp, #0x24]
 *   0x082ecb22  movs r3, #1
 *   0x082ecb24  ldr r2, [sp, #0x4c]
 *   0x082ecb26  str r3, [sp, #0x20]
 *   0x082ecb28  ldr r3, [pc, #0x18c]
 *   0x082ecb2a  mov r0, r8
 *   0x082ecb2c  add r3, r2
 *   0x082ecb2e  str r3, [sp, #0xc]
 *   0x082ecb30  ldr r3, [sp, #0x34]
 *   0x082ecb32  vmov r2, s16
 *   0x082ecb36  str r3, [sp, #8]
 *   0x082ecb38  ldr r3, [sp, #0x330]
 *   0x082ecb3a  strd r6, r4, [sp, #0x10]
 *   0x082ecb3e  strd r5, r3, [sp]
 *   0x082ecb42  ldr r1, [sp, #0x2c]
 *   0x082ecb44  ldr r3, [sp, #0x328]
 *   0x082ecb46  bl #0x82ec7f4
 *   0x082ecb4a  str r0, [sp, #0x3c]
 *   0x082ecb4c  cmp.w sb, #0
 *   0x082ecb50  bne #0x82ecc08
 *   0x082ecb52  mov r0, r4
 *   0x082ecb54  bl #0x82eb3e4
 *   0x082ecb58  mov.w r2, #0x150
 *   0x082ecb5c  mov r1, r4
 *   0x082ecb5e  str r0, [sp, #0x50]
 *   0x082ecb60  add r0, sp, #0x1a8
 *   0x082ecb62  bl #0x8309de0
 *   0x082ecb66  ldr r3, [r4]
 *   0x082ecb68  ldr r2, [sp, #0x38]
 *   0x082ecb6a  str r3, [sp, #0x44]
 *   0x082ecb6c  ldr r3, [r4, #0x18]
 *   0x082ecb6e  str r3, [sp, #0x40]
 *   0x082ecb70  ldr r3, [sp, #0x44]
 *   0x082ecb72  add r3, r2
 *   0x082ecb74  vmov s17, r3
 *   0x082ecb78  ldr r3, [sp, #0x40]
 *   0x082ecb7a  vmov r1, s17
 *   0x082ecb7e  sub.w sl, r3, r2
 *   0x082ecb82  ldr r3, [pc, #0x130]
 *   0x082ecb84  ldr.w sb, [r3]
 *   0x082ecb88  add.w r2, sb, sl
 *   0x082ecb8c  str r2, [r3]
 *   0x082ecb8e  mov r0, sb
 *   0x082ecb90  mov r2, sl
 *   0x082ecb92  bl #0x8309de0
 *   0x082ecb96  ldr r3, [sp, #0x38]
 *   0x082ecb98  mov.w r2, #0x150
 *   0x082ecb9c  add r1, sp, #0x58
 *   0x082ecb9e  mov r0, r4
 *   0x082ecba0  str r3, [sp, #0x70]
 *   0x082ecba2  bl #0x8309de0
 *   0x082ecba6  ldr r3, [sp, #0x30]
 *   0x082ecba8  ldr r2, [sp, #0x4c]
 *   0x082ecbaa  str r3, [sp, #0x24]
 *   0x082ecbac  movs r3, #0
 *   0x082ecbae  str r3, [sp, #0x20]
 *   0x082ecbb0  ldr r3, [sp, #0x340]
 *   0x082ecbb2  mov r0, r8
 *   0x082ecbb4  strd r7, r3, [sp, #0x18]
 *   0x082ecbb8  ldr r3, [sp, #0x334]
 *   0x082ecbba  ldr r1, [sp, #0x2c]
 *   0x082ecbbc  str r3, [sp, #0x10]
 *   0x082ecbbe  ldr r3, [pc, #0xfc]
 *   0x082ecbc0  str r4, [sp, #0x14]
 *   0x082ecbc2  add r3, r2
 *   0x082ecbc4  str r3, [sp, #0xc]
 *   0x082ecbc6  ldr r3, [sp, #0x34]
 *   0x082ecbc8  vmov r2, s16
 *   0x082ecbcc  str r3, [sp, #8]
 *   0x082ecbce  ldr r3, [sp, #0x330]
 *   0x082ecbd0  str r3, [sp, #4]
 *   0x082ecbd2  ldr r3, [sp, #0x32c]
 *   0x082ecbd4  str r3, [sp]
 *   0x082ecbd6  ldr r3, [sp, #0x328]
 *   0x082ecbd8  bl #0x82ec7f4
 *   0x082ecbdc  ldr r3, [sp, #0x34c]
 *   0x082ecbde  cmp r3, #0
 *   0x082ecbe0  beq #0x82ecc76
 *   0x082ecbe2  ldr r3, [sp, #0x3c]
 *   0x082ecbe4  cmp r0, r3
 *   0x082ecbe6  ble #0x82ecc56
 *   0x082ecbe8  ldr r3, [sp, #0x44]
 *   0x082ecbea  mov.w r2, #0x150
 *   0x082ecbee  str r3, [sp, #0x1a8]
 *   0x082ecbf0  ldr r3, [sp, #0x40]
 *   0x082ecbf2  add r1, sp, #0x1a8
 *   0x082ecbf4  mov r0, r4
 *   0x082ecbf6  str r3, [sp, #0x1c0]
 *   0x082ecbf8  bl #0x8309de0
 *   0x082ecbfc  mov r2, sl
 *   0x082ecbfe  mov r1, sb
 *   0x082ecc00  vmov r0, s17
 *   0x082ecc04  bl #0x8309de0
 *   0x082ecc08  ldr.w r2, [fp, #8]
 *   0x082ecc0c  mov r1, r5
 *   0x082ecc0e  muls r2, r7, r2
 *   0x082ecc10  ldr r0, [sp, #0x32c]
 *   0x082ecc12  bl #0x82ec7dc
 *   0x082ecc16  ldr.w r2, [fp, #8]
 *   0x082ecc1a  mov r1, r6
 *   0x082ecc1c  muls r2, r7, r2
 *   0x082ecc1e  ldr r0, [sp, #0x334]
 *   0x082ecc20  bl #0x82ec7dc
 *   0x082ecc24  ldr r3, [sp, #0x348]
 *   0x082ecc26  mov r2, r3
 *   0x082ecc28  ldr r3, [sp, #0x28]
 *   0x082ecc2a  str r3, [r2]
 *   0x082ecc2c  b #0x82ecca0
 *   0x082ecc2e  mov.w sb, #0
 *   0x082ecc32  b #0x82eca64
 *   0x082ecc34  ldr.w sb, [sp, #0x34c]
 *   0x082ecc38  b #0x82eca64
 *   0x082ecc3a  ldrsh.w r1, [lr, r0, lsl #1]
 *   0x082ecc3e  ldrsh.w ip, [sl, r0, lsl #1]
 *   0x082ecc42  asrs r1, r1, #3
 *   0x082ecc44  rsb r1, r1, ip, asr #3
 *   0x082ecc48  mla r5, r1, r1, r5
 *   0x082ecc4c  adds r0, #1
 *   0x082ecc4e  b #0x82eca7e
 *   0x082ecc50  mov.w r3, #0x4000
 *   0x082ecc54  b #0x82ecacc
 *   0x082ecc56  bne #0x82ecc76
 *   0x082ecc58  mov r0, r4
 *   0x082ecc5a  bl #0x82eb3e4
 *   0x082ecc5e  ldr r3, [sp, #0x350]
 *   0x082ecc60  ldr r2, [sp, #0x330]
 *   0x082ecc62  muls r2, r3, r2
 *   0x082ecc64  ldr r3, [sp, #0x48]
 *   0x082ecc66  muls r3, r2, r3
 *   0x082ecc68  lsls r2, r7, #9
 *   0x082ecc6a  udiv r3, r3, r2
 *   0x082ecc6e  add r0, r3
 *   0x082ecc70  ldr r3, [sp, #0x50]
 *   0x082ecc72  cmp r0, r3
 *   0x082ecc74  bgt #0x82ecbe8
 *   0x082ecc76  ldr r2, [sp, #0x340]
 *   0x082ecc78  ldr r3, [pc, #0x44]
 *   0x082ecc7a  ldrsh.w r3, [r3, r2, lsl #1]
 *   0x082ecc7e  ldr r2, [sp, #0x348]
 *   0x082ecc80  muls r3, r3, r3
 *   0x082ecc82  ldr r2, [r2]
 *   0x082ecc84  sbfx r3, r3, #0xf, #0x10
 *   0x082ecc88  asrs r5, r2, #0x10
 *   0x082ecc8a  mul r1, r3, r5
 *   0x082ecc8e  uxth r5, r2
 *   0x082ecc90  muls r5, r3, r5
 *   0x082ecc92  ldr r3, [sp, #0x28]
 *   0x082ecc94  asrs r5, r5, #0xf
 *   0x082ecc96  add.w r5, r5, r1, lsl #1
 *   0x082ecc9a  add r5, r3
 *   0x082ecc9c  ldr r3, [sp, #0x348]
 *   0x082ecc9e  str r5, [r3]
 *   0x082ecca0  ldr r3, [pc, #0x10]
 *   0x082ecca2  ldr r2, [sp, #0x54]
 *   0x082ecca4  str r2, [r3]
 *   0x082ecca6  add.w sp, sp, #0x2fc
 *   0x082eccaa  vpop {d8}
 *   0x082eccae  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082eb394(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082eb3e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ec7dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ec7f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

static int _shc;
static inline __attribute__((always_inline)) uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline __attribute__((always_inline)) uint32_t sh_rrx(uint32_t v, uint32_t c)
{   _shc = (int)(v & 1u); return (c << 31) | (v >> 1); }
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t func_082eca14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t s16 = 0;
    uint32_t s17 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082eca14;
L082eca14:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(uint32_t *)(_frame + 980) = s16;
    *(uint32_t *)(_frame + 984) = s17;
    s16 = r2;
    r2 = 0x142466ACu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r11 = r0;
    r4 = *(volatile uint32_t *)((_frame + 1040));
    r7 = *(volatile uint32_t *)((uint8_t *)((_frame + 1040)) + 4);
    *(volatile uint32_t *)((_frame + 300)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 1056));
    *(volatile uint32_t *)((_frame + 260)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint32_t *)((_frame + 288)) = (uint32_t)r2;
    r2 = s16;
    r8 = r2 - r1;
    r2 = *(volatile uint32_t *)((_frame + 1060));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ecc2e;
L082eca48:
    r9 = r8 * r7;
    r2 = *(volatile uint32_t *)((_frame + 288));
    { int64_t _d = (int64_t)(r2) - (sh_lsl(r9, 1u));
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (sh_lsl(r9, 1u))) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082ecc34;
L082eca56:
    r2 = *(volatile uint32_t *)((_frame + 1052));
    { int64_t _d = (int64_t)(r9) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r2)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r9 = 0x00000000u;
    }
    if ((fN != fV)) {
        r9 = 0x00000001u;
    }
L082eca64:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 8));
    *(volatile uint32_t *)((_frame + 256)) = (uint32_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r2;
    r6 = r2;
L082eca70:
    r1 = *(volatile uint32_t *)((_frame + 1024));
    r0 = *(volatile uint32_t *)((_frame + 260));
    r10 = r1 + sh_lsl(r2, 1u);
    r1 = *(volatile uint32_t *)((_frame + 1028));
    lr_ = r1 + sh_lsl(r2, 1u);
L082eca7e:
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L082ecc3a;
L082eca84:
    r1 = *(volatile uint32_t *)((_frame + 256));
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { int64_t _d = (int64_t)(r7) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r6)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + r1;
    if ((!fZ && (fN == fV))) goto L082eca70;
L082eca8e:
    r3 = sh_asr(r5, 0x0000000Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x000000C8u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000C8u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r3 = 0x000000C8u;
    }
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    *(volatile uint32_t *)((_frame + 256)) = (uint32_t)r3;
    r0 = ext_082eb394(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 1032));
    { int64_t _d = (int64_t)(r5) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r0)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 268)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r3) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r9 = 0x00000000u;
    }
    if ((fC && !fZ)) {
        *(volatile uint32_t *)((_frame + 1060)) = (uint32_t)r9;
    }
    { int64_t _d = (int64_t)(r8) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x0000000Au)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082ecc50;
L082ecabc:
    r3 = *(volatile uint32_t *)((_frame + 1052));
    r3 = sh_lsl(r3, 0x00000007u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x00004000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00004000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r3 = 0x00004000u;
    }
    r3 = (uint32_t)((int32_t)(r3 << 16) >> 16);
L082ecacc:
    r8 = r11;
    r2 = 0x00000150u;
    r1 = r4;
    r0 = (uint32_t)(uintptr_t)(_frame + 216) + 0x00000058u;
    *(volatile uint32_t *)((_frame + 264)) = (uint32_t)r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    *(volatile uint32_t *)((_frame + 272)) = (uint32_t)r3;
    r3 = 0x142466ACu;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = (r5 & 0x00000001u);
    r5 = r5 + r2;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r8 + 8));
    r2 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r8 = (uint32_t)_ea;
    r1 = (r5 & 0x00000001u);
    r2 = r7 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r5 + sh_lsl(r2, 1u);
    r6 = r6 + r1;
    r1 = r6 + sh_lsl(r2, 1u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r1;
    r0 = r5;
    r1 = *(volatile uint32_t *)((_frame + 1028));
    r0 = ext_082ec7dc(r0, r1, r2, r3);
    r3 = 0x00000054u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)((_frame + 1048));
    r3 = r2 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 292)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 1060));
    r3 = (r3 | r9);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 276)) = (uint32_t)r3;
    if (fZ) goto L082ecb52;
L082ecb1a:
    r3 = *(volatile uint32_t *)((_frame + 264));
    *(volatile uint32_t *)((_frame + 240)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 240)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 252)) = (uint32_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)((_frame + 292));
    *(volatile uint32_t *)((_frame + 248)) = (uint32_t)r3;
    r3 = 0x08332AD4u;
    r0 = r8;
    r3 = r3 + r2;
    *(volatile uint32_t *)((_frame + 228)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 268));
    r2 = s16;
    *(volatile uint32_t *)((_frame + 224)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 1032));
    *(volatile uint32_t *)((_frame + 232)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 232)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 216)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 216)) + 4) = r3;
    r1 = *(volatile uint32_t *)((_frame + 260));
    r3 = *(volatile uint32_t *)((_frame + 1024));
    r0 = ext_082ec7f4(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 276)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ecc08;
L082ecb52:
    r0 = r4;
    r0 = ext_082eb3e4(r0, r1, r2, r3);
    r2 = 0x00000150u;
    r1 = r4;
    *(volatile uint32_t *)((_frame + 296)) = (uint32_t)r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 216) + 0x000001A8u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = *(volatile uint32_t *)((_frame + 272));
    *(volatile uint32_t *)((_frame + 284)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    *(volatile uint32_t *)((_frame + 280)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 284));
    r3 = r3 + r2;
    s17 = r3;
    r3 = *(volatile uint32_t *)((_frame + 280));
    r1 = s17;
    r10 = r3 - r2;
    r3 = 0x142466ACu;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = r9 + r10;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r0 = r9;
    r2 = r10;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 272));
    r2 = 0x00000150u;
    r1 = (uint32_t)(uintptr_t)(_frame + 216) + 0x00000058u;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 328)) = (uint32_t)r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 264));
    r2 = *(volatile uint32_t *)((_frame + 292));
    *(volatile uint32_t *)((_frame + 252)) = (uint32_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 248)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 1048));
    r0 = r8;
    *(volatile uint32_t *)((_frame + 240)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 240)) + 4) = r3;
    r3 = *(volatile uint32_t *)((_frame + 1036));
    r1 = *(volatile uint32_t *)((_frame + 260));
    *(volatile uint32_t *)((_frame + 232)) = (uint32_t)r3;
    r3 = 0x08332AAAu;
    *(volatile uint32_t *)((_frame + 236)) = (uint32_t)r4;
    r3 = r3 + r2;
    *(volatile uint32_t *)((_frame + 228)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 268));
    r2 = s16;
    *(volatile uint32_t *)((_frame + 224)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 1032));
    *(volatile uint32_t *)((_frame + 220)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 1028));
    *(volatile uint32_t *)((_frame + 216)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 1024));
    r0 = ext_082ec7f4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1060));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ecc76;
L082ecbe2:
    r3 = *(volatile uint32_t *)((_frame + 276));
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082ecc56;
L082ecbe8:
    r3 = *(volatile uint32_t *)((_frame + 284));
    r2 = 0x00000150u;
    *(volatile uint32_t *)((_frame + 640)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 280));
    r1 = (uint32_t)(uintptr_t)(_frame + 216) + 0x000001A8u;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 664)) = (uint32_t)r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = r10;
    r1 = r9;
    r0 = s17;
    r0 = ext_08309de0(r0, r1, r2, r3);
L082ecc08:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 8));
    r1 = r5;
    r2 = r7 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)((_frame + 1028));
    r0 = ext_082ec7dc(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 8));
    r1 = r6;
    r2 = r7 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)((_frame + 1036));
    r0 = ext_082ec7dc(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1056));
    r2 = r3;
    r3 = *(volatile uint32_t *)((_frame + 256));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    goto L082ecca0;
L082ecc2e:
    r9 = 0x00000000u;
    goto L082eca64;
L082ecc34:
    r9 = *(volatile uint32_t *)((_frame + 1060));
    goto L082eca64;
L082ecc3a:
    r1 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)lr_ + (r0 << 1))));
    r12 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r10 + (r0 << 1))));
    r1 = sh_asr(r1, 0x00000003u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = sh_asr(r12, 3u) - r1;
    r5 = r1 * r1 + r5;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    goto L082eca7e;
L082ecc50:
    r3 = 0x00004000u;
    goto L082ecacc;
L082ecc56:
    if (!fZ) goto L082ecc76;
L082ecc58:
    r0 = r4;
    r0 = ext_082eb3e4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1064));
    r2 = *(volatile uint32_t *)((_frame + 1032));
    r2 = r3 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 288));
    r3 = r2 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = sh_lsl(r7, 0x00000009u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r2 ? (r3 / r2) : 0;
    r0 = r0 + r3;
    r3 = *(volatile uint32_t *)((_frame + 296));
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L082ecbe8;
L082ecc76:
    r2 = *(volatile uint32_t *)((_frame + 1048));
    r3 = 0x08332BFAu;
    r3 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r3 + (r2 << 1))));
    r2 = *(volatile uint32_t *)((_frame + 1056));
    r3 = r3 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = (uint32_t)((int32_t)(r3 << 1) >> 16);
    r5 = sh_asr(r2, 0x00000010u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = r3 * r5;
    r5 = r2 & 0xFFFFu;
    r5 = r3 * r5;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 256));
    r5 = sh_asr(r5, 0x0000000Fu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = r5 + sh_lsl(r1, 1u);
    r5 = r5 + r3;
    r3 = *(volatile uint32_t *)((_frame + 1056));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r5;
L082ecca0:
    r3 = 0x142466ACu;
    r2 = *(volatile uint32_t *)((_frame + 300));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    s16 = *(uint32_t *)(_frame + 980);
    s17 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
