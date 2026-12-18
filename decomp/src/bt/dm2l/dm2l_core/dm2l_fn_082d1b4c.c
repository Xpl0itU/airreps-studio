/*
 * dm2l_fn_082d1b4c -- S865 stock function at 0x082d1b4c (ledger extent 560 bytes).
 *
 * C conversion (Task EJ, 2026-12-16) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, 2026-12-16): span 560; standard seeded differential PASS (128 cases); generic directed corpora 148+96 compared, zero failures; bespoke corpus 6 hand-built cases, zero failures; block coverage 40/40. Task EA figure was 26/40. Record parser: entry r0 = record in scratch (halfword [r0] = length L, trailer byte T = [r0+L+1], T & 0xc0 == 0 on the parse path); ext_082d0d34 is modelled returning a formed scratch handle H, ext_082abd14 returning 0 is the exit tail. The [H] == 0 arm reads the global 0x14242dcc (literal at 0x082d1c0a): [G+0x38] is poked to a formed object and [r0+0x46] to 8 (the (hw-8) <= 1 gate), then [G+0x80] / [obj+5] & 0xf0 select the 0x082d1c58 vs 0x082d1c32 arms. The [H] == 1 arm is steered by [H+0xf] bit 0 (the lsls #0x1f sign test), [H+0xfc] != 1, and T in {0x10, 0, 0x20} combined with [H+0xe] sign and the [r6+2] halfword, covering blocks 0x082d1c76..0x082d1cde.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd370(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d029c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d1868(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d1b40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d1b46(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t dm2l_fn_082d1b4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d1b4c;
L082d1b4c:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r6 = r8 + r0;
    r4 = r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r3 = (r3 & 0x000000C0u);
    { int64_t _d = (int64_t)(r3) - (0x000000C0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000C0u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d1b70;
L082d1b64:
    r1 = 0x083306FBu;
    r0 = 0x0832E881u;
    r2 = 0x0481u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082d1b70:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r5 = (r3 & 0x000000C0u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d1d00;
L082d1b7a:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r4));
    r3 = (r3 & 0x0000000Fu);
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_082d0d34(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L082d1bd2;
L082d1b8e:
    r1 = 0x00000013u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd14(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L082d1ba4;
L082d1b9a:
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082d1b9c:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082d1ba4:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r4));
    r3 = r3 + r0;
    r1 = (r1 & 0x0000000Fu);
    r2 = (r2 | sh_lsl(r1, 8u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint16_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r2;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082d1bc0:
    r0 = r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint8_t)r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r7;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    goto L082d1b9c;
L082d1bd2:
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4)) = (uint16_t)r3;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r2 = (r2 >> 4) & 0x00000003u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r2 = (r2 >> 6) & 0x00000003u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d1c72;
L082d1bfe:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 593));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d1b8e;
L082d1c06:
    r3 = r3 + r4;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    r5 = 0x14242DCCu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -2)) = (uint8_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d1ce8;
L082d1c16:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = r3 + r4;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    { int64_t _d = (int64_t)(r0) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000008u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082d1c64;
L082d1c22:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 128));
    if (r5 != 0) goto L082d1c58;
L082d1c28:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 5));
    r2 = (r2 & 0x000000F0u);
    { int64_t _d = (int64_t)(r2) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000040u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d1c58;
L082d1c32:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -1));
    r2 = (r2 & ~0x00000001u) | ((r5 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -1)) = (uint8_t)r2;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = r3 + r4;
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -1));
    r2 = (r2 & ~0x00000002u) | ((r5 << 1) & 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -1)) = (uint8_t)r2;
    r0 = r4;
    r0 = ext_082d11a0(r0, r1, r2, r3);
    goto L082d1b9c;
L082d1c58:
    r1 = 0x0605D282u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082d1c5c:
    r0 = r2;
    r0 = ext_081fd370(r0, r1, r2, r3);
    goto L082d1b8e;
L082d1c64:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 5));
    r3 = (r3 & 0x000000F0u);
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d1ce8;
L082d1c6e:
    r1 = 0x0605D248u;
    goto L082d1c5c;
L082d1c72:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d1cf2;
L082d1c76:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 15));
    r2 = sh_lsl(r3, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082d1c9c;
L082d1c7c:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r2;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r4));
    r1 = (r1 & 0x0000000Fu);
    r2 = (r2 | sh_lsl(r1, 8u));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r1 = 0x060CB0FBu;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_081fd344(r0, r1, r2, r3);
L082d1c9c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 252));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d1b8e;
L082d1ca6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r2 = (r3 & 0x00000030u);
    r3 = sh_lsl(r3, 0x0000001Bu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082d1cbe;
L082d1cb0:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    if (r3 != 0) goto L082d1cbe;
L082d1cb4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 14));
    r3 = (r3 | 0x00000080u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 14)) = (uint8_t)r3;
    goto L082d1b8e;
L082d1cbe:
    { int64_t _d = (int64_t)(r2) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000010u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d1cde;
L082d1cc2:
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r7 + 14)));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L082d1cde;
L082d1cca:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 &= ~0x00000030u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 14));
    r3 = (r3 & ~0x00000080u) | ((r2 << 7) & 0x00000080u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 14)) = (uint8_t)r3;
L082d1cde:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    r3 = r3 + r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -2)) = (uint8_t)r2;
L082d1ce8:
    r0 = r4;
    r0 = ext_082d1b40(r0, r1, r2, r3);
L082d1cee:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d1b9c;
L082d1cf2:
    r1 = 0x083306FBu;
    r0 = 0x0832E881u;
    r2 = 0x04DCu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082d1b9c;
L082d1d00:
    { int64_t _d = (int64_t)(r5) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000040u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d1d08;
L082d1d04:
    { int64_t _d = (int64_t)(r5) - (0x00000080u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000080u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d1cee;
L082d1d08:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d029c(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L082d1d50;
L082d1d12:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r4));
    r3 = (r3 & 0x0000000Fu);
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_082d1868(r0, r1, r2, r3);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r3 = (r3 >> 4) & 0x00000003u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r3 = (r3 >> 6) & 0x00000003u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9)) = (uint8_t)r3;
    r0 = r4;
    r0 = ext_082d1b46(r0, r1, r2, r3);
    goto L082d1cee;
L082d1d50:
    r1 = 0x00000013u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd14(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d1b9a;
L082d1d60:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r4));
    r3 = r3 + r0;
    r1 = (r1 & 0x0000000Fu);
    r2 = (r2 | sh_lsl(r1, 8u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint16_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r2;
    goto L082d1bc0;
    return r0;
}
