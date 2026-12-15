/*
 * func_0830603e — S865 CM4 image, flash 0x0830603E, 674 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0830603e  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08306042  mov sl, r3
 *   0x08306044  orr.w r3, r0, r2
 *   0x08306048  lsls r3, r3, #0x1e
 *   0x0830604a  sub sp, #0x5c
 *   0x0830604c  mov r6, r0
 *   0x0830604e  mov r4, r2
 *   0x08306050  bne #0x8306088
 *   0x08306052  subs.w r8, r2, #4
 *   0x08306056  it ne
 *   0x08306058  mov.w r8, #1
 *   0x0830605c  movs r3, #0
 *   0x0830605e  str r3, [sp, #8]
 *   0x08306060  adds r3, r6, r4
 *   0x08306062  mul r7, r4, r1
 *   0x08306066  str r3, [sp, #4]
 *   0x08306068  cmp r1, #6
 *   0x0830606a  add.w r3, r6, r7
 *   0x0830606e  str r3, [sp, #0xc]
 *   0x08306070  bhi #0x83060c8
 *   0x08306072  ldr r3, [sp, #4]
 *   0x08306074  ldr r2, [sp, #0xc]
 *   0x08306076  cmp r3, r2
 *   0x08306078  blo #0x830609c
 *   0x0830607a  ldr r3, [sp, #8]
 *   0x0830607c  cmp r3, #0
 *   0x0830607e  bne.w #0x83062c0
 *   0x08306082  add sp, #0x5c
 *   0x08306084  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08306088  mov.w r8, #2
 *   0x0830608c  b #0x830605c
 *   0x0830608e  mov r3, r8
 *   0x08306090  mov r2, r4
 *   0x08306092  mov r1, r7
 *   0x08306094  mov r0, r5
 *   0x08306096  bl #0x8305fcc
 *   0x0830609a  b #0x83060ba
 *   0x0830609c  ldr r5, [sp, #4]
 *   0x0830609e  b #0x83060bc
 *   0x083060a0  subs r7, r5, r4
 *   0x083060a2  mov r1, r5
 *   0x083060a4  mov r0, r7
 *   0x083060a6  blx sl
 *   0x083060a8  cmp r0, #0
 *   0x083060aa  ble #0x83060c0
 *   0x083060ac  cmp.w r8, #0
 *   0x083060b0  bne #0x830608e
 *   0x083060b2  ldr r3, [r5]
 *   0x083060b4  ldr r2, [r7]
 *   0x083060b6  str r2, [r5]
 *   0x083060b8  str r3, [r7]
 *   0x083060ba  mov r5, r7
 *   0x083060bc  cmp r6, r5
 *   0x083060be  blo #0x83060a0
 *   0x083060c0  ldr r3, [sp, #4]
 *   0x083060c2  add r3, r4
 *   0x083060c4  str r3, [sp, #4]
 *   0x083060c6  b #0x8306072
 *   0x083060c8  lsr.w sb, r1, #1
 *   0x083060cc  subs r7, r7, r4
 *   0x083060ce  cmp r1, #7
 *   0x083060d0  mla sb, r4, sb, r6
 *   0x083060d4  add r7, r6
 *   0x083060d6  beq #0x830611e
 *   0x083060d8  cmp r1, #0x28
 *   0x083060da  bls #0x8306168
 *   0x083060dc  lsrs r1, r1, #3
 *   0x083060de  mul r5, r4, r1
 *   0x083060e2  mov r3, sl
 *   0x083060e4  add.w r2, r6, r5, lsl #1
 *   0x083060e8  adds r1, r6, r5
 *   0x083060ea  mov r0, r6
 *   0x083060ec  bl #0x8305ffe
 *   0x083060f0  mov r1, sb
 *   0x083060f2  add.w r2, sb, r5
 *   0x083060f6  mov r3, sl
 *   0x083060f8  mov fp, r0
 *   0x083060fa  subs r0, r1, r5
 *   0x083060fc  bl #0x8305ffe
 *   0x08306100  mov r2, r7
 *   0x08306102  mov sb, r0
 *   0x08306104  mov r3, sl
 *   0x08306106  subs r1, r7, r5
 *   0x08306108  sub.w r0, r7, r5, lsl #1
 *   0x0830610c  bl #0x8305ffe
 *   0x08306110  mov r2, r0
 *   0x08306112  mov r1, sb
 *   0x08306114  mov r3, sl
 *   0x08306116  mov r0, fp
 *   0x08306118  bl #0x8305ffe
 *   0x0830611c  mov sb, r0
 *   0x0830611e  cmp.w r8, #0
 *   0x08306122  bne #0x830616e
 *   0x08306124  ldr r3, [r6]
 *   0x08306126  ldr.w r2, [sb]
 *   0x0830612a  str r2, [r6]
 *   0x0830612c  str.w r3, [sb]
 *   0x08306130  add.w fp, r6, r4
 *   0x08306134  mov sb, r7
 *   0x08306136  mov r5, fp
 *   0x08306138  movs r3, #0
 *   0x0830613a  cmp fp, r7
 *   0x0830613c  bhi #0x83061aa
 *   0x0830613e  mov r1, r6
 *   0x08306140  mov r0, fp
 *   0x08306142  str r3, [sp, #0x10]
 *   0x08306144  blx sl
 *   0x08306146  cmp r0, #0
 *   0x08306148  ldr r3, [sp, #0x10]
 *   0x0830614a  bgt #0x83061ca
 *   0x0830614c  bne #0x8306164
 *   0x0830614e  cmp.w r8, #0
 *   0x08306152  bne #0x830617c
 *   0x08306154  ldr r3, [r5]
 *   0x08306156  ldr.w r2, [fp]
 *   0x0830615a  str r2, [r5]
 *   0x0830615c  str.w r3, [fp]
 *   0x08306160  add r5, r4
 *   0x08306162  movs r3, #1
 *   0x08306164  add fp, r4
 *   0x08306166  b #0x830613a
 *   0x08306168  mov r2, r7
 *   0x0830616a  mov fp, r6
 *   0x0830616c  b #0x8306112
 *   0x0830616e  mov r3, r8
 *   0x08306170  mov r2, r4
 *   0x08306172  mov r1, sb
 *   0x08306174  mov r0, r6
 *   0x08306176  bl #0x8305fcc
 *   0x0830617a  b #0x8306130
 *   0x0830617c  mov r3, r8
 *   0x0830617e  mov r2, r4
 *   0x08306180  mov r1, fp
 *   0x08306182  mov r0, r5
 *   0x08306184  bl #0x8305fcc
 *   0x08306188  b #0x8306160
 *   0x0830618a  bne #0x83061a4
 *   0x0830618c  cmp.w r8, #0
 *   0x08306190  bne #0x83061bc
 *   0x08306192  ldr r3, [r7]
 *   0x08306194  ldr.w r2, [sb]
 *   0x08306198  str r2, [r7]
 *   0x0830619a  str.w r3, [sb]
 *   0x0830619e  sub.w sb, sb, r4
 *   0x083061a2  movs r3, #1
 *   0x083061a4  ldr r7, [sp, #0x10]
 *   0x083061a6  cmp fp, r7
 *   0x083061a8  bls #0x83061ca
 *   0x083061aa  cmp r3, #0
 *   0x083061ac  bne #0x8306236
 *   0x083061ae  ldr r3, [sp, #4]
 *   0x083061b0  ldr r2, [sp, #0xc]
 *   0x083061b2  cmp r3, r2
 *   0x083061b4  bhs.w #0x830607a
 *   0x083061b8  ldr r5, [sp, #4]
 *   0x083061ba  b #0x830622a
 *   0x083061bc  mov r3, r8
 *   0x083061be  mov r2, r4
 *   0x083061c0  mov r1, sb
 *   0x083061c2  mov r0, r7
 *   0x083061c4  bl #0x8305fcc
 *   0x083061c8  b #0x830619e
 *   0x083061ca  mov r1, r6
 *   0x083061cc  mov r0, r7
 *   0x083061ce  str r3, [sp, #0x14]
 *   0x083061d0  blx sl
 *   0x083061d2  subs r3, r7, r4
 *   0x083061d4  cmp r0, #0
 *   0x083061d6  str r3, [sp, #0x10]
 *   0x083061d8  ldr r3, [sp, #0x14]
 *   0x083061da  bge #0x830618a
 *   0x083061dc  cmp.w r8, #0
 *   0x083061e0  beq #0x83061f0
 *   0x083061e2  mov r3, r8
 *   0x083061e4  mov r2, r4
 *   0x083061e6  mov r1, r7
 *   0x083061e8  mov r0, fp
 *   0x083061ea  bl #0x8305fcc
 *   0x083061ee  b #0x83061fc
 *   0x083061f0  ldr.w r3, [fp]
 *   0x083061f4  ldr r2, [r7]
 *   0x083061f6  str.w r2, [fp]
 *   0x083061fa  str r3, [r7]
 *   0x083061fc  ldr r7, [sp, #0x10]
 *   0x083061fe  b #0x8306162
 *   0x08306200  mov r3, r8
 *   0x08306202  mov r2, r4
 *   0x08306204  mov r1, r7
 *   0x08306206  mov r0, r5
 *   0x08306208  bl #0x8305fcc
 *   0x0830620c  b #0x8306228
 *   0x0830620e  subs r7, r5, r4
 *   0x08306210  mov r1, r5
 *   0x08306212  mov r0, r7
 *   0x08306214  blx sl
 *   0x08306216  cmp r0, #0
 *   0x08306218  ble #0x830622e
 *   0x0830621a  cmp.w r8, #0
 *   0x0830621e  bne #0x8306200
 *   0x08306220  ldr r3, [r5]
 *   0x08306222  ldr r2, [r7]
 *   0x08306224  str r2, [r5]
 *   0x08306226  str r3, [r7]
 *   0x08306228  mov r5, r7
 *   0x0830622a  cmp r6, r5
 *   0x0830622c  blo #0x830620e
 *   0x0830622e  ldr r3, [sp, #4]
 *   0x08306230  add r3, r4
 *   0x08306232  str r3, [sp, #4]
 *   0x08306234  b #0x83061ae
 *   0x08306236  sub.w r3, fp, r5
 *   0x0830623a  subs r2, r5, r6
 *   0x0830623c  cmp r2, r3
 *   0x0830623e  it ge
 *   0x08306240  mov r2, r3
 *   0x08306242  str r3, [sp, #4]
 *   0x08306244  cbz r2, #0x8306252
 *   0x08306246  mov r3, r8
 *   0x08306248  sub.w r1, fp, r2
 *   0x0830624c  mov r0, r6
 *   0x0830624e  bl #0x8305fcc
 *   0x08306252  ldr r3, [sp, #0xc]
 *   0x08306254  sub.w r2, r3, sb
 *   0x08306258  sub.w r7, sb, r7
 *   0x0830625c  subs r2, r2, r4
 *   0x0830625e  cmp r2, r7
 *   0x08306260  it hs
 *   0x08306262  mov r2, r7
 *   0x08306264  cbz r2, #0x8306272
 *   0x08306266  ldr r1, [sp, #0xc]
 *   0x08306268  mov r3, r8
 *   0x0830626a  subs r1, r1, r2
 *   0x0830626c  mov r0, fp
 *   0x0830626e  bl #0x8305fcc
 *   0x08306272  ldr.w sb, [sp, #4]
 *   0x08306276  ldr r3, [sp, #0xc]
 *   0x08306278  cmp r7, sb
 *   0x0830627a  sub.w r0, r3, r7
 *   0x0830627e  bls #0x830628a
 *   0x08306280  mov r3, r6
 *   0x08306282  mov sb, r7
 *   0x08306284  ldr r7, [sp, #4]
 *   0x08306286  mov r6, r0
 *   0x08306288  mov r0, r3
 *   0x0830628a  cmp r7, r4
 *   0x0830628c  bls #0x83062d2
 *   0x0830628e  udiv r1, r7, r4
 *   0x08306292  ldr r3, [sp, #8]
 *   0x08306294  cmp r3, #7
 *   0x08306296  bhi #0x83062b4
 *   0x08306298  udiv r7, sb, r4
 *   0x0830629c  add r2, sp, #0x58
 *   0x0830629e  add.w r3, r2, r3, lsl #3
 *   0x083062a2  str r6, [r3, #-0x40]
 *   0x083062a6  str r7, [r3, #-0x3c]
 *   0x083062aa  ldr r3, [sp, #8]
 *   0x083062ac  adds r3, #1
 *   0x083062ae  str r3, [sp, #8]
 *   0x083062b0  mov r6, r0
 *   0x083062b2  b #0x8306060
 *   0x083062b4  mov r3, sl
 *   0x083062b6  mov r2, r4
 *   0x083062b8  bl #0x830603e
 *   0x083062bc  cmp sb, r4
 *   0x083062be  bhi #0x83062d8
 *   0x083062c0  ldr r3, [sp, #8]
 *   0x083062c2  add r2, sp, #0x58
 *   0x083062c4  subs r3, #1
 *   0x083062c6  str r3, [sp, #8]
 *   0x083062c8  add.w r3, r2, r3, lsl #3
 *   0x083062cc  ldrd r0, r1, [r3, #-0x40]
 *   0x083062d0  b #0x83062b0
 *   0x083062d2  cmp sb, r4
 *   0x083062d4  bls.w #0x830607a
 *   0x083062d8  udiv r1, sb, r4
 *   0x083062dc  mov r0, r6
 *   0x083062de  b #0x83062b0
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305fcc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305ffe(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830603e(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0830603e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0830603e;
L0830603e:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r10 = r3;
    r3 = (r0 | r2);
    r3 = sh_lsl(r3, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r6 = r0;
    r4 = r2;
    if (!fZ) goto L08306088;
L08306052:
    { int64_t _d = (int64_t)(r2) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000004u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r8 = 0x00000001u;
    }
L0830605c:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r3;
L08306060:
    { uint64_t _s = (uint64_t)(r6) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r7 = r4 * r1;
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r1) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000006u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r6 + r7;
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r3;
    if ((fC && !fZ)) goto L083060c8;
L08306072:
    r3 = *(volatile uint32_t *)((_frame + 900));
    r2 = *(volatile uint32_t *)((_frame + 908));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0830609c;
L0830607a:
    r3 = *(volatile uint32_t *)((_frame + 904));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083062c0;
L08306082:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08306088:
    r8 = 0x00000002u;
    goto L0830605c;
L0830608e:
    r3 = r8;
    r2 = r4;
    r1 = r7;
    r0 = r5;
    r0 = ext_08305fcc(r0, r1, r2, r3);
    goto L083060ba;
L0830609c:
    r5 = *(volatile uint32_t *)((_frame + 900));
    goto L083060bc;
L083060a0:
    { int64_t _d = (int64_t)(r5) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r4)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r1 = r5;
    r0 = r7;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r10)(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L083060c0;
L083060ac:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0830608e;
L083060b2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
L083060ba:
    r5 = r7;
L083060bc:
    { int64_t _d = (int64_t)(r6) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r5)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L083060a0;
L083060c0:
    r3 = *(volatile uint32_t *)((_frame + 900));
    r3 = r3 + r4;
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r3;
    goto L08306072;
L083060c8:
    r9 = r1 >> (0x00000001u & 0xFFu);
    { int64_t _d = (int64_t)(r7) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r4)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { int64_t _d = (int64_t)(r1) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000007u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r4 * r9 + r6;
    r7 = r7 + r6;
    if (fZ) goto L0830611e;
L083060d8:
    { int64_t _d = (int64_t)(r1) - (0x00000028u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000028u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08306168;
L083060dc:
    r1 = sh_lsr(r1, 0x00000003u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = r4 * r1;
    r3 = r10;
    r2 = r6 + sh_lsl(r5, 1u);
    { uint64_t _s = (uint64_t)(r6) + (r5);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r6;
    r0 = ext_08305ffe(r0, r1, r2, r3);
    r1 = r9;
    r2 = r9 + r5;
    r3 = r10;
    r11 = r0;
    { int64_t _d = (int64_t)(r1) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r5)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08305ffe(r0, r1, r2, r3);
    r2 = r7;
    r9 = r0;
    r3 = r10;
    { int64_t _d = (int64_t)(r7) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r5)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r7 - sh_lsl(r5, 1u);
    r0 = ext_08305ffe(r0, r1, r2, r3);
    r2 = r0;
L08306112:
    r1 = r9;
    r3 = r10;
    r0 = r11;
    r0 = ext_08305ffe(r0, r1, r2, r3);
    r9 = r0;
L0830611e:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0830616e;
L08306124:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9)) = (uint32_t)r3;
L08306130:
    r11 = r6 + r4;
    r9 = r7;
    r5 = r11;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0830613a:
    { int64_t _d = (int64_t)(r11) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (r7)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L083061aa;
L0830613e:
    r1 = r6;
    r0 = r11;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r10)(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 912));
    if ((!fZ && (fN == fV))) goto L083061ca;
L0830614c:
    if (!fZ) goto L08306164;
L0830614e:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0830617c;
L08306154:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11)) = (uint32_t)r3;
L08306160:
    r5 = r5 + r4;
L08306162:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08306164:
    r11 = r11 + r4;
    goto L0830613a;
L08306168:
    r2 = r7;
    r11 = r6;
    goto L08306112;
L0830616e:
    r3 = r8;
    r2 = r4;
    r1 = r9;
    r0 = r6;
    r0 = ext_08305fcc(r0, r1, r2, r3);
    goto L08306130;
L0830617c:
    r3 = r8;
    r2 = r4;
    r1 = r11;
    r0 = r5;
    r0 = ext_08305fcc(r0, r1, r2, r3);
    goto L08306160;
L0830618a:
    if (!fZ) goto L083061a4;
L0830618c:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083061bc;
L08306192:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9)) = (uint32_t)r3;
L0830619e:
    r9 = r9 - r4;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L083061a4:
    r7 = *(volatile uint32_t *)((_frame + 912));
    { int64_t _d = (int64_t)(r11) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (r7)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L083061ca;
L083061aa:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08306236;
L083061ae:
    r3 = *(volatile uint32_t *)((_frame + 900));
    r2 = *(volatile uint32_t *)((_frame + 908));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0830607a;
L083061b8:
    r5 = *(volatile uint32_t *)((_frame + 900));
    goto L0830622a;
L083061bc:
    r3 = r8;
    r2 = r4;
    r1 = r9;
    r0 = r7;
    r0 = ext_08305fcc(r0, r1, r2, r3);
    goto L0830619e;
L083061ca:
    r1 = r6;
    r0 = r7;
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r10)(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r4)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 916));
    if ((fN == fV)) goto L0830618a;
L083061dc:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083061f0;
L083061e2:
    r3 = r8;
    r2 = r4;
    r1 = r7;
    r0 = r11;
    r0 = ext_08305fcc(r0, r1, r2, r3);
    goto L083061fc;
L083061f0:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
L083061fc:
    r7 = *(volatile uint32_t *)((_frame + 912));
    goto L08306162;
L08306200:
    r3 = r8;
    r2 = r4;
    r1 = r7;
    r0 = r5;
    r0 = ext_08305fcc(r0, r1, r2, r3);
    goto L08306228;
L0830620e:
    { int64_t _d = (int64_t)(r5) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r4)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r1 = r5;
    r0 = r7;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r10)(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L0830622e;
L0830621a:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08306200;
L08306220:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
L08306228:
    r5 = r7;
L0830622a:
    { int64_t _d = (int64_t)(r6) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r5)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0830620e;
L0830622e:
    r3 = *(volatile uint32_t *)((_frame + 900));
    r3 = r3 + r4;
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r3;
    goto L083061ae;
L08306236:
    r3 = r11 - r5;
    { int64_t _d = (int64_t)(r5) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r6)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r2 = r3;
    }
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r3;
    if (r2 == 0) goto L08306252;
L08306246:
    r3 = r8;
    r1 = r11 - r2;
    r0 = r6;
    r0 = ext_08305fcc(r0, r1, r2, r3);
L08306252:
    r3 = *(volatile uint32_t *)((_frame + 908));
    r2 = r3 - r9;
    r7 = r9 - r7;
    { int64_t _d = (int64_t)(r2) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r4)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r7)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r2 = r7;
    }
    if (r2 == 0) goto L08306272;
L08306266:
    r1 = *(volatile uint32_t *)((_frame + 908));
    r3 = r8;
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r11;
    r0 = ext_08305fcc(r0, r1, r2, r3);
L08306272:
    r9 = *(volatile uint32_t *)((_frame + 900));
    r3 = *(volatile uint32_t *)((_frame + 908));
    { int64_t _d = (int64_t)(r7) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r9)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r3 - r7;
    if ((!fC || fZ)) goto L0830628a;
L08306280:
    r3 = r6;
    r9 = r7;
    r7 = *(volatile uint32_t *)((_frame + 900));
    r6 = r0;
    r0 = r3;
L0830628a:
    { int64_t _d = (int64_t)(r7) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r4)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L083062d2;
L0830628e:
    r1 = r4 ? (r7 / r4) : 0;
    r3 = *(volatile uint32_t *)((_frame + 904));
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L083062b4;
L08306298:
    r7 = r4 ? (r9 / r4) : 0;
    r2 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000058u;
    r3 = r2 + sh_lsl(r3, 3u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -64)) = (uint32_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -60)) = (uint32_t)r7;
    r3 = *(volatile uint32_t *)((_frame + 904));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r3;
L083062b0:
    r6 = r0;
    goto L08306060;
L083062b4:
    r3 = r10;
    r2 = r4;
    r0 = ext_0830603e(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r9) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r4)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L083062d8;
L083062c0:
    r3 = *(volatile uint32_t *)((_frame + 904));
    r2 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000058u;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r3;
    r3 = r2 + sh_lsl(r3, 3u);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -64));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + -64)) + 4);
    goto L083062b0;
L083062d2:
    { int64_t _d = (int64_t)(r9) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r4)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0830607a;
L083062d8:
    r1 = r4 ? (r9 / r4) : 0;
    r0 = r6;
    goto L083062b0;
    return r0;
}
