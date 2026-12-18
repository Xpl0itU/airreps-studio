/*
 * app_fn_08231a50 -- S865 CM4, span 1256.
 *
 * Task FA: full-chain PASS at full coverage.
 * std PASS (32 seeded cases, 16 completed); gen
 * 74 compared, gen2 32 compared, bespoke 17
 * compared (CQ 5 + HAND 12 in verify_ej.py),
 * zero failures, 88/88 basic blocks covered on
 * the original. Config loader: the object lives
 * in scratch ([arg0] = name string, [arg0+0x10]
 * = type byte); ext_0822adc0 buffer and the
 * ext_081cb184 name length (0, else the fold loop
 * at 0x08231b06 never completes) are modelled;
 * type 0 runs the ext_081e2c0c / ext_081e2c78
 * section loop (declared writes form the section
 * length); type 2 selects the ext_081e2dd8 /
 * ext_081e2e30 loop, the comma-split parse
 * (ext_083063e4 to string offsets, ext_081e5dd4)
 * or the ext_083064a6 == 0 chain of
 * ext_083064d4 / ext_08305484 / ext_08306434
 * arms (occurrence lists are path-relative: on
 * the 0x08231e28 path the first ext_083064d4
 * call is the one at 0x08231e5e). Class:
 * coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e2c0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e2c78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e2cfc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e2dd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e2e30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e2f3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e5dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822adc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822adda(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822b1f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823183c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08231880(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08231964(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823197c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082319cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305484(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083063e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830640e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306434(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306458(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083064a6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083064d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_08231a50(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08231a50;
L08231a50:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    r2 = 0x000000FCu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 448) + 0x0000011Cu;
    *(volatile uint32_t *)((_frame + 728)) = (uint32_t)r5;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = 0x00000408u;
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = ext_0822adc0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08231a8e;
L08231a78:
    r2 = r0;
    r1 = 0x0609365Du;
    r0 = 0x083390E8u;
    r0 = ext_08309e10(r0, r1, r2, r3);
    r0 = 0xFFFFFFFFu;
L08231a86:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08231a8e:
    r2 = 0x00000408u;
    r1 = r5;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r6 = 0x08338561u;
    r2 = 0x000000FFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 448) + 0x00000118u;
    r0 = ext_08306458(r0, r1, r2, r3);
L08231aa4:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = r5 & 0xFFu;
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08231b06;
L08231ab0:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 16));
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08231bf6;
L08231ab8:
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08231b1e;
L08231abc:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08231f2a;
L08231ac2:
    r8 = 0x0830AA45u;
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r8 + 0x0000000Au;
    r10 = r8 + 0x0000000Fu;
L08231ad0:
    { int64_t _d = (int64_t)(r6) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000010u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08231b3c;
L08231ad4:
    if (r5 == 0) goto L08231ae6;
L08231ad6:
    r0 = 0x0830AA58u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x0830AA58u;
    r2 = r0;
L08231ae0:
    r0 = r4;
    r0 = ext_0830640e(r0, r1, r2, r3);
L08231ae6:
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
L08231af0:
    r3 = 0x00000040u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08231af2:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
L08231af6:
    r0 = r4;
    r0 = ext_0822b1f4(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0822adda(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08231a86;
L08231b06:
    r3 = (uint32_t)(uintptr_t)(_frame + 448) + 0x00000118u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r2));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r6));
    r1 = (r1 & 0x00000003u);
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 448) + 0x00000118u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = r3 - 0x00000020u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r2)) = (uint8_t)r3;
    goto L08231aa4;
L08231b1e:
    r1 = 0x0830A8ADu;
    r2 = 0x00000198u;
    r0 = r4;
    r0 = ext_08306458(r0, r1, r2, r3);
    r3 = 0x00000040u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08231b2c:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    goto L08231af6;
L08231b3c:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x000000F0u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 448) + 0x00000028u;
    r7 = r6 & 0xFFu;
    *(volatile uint32_t *)((_frame + 472)) = (uint32_t)r1;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 448) + 0x00000018u;
    r0 = r7;
    r0 = ext_081e2c0c(r0, r1, r2, r3);
    r3 = r0;
    if (r0 == 0) goto L08231b6a;
L08231b56:
    r2 = *(volatile uint32_t *)((_frame + 472));
    r1 = 0x060936ABu;
    r0 = 0x083390E8u;
    *(volatile uint32_t *)((_frame + 448)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 448)) + 4) = r2;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
L08231b66:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L08231ad0;
L08231b6a:
    r1 = (uint32_t)(uintptr_t)(_frame + 448) + 0x00000028u;
    r0 = r7;
    r0 = ext_081e2c78(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 472));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08231b66;
L08231b78:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08231b66;
L08231b7c:
    r5 = (uint32_t)(uintptr_t)(_frame + 448) + 0x00000028u;
    r7 = r0;
L08231b80:
    r3 = *(volatile uint32_t *)((_frame + 472));
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = r5 + 0x00000018u;
    if (!fC) goto L08231b8e;
L08231b8a:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08231b66;
L08231b8e:
    r0 = r8;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = r8;
    r2 = r0;
    r0 = r4;
    r0 = ext_0830640e(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r1;
    *(volatile uint32_t *)((_frame + 460)) = (uint32_t)r1;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 460));
    r2 = r0;
    r0 = r4;
    r0 = ext_0830640e(r0, r1, r2, r3);
    r0 = r9;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = r9;
    r2 = r0;
    r0 = r4;
    r0 = ext_0830640e(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 448) + 0x0000001Cu;
    r0 = r6;
    r0 = ext_0823183c(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 448) + 0x0000001Cu;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r0)) = (uint8_t)r3;
    r0 = r1;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 448) + 0x0000001Cu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0830640e(r0, r1, r2, r3);
    r0 = r10;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = r10;
    r2 = r0;
    r0 = r4;
    r0 = ext_0830640e(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r5 = r11;
    goto L08231b80;
L08231bf6:
    r1 = 0x08314107u;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 448) + 0x00000118u;
    r0 = ext_08306434(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08231cee;
L08231c04:
    r10 = 0x06093704u;
    r11 = 0x083390E8u;
    r8 = 0x0830AA45u;
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
L08231c14:
    { int64_t _d = (int64_t)(r5) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000010u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08231c2a;
L08231c18:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08231ae6;
L08231c1e:
    r0 = 0x08314112u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x08314112u;
    r2 = r0;
    goto L08231ae0;
L08231c2a:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x000000F0u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 448) + 0x00000028u;
    r9 = r5 & 0xFFu;
    *(volatile uint32_t *)((_frame + 472)) = (uint32_t)r1;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 448) + 0x00000018u;
    r0 = r9;
    r0 = ext_081e2dd8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 472));
    r7 = r0;
    *(volatile uint32_t *)((_frame + 448)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 448)) + 4) = r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
    r1 = r10;
    r0 = r11;
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r7 != 0) goto L08231c7e;
L08231c58:
    r1 = (uint32_t)(uintptr_t)(_frame + 448) + 0x00000028u;
    r0 = r9;
    r0 = ext_081e2e30(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 472));
    if (r3 == 0) goto L08231c7e;
L08231c64:
    if (r0 != 0) goto L08231c7e;
L08231c66:
    r7 = 0x0830AA4Fu;
    r6 = (uint32_t)(uintptr_t)(_frame + 448) + 0x00000028u;
    r3 = r0;
    r9 = r7 + 0x00000005u;
L08231c70:
    r2 = r6 + 0x00000018u;
    *(volatile uint32_t *)((_frame + 460)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 472));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08231c82;
L08231c7c:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08231c7e:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L08231c14;
L08231c82:
    r0 = r8;
    *(volatile uint32_t *)((_frame + 468)) = (uint32_t)r3;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = r8;
    r2 = r0;
    r0 = r4;
    r0 = ext_0830640e(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r1;
    *(volatile uint32_t *)((_frame + 464)) = (uint32_t)r1;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 464));
    r2 = r0;
    r0 = r4;
    r0 = ext_0830640e(r0, r1, r2, r3);
    r0 = r7;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = r7;
    r2 = r0;
    r0 = r4;
    r0 = ext_0830640e(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 448) + 0x0000001Cu;
    r0 = r5;
    r0 = ext_0823183c(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 448) + 0x0000001Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r0)) = (uint8_t)r2;
    r0 = r1;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 448) + 0x0000001Cu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0830640e(r0, r1, r2, r3);
    r0 = r9;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = r9;
    r2 = r0;
    r0 = r4;
    r0 = ext_0830640e(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 468));
    r6 = *(volatile uint32_t *)((_frame + 460));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L08231c70;
L08231cee:
    r1 = 0x0831411Fu;
    r0 = (uint32_t)(uintptr_t)(_frame + 448) + 0x00000118u;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08231db8;
L08231cfc:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r1 = 0x0000002Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083063e4(r0, r1, r2, r3);
    if (r0 != 0) goto L08231d0a;
L08231d06:
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08231af2;
L08231d0a:
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r1 = 0x0000002Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_083063e4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08231d06;
L08231d18:
    r5 = r0;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r7;
    r5 += 1;
    r1 = 0x0000002Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_083063e4(r0, r1, r2, r3);
    if (r0 == 0) goto L08231d82;
L08231d2a:
    r3 = r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r7;
    r3 += 1;
L08231d30:
    r0 = 0x2401u;
L08231d34:
    r1 = r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r3 += 1;
    { int64_t _d = (int64_t)(r2) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Du)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08231d34;
L08231d3e:
    r2 = r0 >> (r2 & 0xFFu);
    r2 = sh_lsl(r2, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08231d34;
L08231d46:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r3;
    r0 = r6;
    r0 = ext_081cb184(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Fu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08231d06;
L08231d54:
    r0 = r6;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = r6;
    r2 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 448) + 0x00000028u;
    r0 = ext_08306458(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 448) + 0x0000001Cu;
    r0 = r5;
    r0 = ext_081e5dd4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 476));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08231d06;
L08231d74:
    { int64_t _d = (int64_t)(r0) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000005u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08231d06;
L08231d78:
    r1 = r0 & 0xFFu;
    r0 = (uint32_t)(uintptr_t)(_frame + 448) + 0x00000028u;
    r0 = ext_08231880(r0, r1, r2, r3);
    goto L08231af0;
L08231d82:
    r3 = r5;
    goto L08231d30;
L08231db8:
    r0 = 0x0831412Bu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x0831412Bu;
    r2 = r0;
    r0 = r8;
    r0 = ext_08306434(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L08231e28;
L08231dcc:
    r1 = 0x083153CDu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = ext_083064d4(r0, r1, r2, r3);
    r0 = r5;
    r1 = 0x083153CDu;
    r0 = ext_083064d4(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L08231de6;
L08231de0:
    r0 = ext_08305484(r0, r1, r2, r3);
    r5 = r0;
L08231de6:
    r1 = 0x083153CDu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083064d4(r0, r1, r2, r3);
    if (r0 == 0) goto L08231e16;
L08231df0:
    r0 = ext_08305484(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08231e10;
L08231df8:
    r5 = r5 & 0xFFu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000005u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_081e2f3c(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08231e08:
    r0 = r5;
    r0 = ext_081e2f3c(r0, r1, r2, r3);
    goto L08231af0;
L08231e10:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08231af0;
L08231e16:
    r5 = r5 & 0xFFu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_081e2f3c(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08231e08;
L08231e28:
    r1 = 0x08314137u;
    r0 = (uint32_t)(uintptr_t)(_frame + 448) + 0x00000118u;
    r0 = ext_083064a6(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08231d06;
L08231e36:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08231d06;
L08231e3e:
    r0 = r5;
    r0 = ext_081cb184(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08231d06;
L08231e4a:
    r0 = 0x083153CDu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08231d06;
L08231e56:
    r0 = r5;
    r1 = 0x083153CDu;
    r8 = 0x083153CDu;
    r0 = ext_083064d4(r0, r1, r2, r3);
    r7 = (uint32_t)(uintptr_t)(_frame + 448) + 0x00000028u;
    r5 = r0;
L08231e66:
    if (r5 != 0) goto L08231ea6;
L08231e68:
    r9 = 0x08312F05u;
    r10 = 0x0832D80Cu;
    r11 = 0x0832D822u;
    r0 = ext_082319cc(r0, r1, r2, r3);
    r8 = 0x00000001u;
    *(volatile uint32_t *)((_frame + 460)) = (uint32_t)r5;
L08231e7e:
    { int64_t _d = (int64_t)(r6) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r8)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08231eb8;
L08231e82:
    r6 = 0x0609375Cu;
    r7 = 0x083390E8u;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08231e88:
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08231af0;
L08231e8e:
    r0 = r5 & 0xFFu;
    r0 = ext_0823197c(r0, r1, r2, r3);
    if (r0 == 0) goto L08231ea2;
L08231e96:
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = r7;
    r0 = ext_08309e10(r0, r1, r2, r3);
L08231ea2:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L08231e88;
L08231ea6:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + (r6 << 2))) = (uint32_t)r5;
    r1 = r8;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083064d4(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r5 = r0;
    goto L08231e66;
L08231eb8:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    if (r0 != 0) goto L08231ed8;
L08231ec6:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    r0 = ext_08305484(r0, r1, r2, r3);
    r3 = r0 & 0xFFu;
    *(volatile uint32_t *)((_frame + 460)) = (uint32_t)r3;
L08231ed0:
    r8 = r8 + 0x00000001u;
    { uint64_t _s = (uint64_t)(r7) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L08231e7e;
L08231ed8:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r10;
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08231ec6;
L08231ee6:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r11;
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08231ec6;
L08231ef4:
    r1 = 0x08321F67u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08231ec6;
L08231f02:
    r1 = 0x08313B8Au;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08231ec6;
L08231f10:
    r0 = r5;
    r1 = 0x0000000Du;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08231964(r0, r1, r2, r3);
    r0 = r5;
    r1 = 0x0000000Au;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08231964(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 460));
    r1 = r5;
    r0 = ext_081e2cfc(r0, r1, r2, r3);
    goto L08231ed0;
L08231f2a:
    r1 = 0x0830AA75u;
    r2 = 0x00000009u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08306458(r0, r1, r2, r3);
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08231b2c;
    return r0;
}
