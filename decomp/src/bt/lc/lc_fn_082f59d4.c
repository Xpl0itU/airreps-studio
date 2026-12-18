/*
 * lc_fn_082f59d4 -- S865 stock function at 0x082f59d4.
 *
 * C conversion (Task EZ2, 2026-12-18) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, full chain, 2026-12-18): standard seeded differential PASS (41 completed of 128; the record faults on most seeded inputs); generic directed corpora 61+19 compared, zero failures; bespoke 5 compared, zero failures (CQ corpus + 4 hand clones); block coverage 70/70.
 * The record sat at 60/70 through Tasks EY/EZ: the 10 residual blocks stood behind narrow entry-state formation on the CQ base case (41/70 alone). Closed by hand clones of that base case in verify_ej.py (HAND 0x082f59d4; the EY corpus-clone pattern, base seed kept): C1 forms N=1/F=1 with the first ext_082f58d8 return 2, covering the r8==1 arm 0x082f5a5a, the join 0x082f5a70, the len-2 copy-section blocks 0x082f5cbc/0x082f5d5c and the endgame pair 0x082f5ee6/0x082f5eea; C2 forms sl=8 with the field-0xd return 0x1000 (its >>11 field is 2), covering 0x082f5b70/0x082f5b76; C3 forms the field-7 return 0xa8, whose size computation exceeds 0x16, covering the reject exit 0x082f5bcc; C4 forms the first return 6, covering the Duff-switch exit 0x082f5fc0.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_082f58d8(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t lc_fn_082f59d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082f59d4;
L082f59d4:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r1;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 56));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r4;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 40));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 36));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 28));
    r0 = *(volatile uint32_t *)((_frame + 952));
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r6;
    r7 = *(volatile uint32_t *)((_frame + 952));
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 24));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 72));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r4;
    r2 = *(volatile uint32_t *)((_frame + 952));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 16));
    if (r3 == 0) goto L082f5a08;
L082f5a04:
    { uint64_t _s = (uint64_t)(r1) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    goto L082f5a0a;
L082f5a08:
    r0 = *(volatile uint32_t *)((_frame + 972));
L082f5a0a:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1));
    r7 = (r6 | sh_lsl(r1, 8u));
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    r3 = (r4 | sh_lsl(r7, 8u));
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 3));
    r2 = (r9 | sh_lsl(r3, 8u));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint32_t)r2;
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint32_t)r0;
    r1 = 0x00000020u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint32_t)r1;
    r6 = 0x08334478u;
    r11 = r6 + 0x00000005u;
    r7 = *(volatile uint32_t *)((_frame + 944));
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r11 = r6;
    }
    r4 = *(volatile uint32_t *)((_frame + 952));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 88));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 76));
    r3 = r3 + r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 88)) = (uint32_t)r3;
    r0 = r5;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11));
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 956));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r0;
    r6 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 92)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r8) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000001u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f5a72;
L082f5a5a:
    r0 = r5;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 1));
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r6 = *(volatile uint32_t *)((_frame + 956));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r0;
    r9 = r11 + 0x00000003u;
    r7 = *(volatile uint32_t *)((_frame + 944));
    if (r7 == 0) goto L082f5ab0;
L082f5a70:
    goto L082f5ac2;
L082f5a72:
    r9 = r11 + 0x00000003u;
    r0 = r5;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 2));
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r7 = *(volatile uint32_t *)((_frame + 956));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)((_frame + 944));
    if (r0 != 0) goto L082f5ac2;
L082f5a88:
    { int64_t _d = (int64_t)(r8) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000002u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f5ab0;
L082f5a8e:
    r0 = r5;
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r3 = 0xFFFFFFFFu;
    r4 = *(volatile uint32_t *)((_frame + 956));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    r2 = sh_lsr(r0, 0x00000004u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 104)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 200)) = (uint32_t)r3;
    r1 = (r0 & 0x0000000Fu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 296)) = (uint32_t)r1;
    goto L082f5ac2;
L082f5ab0:
    r0 = 0xFFFFFFFFu;
    r4 = *(volatile uint32_t *)((_frame + 956));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r0;
    r0 = r5;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082f58d8(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 104)) = (uint32_t)r0;
L082f5ac2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r11 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f5c48;
L082f5ad2:
    r2 = *(volatile uint32_t *)((_frame + 956));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r1;
    r6 = sh_lsl(r10, 3u) - r10;
    r7 = sh_lsl(r6, 0x00000003u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r7;
    goto L082f5c3c;
L082f5ae4:
    r0 = r5;
    r1 = 0x00000015u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r4 = r6;
    r3 = sh_lsr(r0, 0x00000009u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12)) = (uint32_t)r3;
    r0 = (r0 >> 0) & 0x000001FFu;
    { int64_t _d = (int64_t)(r0) - (0x00000120u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000120u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itee: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20)) = (uint32_t)r0;
    }
    if ((fC && !fZ)) {
        r3 = 0x00000120u;
    }
    if ((fC && !fZ)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20)) = (uint32_t)r3;
    }
    r0 = r5;
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082f58d8(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 32)) = (uint32_t)r0;
    r0 = r5;
    r1 = r11;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 100)) = (uint32_t)r0;
    r0 = r5;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r9 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f5b96;
L082f5b26:
    r0 = r5;
    r1 = 0x0000000Du;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r3 = sh_lsr(r0, 0x0000000Bu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 36)) = (uint32_t)r3;
    r2 = (r0 >> 10) & 0x00000001u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 72)) = (uint32_t)r2;
    r1 = (r0 >> 5) & 0x0000001Fu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 40)) = (uint32_t)r1;
    r0 = (r0 & 0x0000001Fu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 44)) = (uint32_t)r0;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 48)) = (uint32_t)r3;
    r0 = r5;
    r1 = 0x00000009u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r2 = (r0 & 0x00000007u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 84)) = (uint32_t)r2;
    r1 = (r0 >> 3) & 0x00000007u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 80)) = (uint32_t)r1;
    r0 = (r0 >> 6) & 0x00000007u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 76)) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 36));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f5ef8;
L082f5b6a:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f5f0a;
L082f5b70:
    { int64_t _d = (int64_t)(r10) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000008u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f5b7c;
L082f5b76:
    r0 = 0x00000024u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 24)) = (uint32_t)r0;
    goto L082f5b8e;
L082f5b7c:
    r1 = 0x00000012u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r1;
    goto L082f5b8e;
L082f5b82:
    { int64_t _d = (int64_t)(r10) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000008u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000036u;
    }
    if (!fZ) {
        r3 = 0x0000001Bu;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r3;
L082f5b8e:
    r3 = 0x00000120u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r3;
    goto L082f5bfc;
L082f5b96:
    r0 = r5;
    r1 = 0x0000000Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r2 = (r0 & 0x0000001Fu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 48)) = (uint32_t)r2;
    r1 = (r0 >> 5) & 0x0000001Fu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 44)) = (uint32_t)r1;
    r3 = (r0 >> 10) & 0x0000001Fu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 40)) = (uint32_t)r3;
    r0 = r5;
    r1 = 0x00000007u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r12 = r0 >> (0x00000003u & 0xFFu);
    r3 = r12 + 0x00000001u;
    r0 = (r0 & 0x00000007u);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = r0 + r3;
    { int64_t _d = (int64_t)(r0) - (0x00000016u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000016u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082f5bd8;
L082f5bcc:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint32_t *)((_frame + 956));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r5;
    r6 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 92)) = (uint32_t)r5;
    goto L082f5f14;
L082f5bd8:
    r2 = 0x08336C00u;
    lr_ = *(volatile uint32_t *)((_frame + 948));
    r9 = lr_ - r10;
    r3 = r3 + r9;
    r1 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r2 + (r3 << 1))));
    r3 = sh_asr(r1, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 24)) = (uint32_t)r3;
    r0 = r0 + r9;
    r0 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r2 + (r0 << 1))));
    r2 = sh_asr(r0, 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 28)) = (uint32_t)r2;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 36)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 72)) = (uint32_t)r1;
L082f5bfc:
    r2 = *(volatile uint32_t *)((_frame + 944));
    if (r2 != 0) goto L082f5c0a;
L082f5c00:
    r0 = r5;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082f58d8(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52)) = (uint32_t)r0;
L082f5c0a:
    r0 = r5;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r1 = sh_lsr(r0, 0x00000001u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r1;
    r0 = (r0 & 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56)) = (uint32_t)r0;
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x000000C0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x000000C0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { int64_t _d = (int64_t)(r7) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r8)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f5ae4;
L082f5c26:
    r7 = *(volatile uint32_t *)((_frame + 964));
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r6;
    r4 = *(volatile uint32_t *)((_frame + 960));
    r3 = r4 + 0x00000060u;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)((_frame + 968));
    r1 = *(volatile uint32_t *)((_frame + 964));
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082f5c48;
L082f5c3c:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082f5c26;
L082f5c42:
    r6 = *(volatile uint32_t *)((_frame + 960));
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082f5ae4;
L082f5c48:
    r0 = *(volatile uint32_t *)((_frame + 952));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 80));
    if (r7 == 0) goto L082f5c6c;
L082f5c4e:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r4 = *(volatile uint32_t *)((_frame + 972));
    r12 = r6 - r4;
    r3 = r12 - 0x00000004u;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082f5c6c;
L082f5c5e:
    r1 = *(volatile uint32_t *)((_frame + 952));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 72));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L082f5c6c;
L082f5c66:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 88));
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 88)) = (uint32_t)r7;
L082f5c6c:
    r6 = *(volatile uint32_t *)((_frame + 956));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f5d7c;
L082f5c76:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    _res = (r7 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f5c88;
L082f5c7e:
    r4 = *(volatile uint32_t *)((_frame + 976));
    r9 = r4 + 0x00000200u;
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L082f5c98;
L082f5c88:
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = *(volatile uint32_t *)((_frame + 976));
    r9 = r0 + 0x000001FFu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 511));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -5)) = (uint8_t)r2;
L082f5c98:
    r6 = sh_asr(r7, 0x00000001u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if (fN) goto L082f5d60;
L082f5c9e:
    r8 = r1;
    r3 = (r4 & 0x00000007u);
    r10 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + -1)) = (uint8_t)r10;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r9 + -2));
    r11 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r9 = (uint32_t)_ea;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r8 + -2));
    *(volatile uint8_t *)(((uint8_t *)_ea)) = (uint8_t)r11;
    r8 = (uint32_t)_ea;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f5f1c;
L082f5cbc:
    goto L082f5d5c;
L082f5cc8:
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -1)) = (uint8_t)r12;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r9 + -2));
    r0 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r9 = (uint32_t)_ea;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r8 + -2));
    *(volatile uint8_t *)(((uint8_t *)_ea)) = (uint8_t)r0;
    r8 = (uint32_t)_ea;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -1)) = (uint8_t)r2;
    r4 = r9;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r4 + -2));
    r3 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r4 = (uint32_t)_ea;
    r10 = r8;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r10 + -2));
    *(volatile uint8_t *)(((uint8_t *)_ea)) = (uint8_t)r3;
    r10 = (uint32_t)_ea;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + -1)) = (uint8_t)r0;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + -2)) = (uint8_t)r2;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -5)) = (uint8_t)r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -6)) = (uint8_t)r3;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -7)) = (uint8_t)r0;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -8)) = (uint8_t)r2;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -9)) = (uint8_t)r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -10));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -10)) = (uint8_t)r3;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -11));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -11)) = (uint8_t)r0;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -12));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -12)) = (uint8_t)r2;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -13));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -13)) = (uint8_t)r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -14));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -14)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r7) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000008u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r9 = r9 - 0x0000000Eu;
    r8 = r8 - 0x0000000Eu;
    { int64_t _d = (int64_t)(r7) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0xFFFFFFFFu)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f5cc8;
L082f5d5c:
    r1 = r1 - sh_lsl(r6, 1u);
L082f5d60:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1));
    r0 = (r6 | sh_lsl(r7, 8u));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 2));
    r4 = (r2 | sh_lsl(r0, 8u));
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 3));
    r3 = (r9 | sh_lsl(r4, 8u));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r1) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint32_t)r1;
L082f5d7c:
    r5 = *(volatile uint32_t *)((_frame + 980));
    r8 = r5 - 0x00000200u;
    r7 = *(volatile uint32_t *)((_frame + 972));
    r8 = r8 + r7;
    r10 = 0x00000000u;
    r6 = *(volatile uint32_t *)((_frame + 976));
L082f5d8c:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r10));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r10)) = (uint8_t)r0;
    r11 = r8 + r10;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 1));
    r12 = r6 + r10;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + 1)) = (uint8_t)r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + 2)) = (uint8_t)r3;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + 3)) = (uint8_t)r1;
    r10 = r10 + 0x00000004u;
    r2 = r10;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r10));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r10)) = (uint8_t)r5;
    r9 = r8 + r10;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1));
    r2 = r2 + r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1)) = (uint8_t)r7;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2)) = (uint8_t)r0;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3)) = (uint8_t)r4;
    r11 = r10 + 0x00000004u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r11));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r11)) = (uint8_t)r3;
    r12 = r8 + r11;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + 1));
    r11 = r11 + r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 1)) = (uint8_t)r1;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 2)) = (uint8_t)r2;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 3)) = (uint8_t)r5;
    r9 = r10 + 0x00000008u;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r9)) = (uint8_t)r7;
    r0 = r8 + r9;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1));
    r9 = r9 + r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1)) = (uint8_t)r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 2)) = (uint8_t)r3;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 3)) = (uint8_t)r1;
    r11 = r10 + 0x0000000Cu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r11));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r11)) = (uint8_t)r2;
    r12 = r8 + r11;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + 1));
    r11 = r11 + r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 1)) = (uint8_t)r5;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 2)) = (uint8_t)r7;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 3)) = (uint8_t)r0;
    r9 = r10 + 0x00000010u;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r9)) = (uint8_t)r4;
    r3 = r8 + r9;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r9 = r9 + r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1)) = (uint8_t)r1;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 2)) = (uint8_t)r2;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 3)) = (uint8_t)r5;
    r11 = r10 + 0x00000014u;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r11));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r11)) = (uint8_t)r7;
    r12 = r8 + r11;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + 1));
    r11 = r11 + r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 1)) = (uint8_t)r0;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 2)) = (uint8_t)r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 3)) = (uint8_t)r3;
    r9 = r10 + 0x00000018u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r9)) = (uint8_t)r1;
    r2 = r8 + r9;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1));
    r9 = r9 + r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1)) = (uint8_t)r5;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 2)) = (uint8_t)r7;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 3)) = (uint8_t)r0;
    r10 = r10 + 0x0000001Cu;
    { int64_t _d = (int64_t)(r10) - (0x00000200u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000200u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f5d8c;
L082f5ed0:
    r6 = *(volatile uint32_t *)((_frame + 956));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r4 = *(volatile uint32_t *)((_frame + 952));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 88));
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082f5efe;
L082f5edc:
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68));
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f5f04;
L082f5ee6:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 80));
    if (r5 != 0) goto L082f5f14;
L082f5eea:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = *(volatile uint32_t *)((_frame + 956));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r2;
    r0 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 92)) = (uint32_t)r2;
    r9 = r5;
    goto L082f5f14;
L082f5ef8:
    r9 = 0x00000000u;
    goto L082f5f14;
L082f5efe:
    r9 = 0x00000001u;
    goto L082f5f14;
L082f5f04:
    r9 = 0x00000001u;
    goto L082f5f14;
L082f5f0a:
    r2 = *(volatile uint32_t *)((_frame + 944));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f5b7c;
L082f5f12:
    goto L082f5b82;
L082f5f14:
    r0 = r9;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082f5f1c:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f5cc8;
L082f5f22:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f5fa6;
L082f5f26:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f5f94;
L082f5f2a:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f5f82;
L082f5f2e:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f5f70;
L082f5f32:
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f5f5e;
L082f5f36:
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f5f4c;
L082f5f3a:
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -1)) = (uint8_t)r12;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r9 + -2));
    r0 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r9 = (uint32_t)_ea;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r8 + -2));
    *(volatile uint8_t *)(((uint8_t *)_ea)) = (uint8_t)r0;
    r8 = (uint32_t)_ea;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L082f5f4c:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -1)) = (uint8_t)r2;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r9 + -2));
    r4 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r9 = (uint32_t)_ea;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r8 + -2));
    *(volatile uint8_t *)(((uint8_t *)_ea)) = (uint8_t)r4;
    r8 = (uint32_t)_ea;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L082f5f5e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -1)) = (uint8_t)r3;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r9 + -2));
    r10 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r9 = (uint32_t)_ea;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r8 + -2));
    *(volatile uint8_t *)(((uint8_t *)_ea)) = (uint8_t)r10;
    r8 = (uint32_t)_ea;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L082f5f70:
    r11 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -1)) = (uint8_t)r11;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r9 + -2));
    r12 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r9 = (uint32_t)_ea;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r8 + -2));
    *(volatile uint8_t *)(((uint8_t *)_ea)) = (uint8_t)r12;
    r8 = (uint32_t)_ea;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L082f5f82:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -1)) = (uint8_t)r0;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r9 + -2));
    r2 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r9 = (uint32_t)_ea;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r8 + -2));
    *(volatile uint8_t *)(((uint8_t *)_ea)) = (uint8_t)r2;
    r8 = (uint32_t)_ea;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L082f5f94:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -1)) = (uint8_t)r4;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r9 + -2));
    r3 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r9 = (uint32_t)_ea;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r8 + -2));
    *(volatile uint8_t *)(((uint8_t *)_ea)) = (uint8_t)r3;
    r8 = (uint32_t)_ea;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L082f5fa6:
    r10 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -1)) = (uint8_t)r10;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r9 + -2));
    r11 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r9 = (uint32_t)_ea;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r8 + -2));
    *(volatile uint8_t *)(((uint8_t *)_ea)) = (uint8_t)r11;
    r8 = (uint32_t)_ea;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { int64_t _d = (int64_t)(r7) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0xFFFFFFFFu)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f5cc8;
L082f5fc0:
    goto L082f5d5c;
    return r0;
}
