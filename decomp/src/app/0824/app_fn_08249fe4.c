/*
 * app_fn_08249fe4 -- S865 CM4, span 942.
 *
 * Task FA: full-chain PASS at full coverage.
 * std PASS (128 seeded cases); gen 148 compared,
 * gen2 96 compared, bespoke 11 compared (HAND 11
 * in verify_ej.py), zero failures, 52/52 basic
 * blocks covered on the original. Per-index profile
 * apply over a 0x4c-byte entry table at
 * TB = 0x1423ae28 (poked; index 0): entry gates
 * ([TB+1], [TB+2] scan, [TB+0x13] == 3, the flag
 * byte at 0x1423af0c, ext_0820bb34 5/0/1 arms,
 * [TB+0x16] / [TB+0x44] / [TB+0x10],
 * ext_08221b84 & 0xbf); ext_08249f2c returns the
 * handler invoked via blx sb under the FB
 * indirect-call model (registered in verify_ej.py),
 * its declared writes arming the result-struct
 * gates. Class: coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820a9b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ad40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ae30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820bb34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824079c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08240854(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08249f2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082630f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_08249fe4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08249fe4;
L08249fe4:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x0000004Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0x1423AE28u;
    *(uint32_t *)(_frame + 980) = s16;
    *(uint32_t *)(_frame + 984) = s17;
    r11 = r1 * r0;
    r7 = r5 + r11;
    r10 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r4 = r0;
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824a01a;
L0824a006:
    r1 = 0x060A4DCAu;
    r0 = 0x08339008u;
    r2 = r10;
    r0 = ext_08309e10(r0, r1, r2, r3);
L0824a010:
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
L0824a01a:
    r0 = r10;
    r0 = ext_0820bb34(r0, r1, r2, r3);
    r6 = r0;
    r0 = ext_08221b84(r0, r1, r2, r3);
    r3 = r11 + 0x00000004u;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 2));
    r3 = r3 + r5;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = 0xFFFFu;
L0824a034:
    r1 = r2 & 0xFFu;
    { int64_t _d = (int64_t)(r7) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r1)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0824a1e8;
L0824a03c:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0824a03e:
    r3 = 0x0000004Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r4 + r5;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 19));
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824a374;
L0824a04c:
    r7 = 0x1423AF0Cu;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824a374;
L0824a056:
    { int64_t _d = (int64_t)(r6) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000005u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824a068;
L0824a05a:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 22));
    if (r7 != 0) goto L0824a068;
L0824a05e:
    if (r2 != 0) goto L0824a068;
L0824a060:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 68));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0824a374;
L0824a068:
    r3 = 0x0000004Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r4 + r5;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    if (r3 != 0) goto L0824a07a;
L0824a072:
    _res = (r0 & 0x000000BFu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824a374;
L0824a07a:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08249f2c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000005u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r0;
    if (fZ) goto L0824a090;
L0824a088:
    _res = (r6 & 0x000000FDu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824a35c;
L0824a090:
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000050u;
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    *(volatile uint32_t *)((_frame + 944)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r7;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r0;
    r0 = ext_082665c0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824a24a;
L0824a0aa:
    r0 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000044u;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r9)(r0, r1, r2, r3);
    r3 = sh_lsl(r0, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = 0x00000000u;
    r2 = r3;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r0 = *(volatile uint32_t *)((_frame + 940));
    }
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r7;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fN) {
        r0 = r7;
    }
    r1 = r3;
    r0 = ext_082630f4(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 940));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 6));
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 5));
    r8 = (r8 | sh_lsl(r3, 8u));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7));
    r8 = (r8 | sh_lsl(r3, 16u));
    _res = r8;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L0824a1fa;
L0824a0dc:
    r3 = 0x0000004Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x000000A0u;
    }
    if (!fZ) {
        r3 = 0x0000029Cu;
    }
L0824a0ec:
    r1 = 0x0000004Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 * r4 + r5;
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 24));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r8) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r3)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r8 = 0x00000000u;
    }
    if ((fC && !fZ)) {
        r8 = 0x00000001u;
    }
    r3 = r11 + 0x0000001Au;
    r1 = (r1 & 0x00000004u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    s16 = r1;
    r7 = r5 + r3;
    if (fZ) goto L0824a200;
L0824a116:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 11));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 12));
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 13));
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 14));
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 15));
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 16));
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 2));
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 3));
    *(volatile uint32_t *)((_frame + 884)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 5));
    *(volatile uint32_t *)((_frame + 876)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 10));
    r1 = 0x060A4E16u;
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r3;
    r2 = 0x0000000Eu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 940));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x0000000Bu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000000Bu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r7;
    r0 = ext_083056a8(r0, r1, r2, r3);
    if (r0 == 0) goto L0824a174;
L0824a164:
    r1 = *(volatile uint32_t *)((_frame + 940));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x0000000Bu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000000Bu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r7;
    r0 = ext_08309de0(r0, r1, r2, r3);
L0824a170:
    r8 = 0x00000001u;
L0824a174:
    r7 = 0x0000004Cu;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)((_frame + 940));
    r7 = r7 * r4 + r5;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 32));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824a19e;
L0824a184:
    *(volatile uint32_t *)((_frame + 872)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 872)) + 4) = r2;
    r1 = 0x060A4EF4u;
    r0 = 0x08339008u;
    r3 = r4;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 940));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 32)) = (uint16_t)r3;
    r8 = 0x00000001u;
L0824a19e:
    { int64_t _d = (int64_t)(r6) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000005u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824a278;
L0824a1a2:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824a1b4;
L0824a1a8:
    r3 = 0x0000004Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r4 + r5;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824a278;
L0824a1b4:
    r6 = 0x0000004Cu;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r6 * r4 + r5;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r0 = ext_0820ad40(r0, r1, r2, r3);
    if (r0 != 0) goto L0824a1cc;
L0824a1c2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 68));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824a24e;
L0824a1c8:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 18)) = (uint8_t)r3;
L0824a1cc:
    r3 = 0x0000004Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r3 * r4 + r5;
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r1 = 0x060A4F4Fu;
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 872)) = r8;
    *(volatile uint32_t *)((uint8_t *)((_frame + 872)) + 4) = r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0824a010;
L0824a1e8:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r3 += 2;
    { int64_t _d = (int64_t)(r1) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r12)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + 0x00000001u;
    if (!fZ) goto L0824a034;
L0824a1f6:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824a03e;
L0824a1fa:
    r3 = r8 & 0xFFFFu;
    goto L0824a0ec;
L0824a200:
    r1 = 0x0831702Fu;
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 932));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824a174;
L0824a212:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 2));
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 3));
    *(volatile uint32_t *)((_frame + 884)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 5));
    *(volatile uint32_t *)((_frame + 876)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 940));
    r1 = 0x060A4E96u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r3;
    r0 = 0x08339008u;
    r3 = r4;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = s16;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_082665c0(r0, r1, r2, r3);
    goto L0824a170;
L0824a24a:
    r8 = r9;
    goto L0824a19e;
L0824a24e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 18)) = (uint8_t)r0;
    goto L0824a1cc;
L0824a278:
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824a33c;
L0824a27e:
    r2 = *(volatile uint32_t *)((_frame + 940));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 5));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 6));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7));
    r3 = (r3 | sh_lsl(r1, 8u));
    r3 = (r3 | sh_lsl(r2, 16u));
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fZ) goto L0824a2a4;
L0824a290:
    r3 = 0x0000004Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r4 + r5;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 68));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824a2a4;
L0824a29c:
    { uint64_t _s = (uint64_t)(r4) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = 0x00000016u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08240854(r0, r1, r2, r3);
L0824a2a4:
    r6 = (r6 & 0x000000FDu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = 0x0000004Cu;
    if (!fZ) goto L0824a2f2;
L0824a2ae:
    r3 = *(volatile uint32_t *)((_frame + 956));
    *(volatile uint16_t *)((_frame + 936)) = (uint16_t)r6;
    r7 = r7 * r4 + r5;
    r3 = (r3 >> 8) & 0x00FFFFFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 24)) = (uint16_t)r3;
    r3 = 0x08252559u;
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r3;
    r1 = r11 + 0x0000000Au;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 60));
    *(volatile uint8_t *)((_frame + 938)) = (uint8_t)r6;
    r2 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000040u;
    r1 = r1 + r5;
    r0 = r10;
    r0 = ext_0820a9b4(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 20)) = (uint8_t)r6;
    r1 = 0x060A4FA5u;
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r0;
    r3 = r4;
    r0 = 0x08339008u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L0824a2e6:
    r0 = 0x0000004Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0 * r4 + r5;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0824a2ee:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18)) = (uint8_t)r3;
    goto L0824a010;
L0824a2f2:
    r7 = r7 * r4 + r5;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r6;
    r0 = ext_0820ae30(r0, r1, r2, r3);
    r3 = r4;
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r0;
    r1 = 0x060A4FF0u;
    r0 = 0x08339008u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 68));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0824a2e6;
L0824a314:
    r3 = r4 + 0x00000009u;
    r1 = r3;
    r0 = 0x00000016u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r0 = ext_08240854(r0, r1, r2, r3);
    r2 = 0x000001F4u;
    *(volatile uint32_t *)((_frame + 880)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 880)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 872)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 872)) + 4) = r6;
    r3 = *(volatile uint32_t *)((_frame + 932));
    r2 = 0x00000016u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_0824079c(r0, r1, r2, r3);
    goto L0824a2e6;
L0824a33c:
    r3 = r4;
    r1 = 0x060A503Cu;
    r0 = 0x08339008u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    r3 = 0x0000004Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r3 * r4 + r5;
    { uint64_t _s = (uint64_t)(r4) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 18)) = (uint8_t)r9;
    r0 = 0x00000016u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08240854(r0, r1, r2, r3);
    goto L0824a010;
L0824a35c:
    r3 = r4;
    r0 = 0x08339008u;
    r1 = 0x060A5097u;
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    r0 = 0x0000004Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0 * r4 + r5;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824a2ee;
L0824a374:
    r3 = 0x0000004Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r3 * r4 + r5;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 18)) = (uint8_t)r3;
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 876)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 876)) + 4) = r2;
    r1 = 0x060A50EEu;
    r3 = r4;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    goto L0824a010;
    return r0;
}
