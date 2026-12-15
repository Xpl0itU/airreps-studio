/*
 * func_08296418 — S865 CM4 image, flash 0x08296418, 330 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08296418  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x0829641c  mov r6, r2
 *   0x0829641e  lsls r2, r0, #0x1a
 *   0x08296420  sub sp, #0x1c
 *   0x08296422  bpl #0x82964b8
 *   0x08296424  str r1, [sp, #0x10]
 *   0x08296426  movs r3, #0
 *   0x08296428  movs r1, #2
 *   0x0829642a  add r0, sp, #0x10
 *   0x0829642c  str r3, [sp, #0x14]
 *   0x0829642e  bl #0x82963fc
 *   0x08296432  ldrb r4, [r6]
 *   0x08296434  ldrb r7, [r6, #1]
 *   0x08296436  ldr.w sl, [pc, #0x134]
 *   0x0829643a  ldr.w fp, [pc, #0x134]
 *   0x0829643e  and r5, r4, #0x3f
 *   0x08296442  mov sb, r0
 *   0x08296444  lsrs r4, r4, #6
 *   0x08296446  cmp r5, #0xf
 *   0x08296448  bls #0x8296460
 *   0x0829644a  cmp.w sb, #1
 *   0x0829644e  bls #0x8296456
 *   0x08296450  ldr r0, [sp, #0x14]
 *   0x08296452  bl #0x82963c0
 *   0x08296456  bl #0x827900c
 *   0x0829645a  add sp, #0x1c
 *   0x0829645c  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08296460  add r3, sp, #0x18
 *   0x08296462  add.w r3, r3, r4, lsl #2
 *   0x08296466  add.w r8, r6, #2
 *   0x0829646a  ldr r1, [r3, #-0x8]
 *   0x0829646e  cbnz r5, #0x829648e
 *   0x08296470  str r5, [sp]
 *   0x08296472  mov r3, r7
 *   0x08296474  mov r2, r8
 *   0x08296476  movs r0, #0x20
 *   0x08296478  bl #0x8282e60
 *   0x0829647c  ldrb.w r4, [r8, r7]
 *   0x08296480  add.w r6, r8, r7
 *   0x08296484  and r5, r4, #0x3f
 *   0x08296488  ldrb r7, [r6, #1]
 *   0x0829648a  lsrs r4, r4, #6
 *   0x0829648c  b #0x8296446
 *   0x0829648e  cmp r5, #1
 *   0x08296490  bne #0x82964a2
 *   0x08296492  movs r3, #0
 *   0x08296494  str r3, [sp]
 *   0x08296496  mov r2, r8
 *   0x08296498  mov r3, r7
 *   0x0829649a  movs r0, #0x20
 *   0x0829649c  bl #0x826e2f8
 *   0x082964a0  b #0x829647c
 *   0x082964a2  add.w r3, sl, r5, lsl #4
 *   0x082964a6  mov r2, r8
 *   0x082964a8  ldr r3, [r3, #8]
 *   0x082964aa  movs r0, #0x20
 *   0x082964ac  blx r3
 *   0x082964ae  cmp r4, #0
 *   0x082964b0  bne #0x829647c
 *   0x082964b2  str.w r0, [fp, r5, lsl #2]
 *   0x082964b6  b #0x829647c
 *   0x082964b8  cmp r0, #0x40
 *   0x082964ba  bne #0x829645a
 *   0x082964bc  mov r0, r1
 *   0x082964be  bl #0x82752bc
 *   0x082964c2  add r7, sp, #0x10
 *   0x082964c4  str r0, [sp, #0xc]
 *   0x082964c6  movs r1, #2
 *   0x082964c8  mov r0, r7
 *   0x082964ca  bl #0x82757a0
 *   0x082964ce  cmp r0, #1
 *   0x082964d0  mov r6, r0
 *   0x082964d2  bls #0x82964de
 *   0x082964d4  mov r1, r0
 *   0x082964d6  ldr r2, [sp, #0xc]
 *   0x082964d8  mov r0, r7
 *   0x082964da  bl #0x82961ac
 *   0x082964de  movs r5, #0
 *   0x082964e0  ldr.w sb, [pc, #0x90]
 *   0x082964e4  mov sl, r5
 *   0x082964e6  cmp r5, r6
 *   0x082964e8  bne #0x8296500
 *   0x082964ea  cmp r5, #1
 *   0x082964ec  bls #0x829645a
 *   0x082964ee  ldr r3, [pc, #0x74]
 *   0x082964f0  ldr r2, [sp, #0x14]
 *   0x082964f2  ldr r1, [pc, #0x74]
 *   0x082964f4  ldr r0, [r3]
 *   0x082964f6  bl #0x8281ef2
 *   0x082964fa  bl #0x8295ff8
 *   0x082964fe  b #0x829645a
 *   0x08296500  ldr.w r1, [r7, r5, lsl #2]
 *   0x08296504  ldr.w r8, [pc, #0x64]
 *   0x08296508  add.w fp, r1, #0x23
 *   0x0829650c  movs r4, #0xf
 *   0x0829650e  adds r3, r4, #1
 *   0x08296510  bne #0x8296516
 *   0x08296512  adds r5, #1
 *   0x08296514  b #0x82964e6
 *   0x08296516  uxtb r3, r4
 *   0x08296518  add.w r3, sb, r3, lsl #2
 *   0x0829651c  add r3, r5
 *   0x0829651e  ldrb r3, [r3, #2]
 *   0x08296520  cbnz r3, #0x8296538
 *   0x08296522  cmp r4, #1
 *   0x08296524  bne #0x8296548
 *   0x08296526  movs r3, #0
 *   0x08296528  str.w sl, [sp]
 *   0x0829652c  mov r2, r3
 *   0x0829652e  mov r1, fp
 *   0x08296530  movs r0, #0x40
 *   0x08296532  bl #0x826e2f8
 *   0x08296536  b #0x8296548
 *   0x08296538  cbnz r4, #0x8296550
 *   0x0829653a  str r4, [sp]
 *   0x0829653c  mov r3, r4
 *   0x0829653e  mov r2, r4
 *   0x08296540  mov r1, fp
 *   0x08296542  movs r0, #0x40
 *   0x08296544  bl #0x8282e60
 *   0x08296548  subs r4, #1
 *   0x0829654a  sub.w r8, r8, #0x10
 *   0x0829654e  b #0x829650e
 *   0x08296550  cmp r4, #1
 *   0x08296552  beq #0x8296526
 *   0x08296554  ldr.w r3, [r8, #0xf8]
 *   0x08296558  movs r2, #0
 *   0x0829655a  mov r1, fp
 *   0x0829655c  movs r0, #0x40
 *   0x0829655e  blx r3
 *   0x08296560  b #0x8296548
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826e2f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082752bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082757a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827900c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282e60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295ff8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082961ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082963c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082963fc(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08296418(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08296418;
L08296418:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r2;
    r2 = sh_lsl(r0, 0x0000001Au);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082964b8;
L08296424:
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r1;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = ext_082963fc(r0, r1, r2, r3);
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r10 = 0x0832E3B0u;
    r11 = 0x14241954u;
    r5 = (r4 & 0x0000003Fu);
    r9 = r0;
    r4 = sh_lsr(r4, 0x00000006u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
L08296446:
    { int64_t _d = (int64_t)(r5) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000000Fu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08296460;
L0829644a:
    { int64_t _d = (int64_t)(r9) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000001u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08296456;
L08296450:
    r0 = *(volatile uint32_t *)((_frame + 980));
    r0 = ext_082963c0(r0, r1, r2, r3);
L08296456:
    r0 = ext_0827900c(r0, r1, r2, r3);
L0829645a:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08296460:
    r3 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000018u;
    r3 = r3 + sh_lsl(r4, 2u);
    r8 = r6 + 0x00000002u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -8));
    if (r5 != 0) goto L0829648e;
L08296470:
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r5;
    r3 = r7;
    r2 = r8;
    r0 = 0x00000020u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08282e60(r0, r1, r2, r3);
L0829647c:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r7));
    r6 = r8 + r7;
    r5 = (r4 & 0x0000003Fu);
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r4 = sh_lsr(r4, 0x00000006u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    goto L08296446;
L0829648e:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082964a2;
L08296492:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r2 = r8;
    r3 = r7;
    r0 = 0x00000020u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826e2f8(r0, r1, r2, r3);
    goto L0829647c;
L082964a2:
    r3 = r10 + sh_lsl(r5, 4u);
    r2 = r8;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r0 = 0x00000020u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829647c;
L082964b2:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + (r5 << 2))) = (uint32_t)r0;
    goto L0829647c;
L082964b8:
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829645a;
L082964bc:
    r0 = r1;
    r0 = ext_082752bc(r0, r1, r2, r3);
    r7 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r0;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_082757a0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    if ((!fC || fZ)) goto L082964de;
L082964d4:
    r1 = r0;
    r2 = *(volatile uint32_t *)((_frame + 972));
    r0 = r7;
    r0 = ext_082961ac(r0, r1, r2, r3);
L082964de:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = 0x14241994u;
    r10 = r5;
L082964e6:
    { int64_t _d = (int64_t)(r5) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r6)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08296500;
L082964ea:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0829645a;
L082964ee:
    r3 = 0x1424193Cu;
    r2 = *(volatile uint32_t *)((_frame + 980));
    r1 = 0x082950E9u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r0 = ext_08295ff8(r0, r1, r2, r3);
    goto L0829645a;
L08296500:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + (r5 << 2)));
    r8 = 0x0832E3B0u;
    r11 = r1 + 0x00000023u;
    r4 = 0x0000000Fu;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829650e:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if (!fZ) goto L08296516;
L08296512:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L082964e6;
L08296516:
    r3 = r4 & 0xFFu;
    r3 = r9 + sh_lsl(r3, 2u);
    r3 = r3 + r5;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    if (r3 != 0) goto L08296538;
L08296522:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08296548;
L08296526:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r10;
    r2 = r3;
    r1 = r11;
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826e2f8(r0, r1, r2, r3);
    goto L08296548;
L08296538:
    if (r4 != 0) goto L08296550;
L0829653a:
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r4;
    r3 = r4;
    r2 = r4;
    r1 = r11;
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08282e60(r0, r1, r2, r3);
L08296548:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r8 = r8 - 0x00000010u;
    goto L0829650e;
L08296550:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08296526;
L08296554:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 248));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r11;
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    goto L08296548;
    return r0;
}
