/*
 * app_fn_0821da10 -- S865 stock function at 0x0821da10.
 *
 * C conversion (Task EX, 2026-12-18) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, full chain, 2026-12-18): standard seeded differential PASS; generic directed corpora 148+78 compared, zero failures; bespoke 9 compared, zero failures (10 recovered CQ cases + 3 hand cases; 4 originals exceed the directed instruction cap on looping paths and contribute coverage only -- the band-era cov_run treatment); block coverage 52/52.
 * The record sat at 47/52 through Tasks EV/EW as the callee-treatment shortfall exemplar. Task EX convicted the shortfall as two fidelity defects in the CQ translation (verify_ej._cq_cases), not in this candidate: (1) a by_key plan's sequence was truncated at the highest keyed occurrence and the directed runner repeated the last KEYED value, where the band-era Plan.resolve falls back to the by_target fill -- the allocator's second call returned 0 instead of the seed handle 0x3000c5b0 and the gated cluster at 0x0821dd24 was unreachable; (2) translated cases were renumbered 30000+i, changing the seeded RAM/demand-page environment the band-era runner keys to the base-case index bi (specs 5/7/8 gate on demand-page bytes read through solver-set small-integer fields). With both fixed, the translation reproduces the band-era per-spec hit sets exactly. The last two blocks (0x0821ddc6, 0x0821de5a -- bit 1 of the halfword at [[H+0x18]+0x10], H the allocator seed object, zero in the seed image so the gates were decided by a demand page through a NULL field) fell to a hand case in verify_ej.py (HAND 0x0821da10) forming [0x3000c5b0+0x18] := 0x3000d000 with halfword [0x3000d010] = 2.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fcd20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fce0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fdaf8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e48e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08215684(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082157a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08216720(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08216f7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082188ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08218ca0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08219020(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f94c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08222100(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275298(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296754(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_0821da10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821da10;
L0821da10:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r0;
    r0 = ext_082186b0(r0, r1, r2, r3);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 17));
    r4 = r0;
    if (r3 == 0) goto L0821da32;
L0821da2c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r3 = ((r3 >> 8) & 0x00FF00FFu) | ((r3 << 8) & 0xFF00FF00u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint16_t)r3;
L0821da32:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 12)) = (uint8_t)r1;
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6 + 0x00000718u;
    r0 = ext_0820e48e(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821dd24;
L0821da48:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 12));
    if (r4 != 0) goto L0821da5a;
L0821da4c:
    r1 = 0x06080CF6u;
    r2 = 0x015Bu;
    r0 = r1 + 0x0000004Bu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0821da5a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_08275298(r0, r1, r2, r3);
    r6 = r0;
    if (r5 != 0) goto L0821da96;
L0821da66:
    r1 = r0;
    r0 = 0x50000000u;
    r0 = ext_08296754(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 156)) = (uint32_t)r0;
    r0 = r6;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r0 = ext_08218ca0(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 24)) = r0;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r7 + 24)) + 4) = r1;
    r1 = r6;
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r1 = 0x06080D4Eu;
    r2 = r5;
L0821da8e:
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0821db2a;
L0821da96:
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r8 = r0;
    if (r0 != 0) goto L0821dab0;
L0821daa2:
    r1 = 0x06080DB3u;
    r2 = 0x0169u;
    r0 = r1 + 0x0000004Bu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0821dab0:
    r1 = r6;
    r0 = 0x50000000u;
    r0 = ext_08296754(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 156)) = (uint32_t)r0;
    r0 = r8 + 0x00000004u;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r0 = ext_08215684(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 24)) = (uint32_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 24));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 18)) = (uint8_t)r2;
    r0 = r6;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 24));
    r0 = ext_08218ca0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 24)) = r0;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r9 + 24)) + 4) = r1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 17));
    if (r3 == 0) goto L0821db06;
L0821daf0:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 10));
    r1 = 0x00800002u;
    r3 = (r3 | 0x00000004u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 10)) = (uint16_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_08216f7c(r0, r1, r2, r3);
L0821db06:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 19));
    r3 = sh_lsl(r3, 0x0000001Du);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0821db32;
L0821db0c:
    r1 = 0x06080E09u;
    r0 = 0x08339484u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 17));
    if (r3 == 0) goto L0821db2a;
L0821db1a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r0 = ext_082157a0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_082188ec(r0, r1, r2, r3);
L0821db2a:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L0821db32:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 17));
    if (r3 != 0) goto L0821db86;
L0821db36:
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0821db50;
L0821db42:
    r1 = 0x06080E66u;
    r2 = 0x0189u;
    r0 = r1 + 0x0000004Bu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0821db50:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r0 = ext_08215684(r0, r1, r2, r3);
    r8 = 0x00000000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r8;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 18)) = (uint8_t)r2;
    r0 = r6;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r0 = ext_08218ca0(r0, r1, r2, r3);
    r2 = r8;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 24)) = r0;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r9 + 24)) + 4) = r1;
    r1 = 0x00800002u;
    r0 = r4;
    r0 = ext_08216f7c(r0, r1, r2, r3);
L0821db86:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 96)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 104)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 120)) = (uint32_t)r3;
    r0 = ext_082186b0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 46));
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 44));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 15));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 18));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 17));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 19));
    r1 = 0x06080EB8u;
    *(volatile uint32_t *)((_frame + 944)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r3;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r8;
    r7 = r0;
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)r2;
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821dcce;
L0821dbde:
    { int64_t _d = (int64_t)(r4) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r8)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821dcce;
L0821dbe2:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r2 = (r2 & 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821dcce;
L0821dbea:
    r1 = 0x06080F4Fu;
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r3 = (r3 | 0x00000400u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r3;
L0821dbfa:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 10)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 126)) = (uint8_t)r3;
    r9 = r4 + 0x00000004u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = r9;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 156)) = (uint32_t)r3;
    r0 = r6;
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r0 = ext_08218ca0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 24)) = r0;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r10 + 24)) + 4) = r1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 125)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 17));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 124)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 18));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 127)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 132)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 44));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 162)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 46));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 164)) = (uint16_t)r3;
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x0000001Au;
    r0 = r4 + 0x0000004Cu;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r1 = r5 + 0x00000014u;
    r0 = r6;
    r0 = ext_0821f94c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 19));
    r0 = sh_lsl(r3, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0821dc6e;
L0821dc68:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r0 = ext_08216720(r0, r1, r2, r3);
L0821dc6e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 15));
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821dc86;
L0821dc74:
    { int64_t _d = (int64_t)(r4) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r8)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 10)) = (uint8_t)r3;
    }
    r2 = r5 + 0x0000000Fu;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    r0 = ext_08219020(r0, r1, r2, r3);
L0821dc86:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 19));
    r1 = sh_lsl(r3, 0x0000001Eu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0821dca0;
L0821dc8c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    if (r2 == 0) goto L0821dce4;
L0821dc90:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r0 = ext_08216720(r0, r1, r2, r3);
    r1 = 0x3C001206u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0821dc9c:
    r0 = ext_08216f7c(r0, r1, r2, r3);
L0821dca0:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    r3 = (r3 & 0x00000003u);
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821dcb8;
L0821dcaa:
    r3 = 0x0821507Du;
    r0 = 0x88010009u;
    r2 = 0x05DCu;
    r1 = r4;
    r0 = ext_081fcd20(r0, r1, r2, r3);
L0821dcb8:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 19));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r2;
    r1 = 0x06080FA2u;
    r0 = 0x08339484u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0821db2a;
L0821dcce:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = (r3 & ~0x00000001u);
    r2 = (r2 & 0x00000001u);
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r3;
    goto L0821dbfa;
L0821dce4:
    r1 = 0x3C001204u;
    r0 = r4;
    goto L0821dc9c;
L0821dd24:
    r0 = 0x0000000Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r5 = r0;
    if (r4 != 0) goto L0821dd3e;
L0821dd30:
    r1 = 0x0608101Bu;
    r2 = 0x019Fu;
    r0 = r1 + 0x0000004Bu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0821dd3e:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821dde0;
L0821dd42:
    r8 = 0x060810D8u;
    r9 = 0x08339484u;
L0821dd4a:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821de12;
L0821dd4e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = 0x88010009u;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r5 = r3;
    }
    r0 = ext_081fce0c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)r2;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 10)) = (uint16_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 96)) = (uint32_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 104)) = (uint32_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 126)) = (uint8_t)r4;
    { uint64_t _s = (uint64_t)(r5) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r0 = ext_081fdaf8(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = r4;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r0 = r4;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    r0 = ext_08218ca0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 24)) = r0;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r6 + 24)) + 4) = r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 16));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r1 = 0x0608112Cu;
    r0 = 0x08339484u;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r2;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = r7;
    r0 = 0x50000000u;
    r0 = ext_08296754(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 156)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    r2 = sh_lsl(r3, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0821ddca;
L0821ddc6:
    r0 = ext_08222100(r0, r1, r2, r3);
L0821ddca:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r6 = 0x06081195u;
    r7 = 0x08339484u;
    r4 = r0;
L0821ddd8:
    if (r4 != 0) goto L0821de3a;
L0821ddda:
    r1 = 0x06081203u;
    r2 = r4;
    goto L0821da8e;
L0821dde0:
    r0 = ext_081fdaf8(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = r6;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r0 = r6;
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r0 = ext_08218ca0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 24)) = r0;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r8 + 24)) + 4) = r1;
    r1 = r7;
    r0 = 0x50000000u;
    r0 = ext_08296754(r0, r1, r2, r3);
    r1 = 0x06081073u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 156)) = (uint32_t)r0;
    r2 = r5;
    goto L0821da8e;
L0821de12:
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = r9;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r0 = ext_082157a0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_082188ec(r0, r1, r2, r3);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Du;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r4 = r0;
    goto L0821dd4a;
L0821de3a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 156));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r0 = r7;
    r3 = r4;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    r3 = sh_lsl(r3, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0821de5e;
L0821de5a:
    r0 = ext_08222100(r0, r1, r2, r3);
L0821de5e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082157a0(r0, r1, r2, r3);
    r0 = r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r5;
    r0 = ext_082188ec(r0, r1, r2, r3);
    r1 = r5;
    r0 = 0x0000000Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r4 = r0;
    goto L0821ddd8;
    return r0;
}
