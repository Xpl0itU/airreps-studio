/*
 * app_fn_08270ac8 -- S865 CM4, span 1460.
 *
 * Task FA2: full-chain PASS at full coverage.
 * std PASS (128 seeded cases, 128 completed); gen 145
 * compared, gen2 90 compared, bespoke 33 compared
 * (HAND 30 in verify_ej.py), zero failures, 90/90
 * basic blocks covered on the original.
 * A two-level message dispatch: level 1 on entry r1
 * against a constant cascade (0x0c001009 / 0x0c00203a
 * / 0x0c000c7a / 0x0c001005 / 0x0c000c03 / 0x0c00fd53
 * / 0x0c002002) reading payload bytes from the entry
 * r3 buffer; level 2 on the halfword the callee at
 * 0x08296abc writes into its stack buffer (modelled
 * with register-relative writes and per-occurrence
 * returns 2 / 1 / other steering the three tail arms,
 * a second occurrence returning 2 closing the
 * loop-back cases). Class: coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd630(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08270ac4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827117c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271234(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271f68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08277cac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082819c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281a7a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283290(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296abc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082972be(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082972cc(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_08270ac8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08270ac8;
L08270ac8:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r3;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r1;
    *(volatile uint16_t *)((_frame + 950)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r2;
    r3 = r1;
    r7 = r0;
    r1 = 0x0604B122u;
    r0 = 0x0830F803u;
    r4 = r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = r6;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (r7 == 0) goto L08270b2c;
L08270af0:
    r1 = 0x0604B0DEu;
    r0 = 0x0830F803u;
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r0 = ext_08283290(r0, r1, r2, r3);
    r2 = 0x060D5497u;
    r3 = 0x0241u;
    r1 = r2 + 0x0000004Bu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r3 = 0x1424142Cu;
    r1 = 0x03FFFFF1u;
    r0 = 0x24000003u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000030u;
    *(volatile uint8_t *)((_frame + 968)) = (uint8_t)r3;
    r0 = ext_08272104(r0, r1, r2, r3);
    r4 = r0;
L08270b24:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08270b2c:
    r1 = 0x0604B47Du;
    r0 = 0x0830F803u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x0C001009u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08270c9c;
L08270b3c:
    if ((fC && !fZ)) goto L08270c0a;
L08270b3e:
    r3 = r3 - 0x0000038Fu;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08270d0a;
L08270b48:
    r3 = r3 + 0x0000038Bu;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08270c7e;
L08270b52:
    r3 = r3 - 0x00000402u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08270c4a;
L08270b5a:
    r4 = (r4 & ~0xEE000000u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08270b24;
L08270b60:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0604B0BAu;
    r0 = 0x0830F803u;
    r5 = 0x08270AC9u;
    r8 = 0x14208694u;
    r9 = 0x0604B090u;
    r6 = 0x0830F803u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 963)) = (uint32_t)r4;
L08270b7e:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000028u;
    r0 = ext_08296abc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    if (!fZ) goto L08270d2a;
L08270b90:
    r0 = ext_081fd798(r0, r1, r2, r3);
    r4 = 0x14241518u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint32_t)r5;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 302)) = (uint8_t)r2;
    if (r5 != 0) goto L08270bb2;
L08270ba2:
    r2 = 0x060D5787u;
    r3 = 0x0215u;
    r1 = r2 + 0x0000004Bu;
    r0 = r5;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08270bb2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 302));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08270bca;
L08270bba:
    r2 = 0x060D581Cu;
    r3 = 0x0216u;
    r1 = r2 + 0x0000004Bu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08270bca:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 302));
    r1 = 0x0604B177u;
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x0830BD86u;
    r1 = 0x1424152Cu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint16_t *)((_frame + 972)) = (uint16_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000030u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r0 = ext_082819c4(r0, r1, r2, r3);
    r3 = 0x1424142Cu;
    r0 = 0x24000001u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000030u;
    r0 = ext_08272104(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_082972be(r0, r1, r2, r3);
    goto L08270b24;
L08270c0a:
    r3 = 0x0C00203Au;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08270cde;
L08270c10:
    r3 = r3 + 0x0000DD00u;
    { uint64_t _s = (uint64_t)(r3) + (0x00000019u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000019u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08270c68;
L08270c1a:
    r3 = r3 - 0x0000DD00u;
    { int64_t _d = (int64_t)(r3) - (0x00000051u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000051u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08270b5a;
L08270c24:
    r6 = 0x14241518u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 10)) = (uint16_t)r3;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 12)) = (uint16_t)r2;
    r1 = r2 & 0xFFFFu;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r1;
    r0 = 0x0830F803u;
    r1 = 0x0604B362u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 10));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08270b5a;
L08270c44:
    r0 = ext_0826bab0(r0, r1, r2, r3);
    goto L08270b5a;
L08270c4a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    if (r3 == 0) goto L08270c5e;
L08270c4e:
    r2 = 0x060D5500u;
    r3 = 0x00000178u;
    r1 = r2 + 0x0000004Bu;
    r0 = r7;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08270c5e:
    r0 = ext_08270ac4(r0, r1, r2, r3);
    r0 = ext_08277cac(r0, r1, r2, r3);
    goto L08270b5a;
L08270c68:
    r3 = 0x14241518u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 303)) = (uint8_t)r7;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08270b5a;
L08270c76:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 303)) = (uint8_t)r2;
    goto L08270b5a;
L08270c7e:
    r2 = 0x14241518u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 6)) = (uint16_t)r3;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint16_t)r1;
    r0 = r1 & 0xFFFFu;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r0;
    r1 = 0x0604B31Du;
    r0 = 0x0830F803u;
    r3 = r3 & 0xFFFFu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    goto L08270b5a;
L08270c9c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    if (r3 == 0) goto L08270cb0;
L08270ca0:
    r2 = 0x060D55A3u;
    r3 = 0x000001DCu;
    r1 = r2 + 0x0000004Bu;
    r0 = r7;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08270cb0:
    { uint64_t _s = (uint64_t)(r5) + (0x00000007u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000007u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x1424152Cu;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = 0x14241518u;
    r1 = 0x0604B26Bu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 21));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 22));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 23));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 24));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 25));
    r0 = 0x0830F803u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    goto L08270b5a;
L08270cde:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    if (r3 == 0) goto L08270cf2;
L08270ce2:
    r2 = 0x060D564Du;
    r3 = 0x01F7u;
    r1 = r2 + 0x0000004Bu;
    r0 = r7;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08270cf2:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    r2 = 0x14241518u;
    r1 = 0x0604B1BCu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 310)) = (uint16_t)r3;
    r0 = 0x0830F803u;
    r3 = r3 & 0xFFFFu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    goto L08270b5a;
L08270d0a:
    r0 = r5;
    r0 = ext_08281a7a(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08270b5a;
L08270d16:
    r3 = 0x14241424u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08270b5a;
L08270d20:
    r1 = r7;
    r0 = r7;
    r0 = ext_0827117c(r0, r1, r2, r3);
    goto L08270b5a;
L08270d2a:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)((_frame + 960));
    r1 = r9;
    r0 = r6;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 963));
    if (r2 != 0) goto L08270d6e;
L08270d3e:
    r3 = *(volatile uint16_t *)((_frame + 960));
    r1 = 0x0C7Au;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08270f82;
L08270d4c:
    if ((fC && !fZ)) goto L08270e48;
L08270d4e:
    r2 = 0x0C45u;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08270f58;
L08270d58:
    if ((fC && !fZ)) goto L08270daa;
L08270d5a:
    r2 = 0x0C13u;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08270f60;
L08270d64:
    r2 = 0x0C24u;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08270f78;
L08270d6e:
    r3 = *(volatile uint16_t *)((_frame + 960));
    r2 = 0x0C01u;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08271038;
L08270d7c:
    if ((fC && !fZ)) goto L08270ff2;
L08270d80:
    r2 = 0x080Fu;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827100c;
L08270d8a:
    r5 = 0x08270AC9u;
L08270d8c:
    r1 = 0x0604B034u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827103c;
L08270d9e:
    r2 = 0x08270AC9u;
    r1 = 0xEE000001u;
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000028u;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    goto L08270b24;
L08270daa:
    r2 = 0x0C56u;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08270fae;
L08270db4:
    r2 = 0x0C6Du;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08270d6e;
L08270dbc:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 962)) = (uint8_t)r3;
    r3 = 0x0832C344u;
    goto L08270e6c;
L08270e48:
    r1 = 0xFC67u;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08270fcc;
L08270e52:
    if ((fC && !fZ)) goto L08270e72;
L08270e54:
    r2 = 0x2001u;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08270f3e;
L08270e5c:
    r2 = 0x2005u;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08270d6e;
L08270e64:
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 962)) = (uint8_t)r3;
    r3 = 0x14241532u;
L08270e6c:
    *(volatile uint32_t *)((_frame + 963)) = (uint32_t)r3;
    goto L08270d6e;
L08270e72:
    r2 = 0xFDA0u;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08270e8c;
L08270e7a:
    r2 = 0xFDBBu;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08270e8c;
L08270e82:
    r2 = 0xFC79u;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08270d6e;
L08270e8c:
    r3 = 0x0832C336u;
    r2 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000030u;
    r10 = r3 + 0x00000008u;
    lr_ = r2;
L08270e96:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r12 = r2;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r12 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r12 + 4) = r1;
    r12 += 8;
    { uint64_t _s = (uint64_t)(r3) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r10)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r12;
    if (!fZ) goto L08270e96;
L08270ea8:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12)) = (uint32_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + 4)) = (uint8_t)r3;
    r0 = 0x142086A2u;
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = lr_;
    r0 = ext_08283808(r0, r1, r2, r3);
    r10 = r0;
    if (r0 != 0) goto L08270f02;
L08270ec2:
    r1 = 0x14208695u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd630(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
    r1 = 0x060465C7u;
    r0 = r6;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r1 = 0x14208695u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08271f68(r0, r1, r2, r3);
    r1 = 0x0604655Cu;
    r11 = r0;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08270f02;
L08270ef2:
    r2 = 0x060D5712u;
    r3 = 0x00000298u;
    r1 = r2 + 0x0000004Bu;
    r0 = r10;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08270f02:
    r3 = *(volatile uint16_t *)((_frame + 960));
    r2 = 0xFC79u;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08270fb8;
L08270f0e:
    r3 = 0x142086A2u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint8_t *)((_frame + 952)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6));
    *(volatile uint8_t *)((_frame + 953)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    *(volatile uint8_t *)((_frame + 954)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    *(volatile uint8_t *)((_frame + 955)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    *(volatile uint8_t *)((_frame + 957)) = (uint8_t)r3;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 962)) = (uint8_t)r3;
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r2;
    r3 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000020u;
    goto L08270e6c;
L08270f3e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    _res = (r3 & 0x00000008u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x14208687u;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = 0x000000FFu;
    }
    if (!fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r2;
    }
    if (!fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r2;
    }
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 962)) = (uint8_t)r2;
    goto L08270e6c;
L08270f58:
    r3 = 0x14241518u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 432));
    goto L08270e6c;
L08270f60:
    r3 = 0x14241518u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 432));
    { uint64_t _s = (uint64_t)(r0) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 963)) = (uint32_t)r0;
    r0 = ext_081cb184(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint8_t *)((_frame + 962)) = (uint8_t)r0;
    goto L08270d6e;
L08270f78:
    r3 = 0x14241518u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 432));
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L08270e6c;
L08270f82:
    r0 = ext_082972cc(r0, r1, r2, r3);
    if (r0 == 0) goto L08270f92;
L08270f88:
    r3 = 0x14241518u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 352));
    r0 = (r3 >> 5) & 0x00000001u;
L08270f92:
    r2 = 0x14241424u;
    *(volatile uint32_t *)((_frame + 963)) = (uint32_t)r2;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r0;
    *(volatile uint8_t *)((_frame + 962)) = (uint8_t)r1;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08270d6e;
L08270fa6:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08271234(r0, r1, r2, r3);
    goto L08270d6e;
L08270fae:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 962)) = (uint8_t)r3;
    r3 = 0x14208690u;
    goto L08270e6c;
L08270fb8:
    r2 = 0xFDBBu;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08270d6e;
L08270fc2:
    r3 = 0x0000000Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 962)) = (uint8_t)r3;
    r3 = 0x142086A2u;
    goto L08270e6c;
L08270fcc:
    r0 = 0x14241518u;
    r3 = 0x14241428u;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 352));
    *(volatile uint32_t *)((_frame + 963)) = (uint32_t)r3;
    r0 = sh_lsl(r0, 0x0000001Bu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = 0x00000003u;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r0 = 0x00000004u;
    }
    if (!fN) {
        r2 = 0x00000001u;
    }
    *(volatile uint8_t *)((_frame + 962)) = (uint8_t)r1;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r0;
    }
    if (fN) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r1;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r2;
    goto L08270d6e;
L08270ff2:
    r2 = 0xFC7Au;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08271038;
L08270ffa:
    r5 = 0x08270AC9u;
    r3 = (r3 & ~0x00000004u);
    r2 = 0x2001u;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r5 = 0x00000000u;
    }
    goto L08270d8c;
L0827100c:
    r10 = 0x14241518u;
    r1 = 0x0604B05Fu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 448));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 448));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08270d8c;
L08271028:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 950)) = (uint16_t)r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000001Eu;
    *(volatile uint32_t *)((_frame + 963)) = (uint32_t)r3;
    goto L08270d8c;
L08271038:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08270d8c;
L0827103c:
    r2 = r5;
    r1 = 0xEE000000u;
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000028u;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08270b7e;
L08271050:
    r2 = *(volatile uint16_t *)((_frame + 960));
    r3 = 0x0C7Au;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827106a;
L0827105c:
    r3 = 0x14241424u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L0827106a;
L08271062:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    r0 = ext_0827117c(r0, r1, r2, r3);
L0827106a:
    r3 = *(volatile uint16_t *)((_frame + 960));
    r1 = 0x0604AFE7u;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_081fc310(r0, r1, r2, r3);
    goto L08270b7e;
    return r0;
}
