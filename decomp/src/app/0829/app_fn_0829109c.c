/*
 * app_fn_0829109c -- S865 CM4, span 864.
 *
 * Task FA: full-chain PASS at full coverage.
 * std PASS (128 seeded cases, 126 completed); gen 148
 * compared, gen2 96 compared, bespoke 16 compared
 * (CQ 4 + HAND 12 in verify_ej.py), zero failures,
 * 49/49 basic blocks covered on the original.
 * The mode byte is [sp+0x14] of the stack copy made
 * by a stubbed callee, so the HAND cases steer it
 * (and the initial [sp+0x17..0x1a] gate bytes) with
 * frame pokes at SP0 - 0x50 -- the same frame the CQ
 * corpora poke -- plus descriptor bytes [3..8]:
 * mode 0xff arms on the [arg0+3] word (0x94 / 0x12d /
 * other, callee returns modelled 0), modes 0 and 2 on
 * byte specs from a directed search against the
 * original. Class: coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082155d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08290f52(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08291408(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829143c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830547c(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t app_fn_0829109c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0829109c;
L0829109c:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r5 = r1;
    r7 = r2;
    r1 = r0;
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000014u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082913f8;
L082910bc:
    r3 = *(volatile uint8_t *)((_frame + 964));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082913dc;
L082910c6:
    if ((fC && !fZ)) goto L082910d4;
L082910c8:
    if (r3 == 0) goto L08291116;
L082910ca:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829127a;
L082910d0:
    r6 = 0x000000C1u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829120a;
L082910d4:
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082910d0;
L082910d8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082910d0;
L082910e4:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082910d0;
L082910f0:
    { int64_t _d = (int64_t)(r3) - (0x00000094u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000094u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000003u;
    r1 = r5 + 0x00000003u;
    if (fZ) goto L082913c2;
L082910fe:
    r2 = 0x012Du;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082913d2;
L08291108:
    r2 = r1;
    r1 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000017u;
    r0 = ext_082155d0(r0, r1, r2, r3);
    goto L082913ca;
L08291116:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r6 = (r3 >> 4) & 0x0000000Fu;
    r3 = (r3 >> 0) & 0x0000000Fu;
    r6 = (r6 & sh_lsr(r0, 4u));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r0 & r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08290f52(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 967));
    r2 = (r3 >> 0) & 0x0000000Fu;
    r0 = (r0 & r2);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x0000000Fu) | ((r0 << 0) & 0x0000000Fu);
    *(volatile uint8_t *)((_frame + 967)) = (uint8_t)r3;
    r10 = (r3 >> 4) & 0x0000000Fu;
    r3 = (r6 & sh_lsr(r3, 4u));
    r3 = sh_lsl(r3, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08291246;
L0829114e:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_08290f52(r0, r1, r2, r3);
    r10 = (r10 & r0);
L0829115c:
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r11 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = (r9 >> 0) & 0x00000003u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r11 & r0);
    r0 = ext_08290f52(r0, r1, r2, r3);
    r6 = r0;
    r0 = (r9 >> 2) & 0x00000003u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r0 & sh_lsr(r11, 2u));
    r0 = ext_08290f52(r0, r1, r2, r3);
    r9 = (r9 >> 4) & 0x0000000Fu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r0;
    r0 = (r9 & sh_lsr(r11, 4u));
    r0 = ext_08290f52(r0, r1, r2, r3);
    r8 = (r8 & 0x00000003u);
    r6 = (r6 & 0x00000003u);
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r3 = *(volatile uint8_t *)((_frame + 967));
    r6 = (r6 | sh_lsl(r8, 2u));
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r0 = (r6 | sh_lsl(r0, 4u));
    r3 = (r3 & ~0x000000F0u) | ((r10 << 4) & 0x000000F0u);
    *(volatile uint8_t *)((_frame + 968)) = (uint8_t)r0;
    r0 = r9 + r8;
    *(volatile uint8_t *)((_frame + 967)) = (uint8_t)r3;
    r0 = ext_0830547c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r9 - r8;
    r0 = ext_0830547c(r0, r1, r2, r3);
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r0 = r0 + r6;
    r0 = sh_asr(r0, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)((_frame + 969)) = (uint8_t)r0;
    r0 = r9 + r8;
    r0 = ext_0830547c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r9 - r8;
    r0 = ext_0830547c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 967));
    { int64_t _d = (int64_t)(r6) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r0)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = (r0 >> 1) & 0x000000FFu;
    _res = (r3 & 0x000000F0u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 970)) = (uint8_t)r0;
    if (!fZ) goto L0829124c;
L08291208:
    r6 = 0x000000C4u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829120a:
    if (r7 == 0) goto L0829122e;
L0829120c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    if (r3 == 0) goto L08291212;
L08291210:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16));
L08291212:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    r3 = (r3 & 0x00000001u);
    *(volatile uint8_t *)((_frame + 980)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000014u;
    r3 = (r3 & r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 978)) = (uint16_t)r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
L0829122e:
    r3 = *(volatile uint8_t *)((_frame + 964));
    r1 = 0x060356DAu;
    r0 = 0x0830F7D5u;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = r6;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08291246:
    r10 = 0x00000002u;
    goto L0829115c;
L0829124c:
    r6 = sh_lsl(r3, 0x0000001Cu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fZ) goto L082913e0;
L08291252:
    r3 = *(volatile uint8_t *)((_frame + 968));
    _res = (r3 & 0x000000F0u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082913ec;
L0829125e:
    _res = (r3 & 0x0000000Cu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082913e4;
L08291266:
    r1 = sh_lsl(r3, 0x0000001Eu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fZ) goto L082913e8;
L0829126c:
    r3 = *(volatile uint8_t *)((_frame + 969));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082913ec;
L08291276:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829120a;
L0829127a:
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r3 = (r9 & 0x0000007Fu);
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    r9 = r9 << (0x00000008u & 0xFFu);
    r9 = (r9 | sh_lsl(r3, 16u));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r9 = (r9 | r3);
    r3 = (r8 & 0x0000007Fu);
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    r8 = r8 << (0x00000008u & 0xFFu);
    r8 = (r8 | sh_lsl(r3, 16u));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r8 = (r8 | r3);
    r0 = r9 + r8;
    r0 = ext_0830547c(r0, r1, r2, r3);
    r6 = r0;
    r0 = r9 - r8;
    r0 = ext_0830547c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r0)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = sh_asr(r0, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = *(volatile uint8_t *)((_frame + 970));
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint8_t *)((_frame + 972)) = (uint8_t)r0;
    r2 = sh_lsr(r0, 0x00000010u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 & ~0x0000007Fu) | ((r2 << 0) & 0x0000007Fu);
    *(volatile uint8_t *)((_frame + 970)) = (uint8_t)r3;
    r3 = sh_lsr(r0, 0x00000008u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = (r8 >> 1) & 0x0000007Fu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000007u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r0 & sh_lsr(r6, 1u));
    *(volatile uint8_t *)((_frame + 971)) = (uint8_t)r3;
    r0 = ext_08290f52(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)((_frame + 967));
    r10 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r11 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r3 = (r2 >> 0) & 0x00000001u;
    r1 = (r8 >> 0) & 0x00000001u;
    r3 = (r3 & r1);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r6 >> 0) & 0x00000001u;
    r0 = (r0 & sh_lsr(r2, 1u));
    r3 = (r3 & r1);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 | sh_lsl(r0, 1u));
    r0 = (r10 >> 4) & 0x0000000Fu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r0 & sh_lsr(r11, 4u));
    *(volatile uint8_t *)((_frame + 967)) = (uint8_t)r3;
    r0 = ext_08290f52(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 969));
    r0 = (r0 & sh_lsr(r3, 4u));
    r3 = (r3 & ~0x000000F0u) | ((r0 << 4) & 0x000000F0u);
    _res = (r3 & 0x000000F0u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r3 & 0xFFu;
    if (!fZ) goto L082913be;
L08291340:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r0 & r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08290f52(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 968));
    r3 = (r3 & r0);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08291354:
    r0 = (r10 >> 0) & 0x0000000Fu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r11 & r0);
    *(volatile uint8_t *)((_frame + 968)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r0 = ext_08290f52(r0, r1, r2, r3);
    r2 = (r9 >> 0) & 0x0000000Fu;
    r0 = (r0 & r2);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r2 = (r2 >> 7) & 0x00000001u;
    r2 = (r2 & sh_lsr(r1, 7u));
    r1 = *(volatile uint8_t *)((_frame + 970));
    r1 = (r1 & ~0x00000080u) | ((r2 << 7) & 0x00000080u);
    r2 = *(volatile uint8_t *)((_frame + 967));
    *(volatile uint8_t *)((_frame + 970)) = (uint8_t)r1;
    r9 = (r9 & ~0x0000000Fu) | ((r0 << 0) & 0x0000000Fu);
    _res = (r2 & 0x000000FEu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 969)) = (uint8_t)r9;
    if (fZ) goto L082913f0;
L0829139a:
    _res = (r8 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 956));
    if (fZ) goto L082913a6;
L082913a2:
    r2 = sh_lsl(r6, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082913f4;
L082913a6:
    r2 = *(volatile uint8_t *)((_frame + 969));
    r1 = (r2 & ~0x0000000Fu);
    r3 = (r3 | r1);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08291208;
L082913b4:
    r3 = sh_lsl(r2, 0x0000001Cu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L08291276;
L082913ba:
    r6 = 0x000000D9u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829120a;
L082913be:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08291354;
L082913c2:
    r2 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000017u;
    r0 = ext_08291408(r0, r1, r2, r3);
L082913ca:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08291276;
L082913d0:
    goto L082910d0;
L082913d2:
    r2 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000017u;
    r0 = ext_0829143c(r0, r1, r2, r3);
    goto L082913ca;
L082913dc:
    r6 = 0x000000C2u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829120a;
L082913e0:
    r6 = 0x000000C6u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829120a;
L082913e4:
    r6 = 0x000000C8u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829120a;
L082913e8:
    r6 = 0x000000CAu;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829120a;
L082913ec:
    r6 = 0x0000001Au;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829120a;
L082913f0:
    r6 = 0x000000D7u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829120a;
L082913f4:
    r6 = 0x000000E5u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829120a;
L082913f8:
    r6 = 0x000000C2u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829122e;
    return r0;
}
