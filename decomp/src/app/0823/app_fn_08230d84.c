/*
 * app_fn_08230d84 -- S865 stock function at 0x08230d84.
 *
 * C conversion (Task EY, 2026-12-18) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, full chain, 2026-12-18): standard seeded differential PASS; generic directed corpora 148+96 compared, zero failures; bespoke 30 compared, zero failures (28 recovered CQ cases + 2 hand cases); block coverage 81/81.
 * The record sat at 75/81 through Task EX: the six residual blocks are the oversize-buffer tail, gated on a five-deep ext_083064a6 getter chain (first four returns 0 -- the fourth branches to the tail when zero; the fifth nonzero), ext_08230c5e nonzero, ext_081e7c14/ext_081e7b60 returning 0, and the size formed at 0x08230f82 from two callee out-parameters ([sp+0x40] and byte [sp+0x20]) the stub model never writes. steering_synth solved none of the six (the [sp+0x20] edge provenance is unknown to ObjAI). The hand cases in verify_ej.py (HAND 0x08230d84) form the chain as a call model and the two frame words as frame pokes (the record is FP-declared); an EY probe trace convicted an inverted reading of the fourth getter branch before the cases landed.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e58a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e6a38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e7454(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e7538(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e7654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e7730(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e7b60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e7c14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822adc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822adda(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822b1f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822b200(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08230b6e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08230bc2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08230bf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08230c26(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08230c5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08230c5e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08230cb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306458(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083064a6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306578(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308e80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a0c0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_08230d84(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08230d84;
L08230d84:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x000A0D2Cu;
    *(volatile uint32_t *)((_frame + 704)) = (uint32_t)r3;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r5 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000030u;
    *(volatile uint32_t *)((_frame + 696)) = (uint32_t)r7;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = 0x00000408u;
    *(volatile uint32_t *)((_frame + 716)) = (uint32_t)r7;
    r0 = ext_0822adc0(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08231246;
L08230db0:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 1028)) = (uint32_t)r7;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 1024)) = (uint16_t)r7;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08230e02;
L08230dbe:
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823122e;
L08230dc4:
    r0 = 0x08313D8Au;
    r0 = ext_081cb184(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000400u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000400u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08230df0;
L08230dd0:
    r2 = 0x000003FCu;
    r1 = 0x08313D8Au;
    *(volatile uint32_t *)((_frame + 700)) = (uint32_t)r2;
    r0 = r4;
    r0 = ext_08306458(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 700));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3)) = (uint8_t)r7;
L08230de2:
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L08230dea:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    goto L08230e48;
L08230df0:
    r0 = 0x08313D8Au;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x08313D8Au;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = r4;
    r0 = ext_08306458(r0, r1, r2, r3);
    goto L08230de2;
L08230e02:
    r1 = 0x08313FD3u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_083064a6(r0, r1, r2, r3);
    if (r0 == 0) goto L08230e50;
L08230e0c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000030u;
    r1 = r6;
    r0 = ext_08230c5e(r0, r1, r2, r3);
    if (r0 != 0) goto L08230e1c;
L08230e18:
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08230e4a;
L08230e1c:
    r3 = 0x03FEu;
    *(volatile uint32_t *)((_frame + 700)) = (uint32_t)r3;
    r0 = *(volatile uint32_t *)((_frame + 728));
    r1 = *(volatile uint32_t *)((uint8_t *)((_frame + 728)) + 4);
    r3 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000014u;
    r2 = r4;
    r0 = ext_081e6a38(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08230e18;
L08230e32:
    r3 = *(volatile uint32_t *)((_frame + 700));
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08230e36:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)((_frame + 700));
    r3 = r3 + r4;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)((_frame + 700));
    { uint64_t _s = (uint64_t)(r3) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L08230e44:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r3;
L08230e48:
    r3 = 0x00000040u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08230e4a:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    goto L08230f16;
L08230e50:
    r1 = 0x08313FDEu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_083064a6(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08230ec6;
L08230e5c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000030u;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08230c5e(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08230e18;
L08230e6a:
    r5 = *(volatile uint32_t *)((_frame + 736));
    r0 = r5;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = r0;
    r0 = r5;
    r0 = ext_08230bc2(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 700)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)((_frame + 740));
    r0 = ext_08230bf4(r0, r1, r2, r3);
    if (r0 != 0) goto L08230e90;
L08230e84:
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
L08230e8a:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    goto L08230f16;
L08230e90:
    r1 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000040u;
    r0 = *(volatile uint32_t *)((_frame + 740));
    r0 = ext_08230b6e(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0 & 0xFFFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    r1 = 0x0609345Bu;
    r0 = 0x0833928Cu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024));
    r2 = *(volatile uint32_t *)((_frame + 700));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08230e18;
L08230eb2:
    *(volatile uint32_t *)((_frame + 680)) = (uint32_t)r3;
    r0 = *(volatile uint32_t *)((_frame + 728));
    r1 = *(volatile uint32_t *)((uint8_t *)((_frame + 728)) + 4);
    r3 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000040u;
    r2 = r6;
    r0 = ext_081e7454(r0, r1, r2, r3);
L08230ec0:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08230dea;
L08230ec4:
    goto L08230e18;
L08230ec6:
    r1 = 0x08313FE9u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_083064a6(r0, r1, r2, r3);
    r7 = r0;
    if (r0 == 0) goto L08230ee8;
L08230ed2:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000030u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08230c5e(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08230e18;
L08230ee0:
    r0 = *(volatile uint32_t *)((_frame + 728));
    r0 = ext_08230c5c(r0, r1, r2, r3);
    goto L08230e48;
L08230ee8:
    r1 = 0x08313FF4u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_083064a6(r0, r1, r2, r3);
    r8 = r0;
    if (r0 == 0) goto L08230f32;
L08230ef4:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000010u;
    r1 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000018u;
    r0 = ext_08306578(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000010u;
    r1 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000018u;
    r0 = r7;
    r0 = ext_08306578(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L08230f1e;
L08230f0c:
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r7;
L08230f16:
    r0 = r4;
    r0 = ext_0822b1f4(r0, r1, r2, r3);
    goto L08231040;
L08230f1e:
    r1 = r0;
    r0 = r6;
    r0 = ext_081e58a4(r0, r1, r2, r3);
    r3 = 0x00000040u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r5;
    goto L08230f16;
L08230f32:
    r1 = 0x08313FFFu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_083064a6(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08231074;
L08230f40:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000030u;
    r1 = r6;
    r0 = ext_08230c5e(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08230e18;
L08230f50:
    r0 = *(volatile uint32_t *)((_frame + 728));
    r1 = *(volatile uint32_t *)((uint8_t *)((_frame + 728)) + 4);
    r2 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000020u;
    r0 = ext_081e7c14(r0, r1, r2, r3);
    if (r0 == 0) goto L08230f68;
L08230f5c:
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r8;
    goto L08230f16;
L08230f68:
    r0 = *(volatile uint32_t *)((_frame + 728));
    r1 = *(volatile uint32_t *)((uint8_t *)((_frame + 728)) + 4);
    r2 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000040u;
    r0 = ext_081e7b60(r0, r1, r2, r3);
    if (r0 == 0) goto L08230f82;
L08230f74:
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r3;
    goto L08230f16;
L08230f82:
    r3 = *(volatile uint8_t *)((_frame + 712));
    r5 = *(volatile uint32_t *)((_frame + 744));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000002u;
    }
    if (!fZ) {
        r3 = 0x00000001u;
    }
    r5 = r3 * r5;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000014u;
    { int64_t _d = (int64_t)(r0) - (0x00000400u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000400u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08230ff0;
L08230f9c:
    r0 = ext_08309830(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 716)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08230e84;
L08230fa8:
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08230faa:
    r3 = 0x0000005Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 712));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000042u;
    }
    if (!fZ) {
        r3 = 0x00000053u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1)) = (uint8_t)r3;
    r3 = 0x0000005Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r5) + (0x0000000Eu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x0000000Eu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r3 = 0x00000020u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 3)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 700)) = (uint32_t)r5;
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r3 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000014u;
    r0 = *(volatile uint32_t *)((_frame + 728));
    r1 = *(volatile uint32_t *)((uint8_t *)((_frame + 728)) + 4);
    r2 = r5;
    r0 = ext_081e6a38(r0, r1, r2, r3);
    if (r0 == 0) goto L08230ff6;
L08230fd8:
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)((_frame + 716));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r3;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08230f16;
L08230fea:
    r0 = ext_08309e90(r0, r1, r2, r3);
    goto L08230f16;
L08230ff0:
    r0 = r4;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08230faa;
L08230ff6:
    r3 = *(volatile uint8_t *)((_frame + 712));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823100c;
L08230ffe:
    r1 = *(volatile uint32_t *)((_frame + 700));
    r0 = r5;
    r0 = ext_08230c26(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 700));
    r3 = sh_lsl(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 700)) = (uint32_t)r3;
L0823100c:
    r3 = *(volatile uint32_t *)((_frame + 700));
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 700)) = (uint32_t)r3;
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08230e36;
L0823101a:
    r1 = *(volatile uint32_t *)((_frame + 716));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r3)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 700));
    r3 = *(volatile uint32_t *)((_frame + 716));
    r3 = r3 + r2;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)((_frame + 700));
    { uint64_t _s = (uint64_t)(r3) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)((_frame + 720)) = (uint16_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000024u;
    r3 = 0x00000040u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 724)) = (uint32_t)r3;
    r0 = ext_0822b200(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 716));
    r0 = ext_08309e90(r0, r1, r2, r3);
L08231040:
    r0 = r4;
    r0 = ext_0822adda(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08231048:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08231074:
    r1 = 0x0831400Au;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_083064a6(r0, r1, r2, r3);
    if (r0 == 0) goto L082310a0;
L0823107e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000030u;
    r1 = r6;
    r0 = ext_08230c5e(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08230e18;
L0823108e:
    r0 = *(volatile uint32_t *)((_frame + 728));
    r1 = *(volatile uint32_t *)((uint8_t *)((_frame + 728)) + 4);
    r0 = ext_081e7538(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08230e18;
L0823109c:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08230e44;
L082310a0:
    r1 = 0x08314016u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_083064a6(r0, r1, r2, r3);
    if (r0 == 0) goto L082310c2;
L082310aa:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000030u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08230c5e(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08230e18;
L082310ba:
    r0 = *(volatile uint32_t *)((_frame + 728));
    r0 = ext_081e7654(r0, r1, r2, r3);
    goto L08230ec0;
L082310c2:
    r1 = 0x08314022u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_083064a6(r0, r1, r2, r3);
    if (r0 == 0) goto L082310ec;
L082310cc:
    r2 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000010u;
    r1 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000018u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_08306578(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000010u;
    r1 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000018u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08306578(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08230e18;
L082310e6:
    r0 = ext_081e7730(r0, r1, r2, r3);
    goto L08230ec0;
L082310ec:
    r1 = 0x0831402Eu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_083064a6(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08231176;
L082310fa:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000030u;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08230c5e(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08230e18;
L0823110a:
    r5 = *(volatile uint32_t *)((_frame + 736));
    r0 = r5;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = r0;
    r0 = r5;
    r0 = ext_08230bc2(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 700)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)((_frame + 740));
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 700));
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08230e18;
L0823112a:
    r1 = (uint32_t)(uintptr_t)(_frame + 680) + 0x0000001Cu;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a0c0(r0, r1, r2, r3);
    r5 = *(volatile uint32_t *)((_frame + 728));
    r1 = *(volatile uint32_t *)((uint8_t *)((_frame + 728)) + 4);
    r3 = *(volatile uint32_t *)((_frame + 740));
    *(volatile uint32_t *)((_frame + 692)) = (uint32_t)r1;
    r0 = r3;
    *(volatile uint32_t *)((_frame + 688)) = (uint32_t)r3;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 692));
    *(volatile uint32_t *)((_frame + 680)) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)((_frame + 688));
    r0 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e7454(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000020u;
    r5 = r0;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a0c0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08230e18;
L08231160:
    r3 = 0x00000040u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 680) + 0x0000001Cu;
    r1 = *(volatile uint32_t *)((_frame + 712));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r0 = ext_08308e80(r0, r1, r2, r3);
    goto L08230f16;
L08231176:
    r1 = 0x0831403Au;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_083064a6(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08231206;
L08231182:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000030u;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08230c5e(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08230e18;
L08231192:
    r5 = *(volatile uint32_t *)((_frame + 736));
    r0 = r5;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = r0;
    r0 = r5;
    r0 = ext_08230bc2(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 700)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)((_frame + 740));
    r0 = ext_08230bf4(r0, r1, r2, r3);
    if (r0 == 0) goto L08231200;
L082311ac:
    r0 = *(volatile uint32_t *)((_frame + 740));
    r1 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000040u;
    r0 = ext_08230b6e(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 700));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    r3 = r0 & 0xFFFFu;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082311c6;
L082311c0:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r6;
    goto L08230e18;
L082311c6:
    r1 = (uint32_t)(uintptr_t)(_frame + 680) + 0x0000001Cu;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a0c0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024));
    *(volatile uint32_t *)((_frame + 680)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)((_frame + 728));
    r1 = *(volatile uint32_t *)((uint8_t *)((_frame + 728)) + 4);
    r3 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000040u;
    r0 = ext_081e7454(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000020u;
    r5 = r0;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a0c0(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 680) + 0x0000001Cu;
    r1 = *(volatile uint32_t *)((_frame + 712));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r0 = ext_08308e80(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08230e18;
L082311fa:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r5;
    goto L08230e48;
L08231200:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    goto L08230e18;
L08231206:
    r1 = 0x08314046u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_083064a6(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08230e84;
L08231214:
    r0 = r4;
    r0 = ext_08230cb0(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08230e48;
L0823122c:
    goto L08230e18;
L0823122e:
    r0 = 0x08314051u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x08314051u;
    r2 = r0;
    r0 = r4;
    r0 = ext_08306458(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    goto L08230e8a;
L08231246:
    r0 = 0xFFFFFFFFu;
    goto L08231048;
    return r0;
}
