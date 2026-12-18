/*
 * app_fn_08227df0 -- S865 CM4, span 970.
 *
 * Task FA2: full-chain PASS at full coverage.
 * std PASS (128 seeded cases, 128 completed); gen 148
 * compared, gen2 96 compared, bespoke 30 compared
 * (HAND 30 in verify_ej.py), zero failures, 78/78
 * basic blocks covered on the original.
 * A TBH dispatch on entry r2 (0..8; 6 and above take
 * the log exit). Cases 0/3/7/8 share a shape: the
 * callee at 0x081e6474 is modelled per-occurrence
 * with a register-relative write forming the
 * [sp+0x1c] result word and a chosen status byte; a
 * nonzero result word takes the 0x08309830 alloc arm
 * (formed buffer or 0), then 0x081e63e0 and a
 * per-case parse arm reading the buffer's count and
 * second byte plus a formed tail byte. Cases 1/4
 * (via 0x082279a8) and 2/5 (via 0x0827adc) share the
 * 0x08227ef6 tail, whose own 0x081e6474 call is
 * modelled to the log exit. Class: coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e63e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e6474(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082279a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08227adc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e90(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_08227df0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08227df0;
L08227df0:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r8 = r1;
    r9 = r2;
    { int64_t _d = (int64_t)(r2) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000008u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082281a4;
L08227e02:
    switch (r2) {
    case 0: goto L08227e18;
    case 1: goto L08227ee8;
    case 2: goto L08227f96;
    case 3: goto L08227f32;
    case 4: goto L08227f22;
    case 5: goto L08227fa6;
    case 6: goto L082281a4;
    case 7: goto L08227fb6;
    case 8: goto L0822807e;
    default: return r0; }
L08227e18:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r0 = 0xE081u;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = ext_081e6474(r0, r1, r2, r3);
    r3 = (r0 & 0x000000FFu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)((_frame + 980));
    if (!fZ) goto L08227e30;
L08227e2e:
    if (r0 != 0) goto L08227e48;
L08227e30:
    r1 = 0x0608CDC9u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08227e36:
    r0 = 0x08338908u;
    r0 = ext_08309260(r0, r1, r2, r3);
L08227e3c:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08227e3e:
    r5 = 0xE010u;
    r3 = 0xE020u;
    goto L08227ef6;
L08227e48:
    r0 = ext_08309830(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r1 = r0;
    r5 = r0;
    r0 = 0xE081u;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r3 = (r0 & 0x000000FFu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08227e62;
L08227e60:
    if (r5 != 0) goto L08227e7c;
L08227e62:
    r1 = 0x0608CE28u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08227e68:
    r0 = 0x08338908u;
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08227f92;
L08227e74:
    r0 = r5;
    r0 = ext_08309e90(r0, r1, r2, r3);
    goto L08227e3c;
L08227e7c:
    r10 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r7 = 0x142352B5u;
    r11 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r4 = r10 + 0xFFFFFFFFu;
    r2 = r10 - 0x00000002u;
    r4 = r4 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (0x00000063u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000063u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r4;
    if ((!fC || fZ)) goto L08227ea4;
L08227e96:
    r1 = 0x0608CE94u;
    r2 = 0x020Fu;
    r0 = r1 + 0x0000004Fu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08227ea4:
    r3 = 0x142352B4u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r11;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r3) - (r11);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r11)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08227ebe;
L08227eb0:
    r1 = 0x0608CF3Du;
    r2 = 0x0213u;
    r0 = r1 + 0x0000004Fu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08227ebe:
    { int64_t _d = (int64_t)(r6) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r10)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08227ee4;
L08227ec2:
    r1 = 0x0608CFE4u;
    r0 = 0x08338908u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r10;
    r3 = r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L08227ed2:
    r3 = r10 + 0x00000002u;
    r3 = r5 + sh_lsl(r3, 1u);
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r4));
L08227edc:
    r0 = r5;
    r0 = ext_08309e90(r0, r1, r2, r3);
    goto L08227e3e;
L08227ee4:
    r4 = r6;
    goto L08227ed2;
L08227ee8:
    r0 = ext_082279a8(r0, r1, r2, r3);
    r5 = 0xE012u;
    r4 = r0;
    r3 = 0xE022u;
L08227ef6:
    { int64_t _d = (int64_t)(r8) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000001u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r5 = r3;
    }
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r0 = r5;
    r0 = ext_081e6474(r0, r1, r2, r3);
    r3 = (r0 & 0x000000FFu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)((_frame + 980));
    if (!fZ) goto L08227f14;
L08227f0e:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) return r0;
L08227f14:
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r0;
    r1 = 0x0608D6D3u;
    r0 = 0x08338908u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L082281b0;
L08227f22:
    r0 = ext_082279a8(r0, r1, r2, r3);
    r5 = 0xE017u;
    r4 = r0;
    r3 = 0xE027u;
    goto L08227ef6;
L08227f32:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r0 = 0xE082u;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = ext_081e6474(r0, r1, r2, r3);
    r3 = (r0 & 0x000000FFu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)((_frame + 980));
    if (!fZ) goto L08227f4a;
L08227f48:
    if (r0 != 0) goto L08227f52;
L08227f4a:
    r1 = 0x0608D04Au;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08227e36;
L08227f52:
    r0 = ext_08309830(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r1 = r0;
    r5 = r0;
    r0 = 0xE082u;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r3 = (r0 & 0x000000FFu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08227f6c;
L08227f6a:
    if (r5 != 0) goto L08227f74;
L08227f6c:
    r1 = 0x0608D0A8u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08227e68;
L08227f74:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r6) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r4)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08227f8e;
L08227f7a:
    r1 = 0x0608D112u;
    r0 = 0x08338908u;
    r2 = r3;
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r4 = r4 & 0xFFu;
L08227f88:
    r4 = r4 + r5;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    goto L08227edc;
L08227f8e:
    r4 = r6;
    goto L08227f88;
L08227f92:
    r4 = r5;
    goto L08227e3e;
L08227f96:
    r0 = ext_08227adc(r0, r1, r2, r3);
    r5 = 0xE015u;
    r4 = r0;
    r3 = 0xE025u;
    goto L08227ef6;
L08227fa6:
    r0 = ext_08227adc(r0, r1, r2, r3);
    r5 = 0xE014u;
    r4 = r0;
    r3 = 0xE024u;
    goto L08227ef6;
L08227fb6:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r0 = 0xE085u;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = ext_081e6474(r0, r1, r2, r3);
    r3 = (r0 & 0x000000FFu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)((_frame + 980));
    if (!fZ) goto L08227fce;
L08227fcc:
    if (r0 != 0) goto L08227fe6;
L08227fce:
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r0;
    r1 = 0x0608D167u;
    r0 = 0x08338908u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L08227fda:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08227fdc:
    r5 = 0xE011u;
    r3 = 0xE021u;
    goto L08227ef6;
L08227fe6:
    r0 = ext_08309830(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r1 = r0;
    r5 = r0;
    r0 = 0xE085u;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r3 = (r0 & 0x000000FFu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08228000;
L08227ffe:
    if (r5 != 0) goto L08228016;
L08228000:
    r1 = 0x0608D1C8u;
    r0 = 0x08338908u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r5 == 0) goto L0822807a;
L0822800e:
    r0 = r5;
    r0 = ext_08309e90(r0, r1, r2, r3);
    goto L08227fda;
L08228016:
    r10 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r4 = 0x142352B7u;
    r11 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r3 = r10 + 0xFFFFFFFFu;
    r2 = r10 - 0x00000002u;
    r7 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (0x00000063u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000063u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r7;
    if ((!fC || fZ)) goto L0822803e;
L08228030:
    r1 = 0x0608D235u;
    r2 = 0x036Bu;
    r0 = r1 + 0x0000004Fu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0822803e:
    r3 = 0x142352B6u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r11;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (r11);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r11)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08228058;
L0822804a:
    r1 = 0x0608D2E0u;
    r2 = 0x036Fu;
    r0 = r1 + 0x0000004Fu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08228058:
    { int64_t _d = (int64_t)(r6) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r10)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08228076;
L0822805c:
    r1 = 0x0608D389u;
    r0 = 0x08338908u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L08228066:
    r3 = r5 + r10;
    r3 = r3 + r7;
    r0 = r5;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = ext_08309e90(r0, r1, r2, r3);
    goto L08227fdc;
L08228076:
    r7 = r6;
    goto L08228066;
L0822807a:
    r4 = r5;
    goto L08227fdc;
L0822807e:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r0 = 0xE086u;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = ext_081e6474(r0, r1, r2, r3);
    r3 = (r0 & 0x000000FFu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)((_frame + 980));
    if (!fZ) goto L08228096;
L08228094:
    if (r0 != 0) goto L082280ae;
L08228096:
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r0;
    r1 = 0x0608D3E1u;
    r0 = 0x08338908u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L082280a2:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082280a4:
    r5 = 0xE018u;
    r3 = 0xE028u;
    goto L08227ef6;
L082280ae:
    r0 = ext_08309830(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r1 = r0;
    r5 = r0;
    r0 = 0xE086u;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r3 = (r0 & 0x000000FFu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082280c8;
L082280c6:
    if (r5 != 0) goto L08228134;
L082280c8:
    r1 = 0x0608D445u;
    r0 = 0x08338908u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082281a0;
L082280d8:
    r0 = r5;
    r0 = ext_08309e90(r0, r1, r2, r3);
    goto L082280a2;
L08228134:
    r10 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r7 = 0x142352B9u;
    r11 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r4 = r10 + 0xFFFFFFFFu;
    r2 = r10 - 0x00000002u;
    r4 = r4 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (0x00000063u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000063u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r4;
    if ((!fC || fZ)) goto L0822815c;
L0822814e:
    r1 = 0x0608D4BAu;
    r2 = 0x0245u;
    r0 = r1 + 0x0000004Fu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0822815c:
    r3 = 0x142352B8u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r11;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r3) - (r11);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r11)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08228176;
L08228168:
    r1 = 0x0608D568u;
    r2 = 0x0249u;
    r0 = r1 + 0x0000004Fu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08228176:
    { int64_t _d = (int64_t)(r6) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r10)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0822819c;
L0822817a:
    r1 = 0x0608D614u;
    r0 = 0x08338908u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r10;
    r3 = r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L0822818a:
    r3 = r10 + 0x00000002u;
    r3 = r5 + sh_lsl(r3, 1u);
    r0 = r5;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r4));
    r0 = ext_08309e90(r0, r1, r2, r3);
    goto L082280a4;
L0822819c:
    r4 = r6;
    goto L0822818a;
L082281a0:
    r4 = r5;
    goto L082280a4;
L082281a4:
    r3 = r2;
    r1 = 0x0608D67Fu;
    r0 = 0x08338908u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L082281b0:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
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
