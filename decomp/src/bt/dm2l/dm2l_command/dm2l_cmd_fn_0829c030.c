/*
 * dm2l_cmd_fn_0829c030 -- S865 stock function at 0x0829c030.
 *
 * C conversion (Task EX, 2026-12-18) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, full chain, 2026-12-18): standard seeded differential PASS; generic directed corpora 148+96 compared, zero failures; bespoke 3 compared, zero failures; block coverage 40/40.
 * The record sat at 35/40 (exactly the band-era CQ figure) through Task EV: the five residual blocks sit behind a chain of byte gates on the fixed-address slot objects (r5 = 0x14242404 + 0x54*slot, r7 = 0x142422A4) that the CQ specs leave at seeded values -- body entry needs [r5+0x100]/[r5+0x104] nonzero, the ext_082b2c50 arm (blocks 0x0829c144/0x0829c150) needs [r7+0x7d] != 0, [r5+0xd2] == 1 and [r5+0xd8] >> 6 == 1, and the deep arm (0x0829c214/0x0829c21a/0x0829c236) needs [r5+0xd1] == 2 with ext_082b2c50's return <= 7, != 0xff and the table byte at [0x19*ret + 0x14242404 + 0x72a] even. Task EX formed the chain in verify_ej.py (HAND 0x0829c030) on a clone of CQ spec 0: entry r0 = 1 (slot 0 only), the gate fields poked at their sources -- the body copies [r7+0xa0] -> [r5+0xd1] and [r7+0xa1] -> [r5+0xd2] before the gates read them, so the r7 fields are what is formed -- [r5+0xcc] = 0x20 for the bit-5 arm at 0x0829c162, and ext_082b2c50 modelled to 3.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd370(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082aeb40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b02f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b1394(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b2b10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b2c50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b2cc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b98bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309f40(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t dm2l_cmd_fn_0829c030(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0829c030;
L0829c030:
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
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r0;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829c03c:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if (r6 != 0) goto L0829c062;
L0829c040:
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 + sh_lsl(r3, 2u);
    r2 = sh_lsl(r3, 0x00000004u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r2) + (0x00000054u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000054u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 & 0xFFFFu;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5b2(r0, r1, r2, r3);
    r9 = r0;
    if (r0 != 0) goto L0829c06a;
L0829c05a:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829c05c:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0829c062:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r6 = (r6 & r3);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r2;
    goto L0829c03c;
L0829c06a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x0605D798u;
    r5 = 0x14242404u;
    r7 = 0x142422A4u;
    { uint64_t _s = (uint64_t)(r0) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = r3;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r3 = *(volatile uint32_t *)((_frame + 976));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1)) = (uint8_t)r3;
    r0 = r6;
    r2 = r6;
    r0 = ext_081fd370(r0, r1, r2, r3);
    r10 = r5;
L0829c088:
    { int64_t _d = (int64_t)(r6) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000005u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829c0a4;
L0829c08c:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    r0 = ext_082d11a0(r0, r1, r2, r3);
    r3 = 0x14242404u;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 2028));
    r0 = ext_082b2b10(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829c05c;
L0829c0a4:
    r2 = *(volatile uint32_t *)((_frame + 976));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsl(r3, r6);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _res = (r3 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829c322;
L0829c0b0:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 256));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 260));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 964));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829c05a;
L0829c0c2:
    r3 = *(volatile uint32_t *)((_frame + 968));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829c05a;
L0829c0c8:
    r3 = 0x00000054u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r6 + r10;
    r11 = r5 + 0x000000D3u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 204));
    r1 = sh_lsl(r2, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r8 = r3 + 0x000000C8u;
    if (fN) goto L0829c130;
L0829c0de:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 155));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 230)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 157));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 234)) = (uint32_t)r2;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 159));
    r1 = r5 + 0x000000E4u;
    r0 = ext_082aeb40(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 160));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 209)) = (uint8_t)r3;
    r1 = 0x14242346u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 161));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 210)) = (uint8_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r11;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 168));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 208)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 169));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 217)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 4));
    r3 = (r3 | 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 4)) = (uint8_t)r3;
L0829c130:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 125));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 210));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829c328;
L0829c13e:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829c328;
L0829c144:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 216));
    r3 = sh_lsr(r3, 0x00000006u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829c328;
L0829c150:
    r0 = r11;
    r0 = ext_082b2c50(r0, r1, r2, r3);
L0829c156:
    r2 = 0x00000054u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 * r6 + r10;
    r3 = r0;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 204));
    r8 = (r8 & 0x00000020u);
    _res = r8;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829c330;
L0829c16a:
    r1 = *(volatile uint32_t *)((_frame + 972));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 964));
    r1 = *(volatile uint32_t *)((_frame + 964));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 968));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68)) = (uint32_t)r2;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r2;
    r1 = *(volatile uint32_t *)((_frame + 968));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r6;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 228));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r2;
    r2 = 0x00000054u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 * r6 + r10;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 228));
    r2 = sh_lsl(r2, 0x0000001Du);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0829c1ac;
L0829c19c:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r11;
    r0 = r4 + 0x00000032u;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 964));
L0829c1ac:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    { int64_t _d = (int64_t)(r2) - (0x0000001Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000001Du)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = 0x00000054u;
    }
    if (!fZ) {
        r2 = r2 * r6 + r10;
    }
    if (fZ) {
        r2 = 0x00000006u;
    }
    if (!fZ) {
        r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 230));
    }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = r2 & 0xFFFFu;
    }
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 208));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 217));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 264));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 76)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 125));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 209));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 209));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0829c348;
L0829c1ec:
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0829c34c;
L0829c1f2:
    r2 = 0x00000019u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 * r3 + r10;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1834));
    r2 = (r2 >> 1) & 0x00000001u;
    r2 = (r2 ^ 0x00000001u);
    r2 = r2 & 0xFFu;
L0829c206:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 209));
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0829c350;
L0829c214:
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829c350;
L0829c21a:
    r2 = 0x00000019u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 * r3 + r10;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1834));
    r2 = ~r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 & 0x00000001u);
L0829c22a:
    r2 = r2 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r3;
    if (fZ) goto L0829c242;
L0829c234:
    if (r2 == 0) goto L0829c242;
L0829c236:
    r2 = r4 + 0x00000038u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r3;
    r0 = ext_08309f40(r0, r1, r2, r3);
L0829c242:
    r3 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r7 + 130)));
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(r2 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r2 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r2);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 218));
    r3 = r3 + r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9)) = (uint8_t)r3;
    r0 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r5 + 218)));
    r0 = ext_082b98bc(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10)) = (uint8_t)r0;
    r0 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r5 + 219)));
    r0 = ext_082b98bc(r0, r1, r2, r3);
    r11 = 0x00000000u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint8_t)r11;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 221));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 222));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 223));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 15)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 224));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 225));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 226));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 18)) = (uint16_t)r3;
    r3 = 0x14242404u;
    r8 = 0x00000054u;
    r8 = r8 * r6 + r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 230));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 234));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r3;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 284));
    r0 = r4 + 0x0000002Cu;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 204));
    r3 = (r3 & ~0x00000010u) | ((r11 << 4) & 0x00000010u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 204)) = (uint8_t)r3;
    r2 = (r3 >> 3) & 0x00000001u;
    r3 = sh_lsl(r3, 0x0000001Cu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 34)) = (uint8_t)r2;
    if (!fN) goto L0829c320;
L0829c2d6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 205));
    r0 = 0x14242404u;
    r2 = r0 + sh_lsl(r3, 4u);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 636));
    { uint64_t _s = (uint64_t)(r3) + (0x0000001Au);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x0000001Au) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 205));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 33)) = (uint8_t)r1;
    r3 = r0 + sh_lsl(r3, 4u);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 216));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint8_t)r1;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 214));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 38)) = (uint16_t)r1;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 212));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 72)) = (uint32_t)r3;
    r0 = ext_082b1394(r0, r1, r2, r3);
    r3 = 0x142423C4u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = (r3 >> 4) & 0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 35)) = (uint8_t)r3;
L0829c320:
    { uint64_t _s = (uint64_t)(r4) + (0x00000050u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000050u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L0829c322:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000054u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000054u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L0829c088;
L0829c328:
    r1 = r11;
    r0 = ext_082b2cc0(r0, r1, r2, r3);
    goto L0829c156;
L0829c330:
    r1 = r6;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    r0 = ext_082b02f0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829c16a;
L0829c340:
    r0 = r9;
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L0829c05a;
L0829c348:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829c206;
L0829c34c:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829c206;
L0829c350:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829c22a;
    return r0;
}
