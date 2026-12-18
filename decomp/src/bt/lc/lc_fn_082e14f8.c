/*
 * lc_fn_082e14f8 -- S865 stock function at 0x082e14f8.
 *
 * C conversion (Task EV, 2026-12-18) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, full chain, 2026-12-18): standard seeded differential PASS; generic directed corpora 148+96 compared, zero failures; bespoke 1 hand case compared, zero failures; block coverage 35/35. The 3 residual blocks (band-era gating: ext_083099b0 return at 0x082e150c + seeded object fields) fell to a hand case in verify_ej.py (HAND 0x082e14f8): ext_083099b0 modelled to a live object ([ret+0xc] / [ret+0x10] struct pointers), entry object header offset 0x40 with [r4+1]=0, [r4+5]=1, [r4+8]=1, [r4+0xa]=3 -- the value 3 passes both the cmp #3 arm at 0x082e15a0 and the subs #2 window at 0x082e1694, and [r4+8]&7==1 opens the 0x082e16b0 arm.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd28a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309190(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083099b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309bb0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t lc_fn_082e14f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082e14f8;
L082e14f8:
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
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd28a(r0, r1, r2, r3);
    r0 = 0x00000020u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r6 = 0x04026C30u;
    r0 = ext_083099b0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 2912)) = (uint32_t)r0;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2920)) = (uint16_t)r3;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e176a;
L082e1522:
    r4 = r4 + r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    r5 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12)) + 4);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2908)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2916)) = (uint8_t)r3;
    r3 = 0x71764129u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2909)) = (uint8_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r3 = 0x5555u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint16_t)r3;
    r3 = 0x00000055u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6)) = (uint8_t)r3;
    r3 = 0xFFFFFFFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint32_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x03FFu;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x000000FBu;
    }
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 60)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x1FFFu;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r3 = 0x00000000u;
    }
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 62)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082e1576;
L082e1570:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082e15c4;
L082e1576:
    r3 = 0x55555500u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 96)) = (uint32_t)r3;
    r2 = 0xB100004Cu;
    r3 = 0xAAAAu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 92)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = (r3 & ~0x0000007Fu);
    r3 = (r3 | 0x00000040u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 95));
    r3 &= ~0x00000080u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 95)) = (uint8_t)r3;
    r3 = sh_lsl(r3, 0x00000018u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082e15c4;
L082e15a0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0xB0010000u;
    if (fZ) goto L082e15b0;
L082e15a8:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e1770;
L082e15b0:
    r2 = 0x00000140u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 640)) = (uint32_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 95));
    r3 = (r3 | 0x00000040u);
L082e15c0:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 95)) = (uint8_t)r3;
L082e15c4:
    r11 = 0xB0010000u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 260));
    r3 = (r3 & ~0x00000003u);
    r10 = 0x00000000u;
    { uint64_t _s = (uint64_t)(r3) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 56)) = (uint32_t)r3;
    r9 = 0x00000001u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 108)) = (uint16_t)r10;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 112)) = (uint32_t)r10;
    r1 = r10;
    r0 = r10;
    r0 = ext_08309190(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 1672)) = (uint8_t)r9;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 1664)) = (uint8_t)r9;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 1665)) = (uint8_t)r10;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2909));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e17cc;
L082e1604:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2934)) = (uint8_t)r9;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e16d4;
L082e160e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 11));
    r3 = (r3 & ~0x000000F0u) | ((r2 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 11)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 10));
    r3 = (r3 & ~0x000000C0u) | ((r2 << 6) & 0x000000C0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 10)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r3 = (r3 & ~0x00000030u) | ((r2 << 4) & 0x00000030u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 10)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2936)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2937)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    if (r3 == 0) goto L082e163e;
L082e1638:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
L082e163e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082e1672;
L082e1644:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 100)) = (uint32_t)r3;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    r2 = (r1 & 0x00FF0000u);
    r0 = sh_lsl(r1, 0x00000008u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 | sh_lsr(r1, 24u));
    r0 = r0 & 0xFFFFu;
    r1 = sh_lsl(r1, 0x00000010u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 | r0);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 & 0xFF000000u);
    r2 = (r2 | r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 104)) = (uint32_t)r2;
    r1 = 0x060D1708u;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L082e1672:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2937));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 11));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 10));
    r1 = 0x060D1755u;
    r2 = (r2 >> 4) & 0x00000003u;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 10));
    r2 = sh_lsr(r2, 0x00000006u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r3 = sh_lsr(r3, 0x00000004u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2936));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082e1780;
L082e169e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 16));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r3 = (r3 & ~0x00000007u) | ((r2 << 0) & 0x00000007u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 16)) = (uint8_t)r3;
    r3 = (r3 & 0x00000007u);
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e16be;
L082e16b0:
    r2 = 0xB1000194u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = (r3 & ~0x3E000000u);
    r3 = (r3 | 0x3C000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
L082e16be:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 16));
    r1 = 0x060D17AEu;
    r3 = (r3 & 0x00000007u);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2936));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L082e16d4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    r3 = (r3 | 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7)) = (uint8_t)r3;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = (r0 & 0x00000001u);
    r3 = (r3 & ~0x00000002u) | ((r0 << 1) & 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8)) = (uint8_t)r3;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r3 * r0 + r8;
    r3 = 0x142465C1u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 264)) = (uint8_t)r3;
    r3 = 0xB0010000u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1675)) = (uint8_t)r2;
L082e1700:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2936));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082e176a;
L082e170a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2937));
    r2 = 0xB0010000u;
    r3 = (r3 & 0x000000F0u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1665)) = (uint8_t)r3;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2937));
    r4 = (r4 & 0x0000000Fu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e194e;
L082e1728:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 18));
    r0 = 0xE22CB081u;
    r4 = 0x9C379F30u;
    r3 = (r3 | 0x00000100u);
    r3 = (r3 | 0x00000001u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 18)) = (uint16_t)r3;
    r3 = 0x03F0B788u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = r0;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20)) + 4) = r3;
    r3 = 0x04B060CDu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = r4;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5 + 28)) + 4) = r3;
    r3 = r3 + 0x39000000u;
    r3 = r3 - 0x00458000u;
    r6 = ~0x00000430u;
    r3 = r3 + r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 36)) = (uint32_t)r3;
    r3 = 0x0A4DE087u;
    r1 = 0x0167u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 40)) = r3;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5 + 40)) + 4) = r1;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 52)) = (uint32_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 56)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 48)) = (uint8_t)r2;
L082e176a:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082e1770:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 640)) = (uint32_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 95));
    r3 = (r3 & ~0x00000040u) | ((r2 << 6) & 0x00000040u);
    goto L082e15c0;
L082e1780:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 16));
    r3 = (r3 & ~0x000007F8u);
    r3 = (r3 & ~0x00000007u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 16)) = (uint16_t)r3;
    goto L082e16d4;
L082e17cc:
    r1 = r9;
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309bb0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 14)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint8_t)r3;
    r3 = (r3 | ~0x0000007Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 11)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 2912));
    r1 = 0x060D17EBu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r8 = r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    r0 = ext_081fd344(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2934)) = (uint8_t)r9;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e18f0;
L082e1806:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2932)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 9));
    r3 = (r3 & ~0x000000F0u) | ((r2 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 9)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r3 = (r3 & ~0x0000000Cu) | ((r2 << 2) & 0x0000000Cu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    r3 = (r3 & ~0x00000030u) | ((r2 << 4) & 0x00000030u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2936)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2937)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2938)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2939)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2940)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    if (r3 == 0) goto L082e1850;
L082e184a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
L082e1850:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082e1884;
L082e1856:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 100)) = (uint32_t)r3;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    r2 = (r1 & 0x00FF0000u);
    r0 = sh_lsl(r1, 0x00000008u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 | sh_lsr(r1, 24u));
    r0 = r0 & 0xFFFFu;
    r1 = sh_lsl(r1, 0x00000010u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 | r0);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 & 0xFF000000u);
    r2 = (r2 | r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 104)) = (uint32_t)r2;
    r1 = 0x060D183Cu;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L082e1884:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2940));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 9));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2937));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r1 = 0x060D1889u;
    r2 = (r2 >> 4) & 0x00000003u;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r2 = (r2 >> 2) & 0x00000003u;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r3 = sh_lsr(r3, 0x00000004u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2936));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082e1940;
L082e18b8:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 16));
    r1 = 0x060D18EAu;
    r3 = (r3 & ~0x00000007u) | ((r2 << 0) & 0x00000007u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 16)) = (uint8_t)r3;
    r3 = (r3 & 0x00000007u);
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0xB1000000u;
    }
    r0 = 0x00000001u;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    }
    if (fZ) {
        r3 = (r3 | 0x40000000u);
    }
    if (fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    }
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 16));
    r3 = (r3 & 0x00000007u);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2936));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L082e18f0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    r1 = 0x060D1927u;
    r3 &= ~0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 23));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r3 = (r3 & ~0x00000001u) | ((r2 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8)) = (uint8_t)r3;
    r3 = 0xB0010000u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1674)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    r3 = sh_lsl(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r3 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2918)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    r2 = (r2 & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2917)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2922)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r2 = (r2 >> 4) & 0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2923)) = (uint8_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 14));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    goto L082e1700;
L082e1940:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 16));
    r3 = (r3 & ~0x000007F8u);
    r3 = (r3 & ~0x00000007u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 16)) = (uint16_t)r3;
    goto L082e18f0;
L082e194e:
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r5 + 0x00000014u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r5 + 0x0000001Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 18));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 44)) = (uint32_t)r4;
    r3 = (r3 & ~0x00000100u);
    r3 = (r3 & ~0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 48)) = (uint8_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 52)) = (uint32_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 56)) = (uint8_t)r4;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 18)) = (uint16_t)r3;
    goto L082e176a;
    return r0;
}
