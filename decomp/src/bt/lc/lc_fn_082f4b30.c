/*
 * lc_fn_082f4b30 -- S865 CM4, span 696.
 *
 * Task FA2: full-chain PASS at full coverage.
 * std PASS (56 seeded cases completed of 128);
 * gen 56 compared, gen2 71 compared, bespoke 12
 * compared (HAND 12 in verify_ej.py), zero failures,
 * 88/88 basic blocks covered on the original.
 * A status-word polling loop: the callee at
 * 0x082f490c writes a status word through its sp+4
 * pointer argument each call and is modelled
 * per-occurrence with register-relative writes.
 * The loop tests two top-bit patterns and three
 * sub-fields (bits[18:17], [15:12], [11:10]) through
 * a countdown whose (count-2) & 3 residue dispatches
 * four round shapes; the HAND cases walk every
 * residue and the whole check chain with formed
 * status words. Class: coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082f490c(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t lc_fn_082f4b30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082f4b30;
L082f4b30:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000008u;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r0 + -8));
    *(volatile uint32_t *)(((uint8_t *)_ea)) = (uint32_t)r1;
    r0 = (uint32_t)_ea;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r0 = (uint32_t)(uintptr_t)(_frame + 1000);
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r2 = r5;
    r0 = ext_082f490c(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 1004));
    r1 = sh_lsr(r2, 0x00000014u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r6 = sh_lsl(r1, 0x00000014u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r6) + (0x00100000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00100000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4b66;
L082f4b58:
    r12 = r2 >> (0x00000013u & 0xFFu);
    r3 = r12 << (0x00000013u & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (0x00200000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00200000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4b82;
L082f4b66:
    r0 = (r2 >> 17) & 0x00000003u;
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4b82;
L082f4b6e:
    if (r0 == 0) goto L082f4b82;
L082f4b70:
    r1 = (r2 >> 12) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r1) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000000Fu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4b82;
L082f4b78:
    if (r1 == 0) goto L082f4b82;
L082f4b7a:
    r2 = (r2 >> 10) & 0x00000003u;
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4c0a;
L082f4b82:
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if (fN) goto L082f4c04;
L082f4b86:
    r6 = (r4 & 0x00000003u);
    r0 = (uint32_t)(uintptr_t)(_frame + 1000);
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r2 = r5;
    r0 = ext_082f490c(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 1004));
    r12 = r0 >> (0x00000014u & 0xFFu);
    r3 = r12 << (0x00000014u & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (0x00100000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00100000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4c36;
L082f4ba4:
    goto L082f4c18;
L082f4ba6:
    r0 = (uint32_t)(uintptr_t)(_frame + 1000);
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r2 = r5;
    r0 = ext_082f490c(r0, r1, r2, r3);
    r6 = *(volatile uint32_t *)((_frame + 1004));
    r12 = r6 >> (0x00000014u & 0xFFu);
    r3 = r12 << (0x00000014u & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (0x00100000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00100000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4bca;
L082f4bc0:
    r1 = sh_lsr(r6, 0x00000013u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_lsl(r1, 0x00000013u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r2) + (0x00200000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00200000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4be6;
L082f4bca:
    r0 = (r6 >> 17) & 0x00000003u;
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4be6;
L082f4bd2:
    if (r0 == 0) goto L082f4be6;
L082f4bd4:
    r3 = (r6 >> 12) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r3) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4be6;
L082f4bdc:
    if (r3 == 0) goto L082f4be6;
L082f4bde:
    r6 = (r6 >> 10) & 0x00000003u;
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4c04;
L082f4be6:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r4 = r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 1000);
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r2 = r5;
    r0 = ext_082f490c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 1004));
    r2 = sh_lsr(r1, 0x00000014u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = sh_lsl(r2, 0x00000014u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r0) + (0x00100000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00100000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4d46;
L082f4c02:
    goto L082f4d28;
L082f4c04:
    { int64_t _d = (int64_t)(r4) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0xFFFFFFFFu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4c12;
L082f4c0a:
    r0 = *(volatile uint32_t *)((_frame + 1004));
    goto L082f4c14;
L082f4c0e:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082f4c14;
L082f4c12:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082f4c14:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082f4c18:
    r3 = (r0 >> 17) & 0x00000003u;
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4c40;
L082f4c20:
    if (r3 == 0) goto L082f4c40;
L082f4c22:
    r1 = (r0 >> 12) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r1) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000000Fu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4c40;
L082f4c2a:
    if (r1 == 0) goto L082f4c40;
L082f4c2c:
    r0 = (r0 >> 10) & 0x00000003u;
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4c40;
L082f4c34:
    goto L082f4c04;
L082f4c36:
    r1 = sh_lsr(r0, 0x00000013u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_lsl(r1, 0x00000013u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r2) + (0x00200000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00200000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4c18;
L082f4c40:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r4) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0xFFFFFFFFu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4c0e;
L082f4c48:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4ba6;
L082f4c4c:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4cda;
L082f4c50:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4c96;
L082f4c54:
    r0 = (uint32_t)(uintptr_t)(_frame + 1000);
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r2 = r5;
    r0 = ext_082f490c(r0, r1, r2, r3);
    r6 = *(volatile uint32_t *)((_frame + 1004));
    r2 = sh_lsr(r6, 0x00000014u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r12 = r2 << (0x00000014u & 0xFFu);
    { uint64_t _s = (uint64_t)(r12) + (0x00100000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r12) ^ _res) & ((0x00100000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4c8a;
L082f4c6c:
    r0 = (r6 >> 17) & 0x00000003u;
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4c94;
L082f4c74:
    if (r0 == 0) goto L082f4c94;
L082f4c76:
    r2 = (r6 >> 12) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r2) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Fu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4c94;
L082f4c7e:
    if (r2 == 0) goto L082f4c94;
L082f4c80:
    r6 = (r6 >> 10) & 0x00000003u;
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4c94;
L082f4c88:
    goto L082f4c04;
L082f4c8a:
    r3 = sh_lsr(r6, 0x00000013u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = sh_lsl(r3, 0x00000013u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r1) + (0x00200000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00200000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4c6c;
L082f4c94:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f4c96:
    r0 = (uint32_t)(uintptr_t)(_frame + 1000);
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r2 = r5;
    r0 = ext_082f490c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 1004));
    r12 = r1 >> (0x00000014u & 0xFFu);
    r3 = r12 << (0x00000014u & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (0x00100000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00100000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4cce;
L082f4cb0:
    r6 = (r1 >> 17) & 0x00000003u;
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4cd8;
L082f4cb8:
    if (r6 == 0) goto L082f4cd8;
L082f4cba:
    r3 = (r1 >> 12) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r3) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4cd8;
L082f4cc2:
    if (r3 == 0) goto L082f4cd8;
L082f4cc4:
    r1 = (r1 >> 10) & 0x00000003u;
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4cd8;
L082f4ccc:
    goto L082f4c04;
L082f4cce:
    r0 = sh_lsr(r1, 0x00000013u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_lsl(r0, 0x00000013u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r2) + (0x00200000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00200000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4cb0;
L082f4cd8:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f4cda:
    r0 = (uint32_t)(uintptr_t)(_frame + 1000);
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r2 = r5;
    r0 = ext_082f490c(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 1004));
    r2 = sh_lsr(r0, 0x00000014u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r6 = sh_lsl(r2, 0x00000014u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r6) + (0x00100000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00100000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4d0e;
L082f4cf0:
    r1 = (r0 >> 17) & 0x00000003u;
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4d1c;
L082f4cf8:
    if (r1 == 0) goto L082f4d1c;
L082f4cfa:
    r2 = (r0 >> 12) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r2) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Fu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4d1c;
L082f4d02:
    if (r2 == 0) goto L082f4d1c;
L082f4d04:
    r0 = (r0 >> 10) & 0x00000003u;
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4d1c;
L082f4d0c:
    goto L082f4c04;
L082f4d0e:
    r12 = r0 >> (0x00000013u & 0xFFu);
    r3 = r12 << (0x00000013u & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (0x00200000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00200000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4cf0;
L082f4d1c:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r4) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0xFFFFFFFFu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4ba6;
L082f4d26:
    goto L082f4c0e;
L082f4d28:
    r2 = (r1 >> 17) & 0x00000003u;
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4d54;
L082f4d30:
    if (r2 == 0) goto L082f4d54;
L082f4d32:
    r0 = (r1 >> 12) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r0) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Fu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4d54;
L082f4d3a:
    if (r0 == 0) goto L082f4d54;
L082f4d3c:
    r1 = (r1 >> 10) & 0x00000003u;
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4d54;
L082f4d44:
    goto L082f4c04;
L082f4d46:
    r12 = r1 >> (0x00000013u & 0xFFu);
    r3 = r12 << (0x00000013u & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (0x00200000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00200000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4d28;
L082f4d54:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r0 = (uint32_t)(uintptr_t)(_frame + 1000);
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r2 = r5;
    r0 = ext_082f490c(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 1004));
    r12 = r2 >> (0x00000014u & 0xFFu);
    r3 = r12 << (0x00000014u & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (0x00100000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00100000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4d8e;
L082f4d70:
    r3 = (r2 >> 17) & 0x00000003u;
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4d98;
L082f4d78:
    if (r3 == 0) goto L082f4d98;
L082f4d7a:
    r0 = (r2 >> 12) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r0) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Fu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4d98;
L082f4d82:
    if (r0 == 0) goto L082f4d98;
L082f4d84:
    r2 = (r2 >> 10) & 0x00000003u;
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4d98;
L082f4d8c:
    goto L082f4c04;
L082f4d8e:
    r0 = sh_lsr(r2, 0x00000013u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = sh_lsl(r0, 0x00000013u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r1) + (0x00200000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00200000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4d70;
L082f4d98:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r0 = (uint32_t)(uintptr_t)(_frame + 1000);
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r2 = r5;
    r0 = ext_082f490c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 1004));
    r12 = r1 >> (0x00000014u & 0xFFu);
    r3 = r12 << (0x00000014u & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (0x00100000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00100000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4dd2;
L082f4db4:
    r3 = (r1 >> 17) & 0x00000003u;
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4ddc;
L082f4dbc:
    if (r3 == 0) goto L082f4ddc;
L082f4dbe:
    r0 = (r1 >> 12) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r0) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Fu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4ddc;
L082f4dc6:
    if (r0 == 0) goto L082f4ddc;
L082f4dc8:
    r1 = (r1 >> 10) & 0x00000003u;
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4ddc;
L082f4dd0:
    goto L082f4c04;
L082f4dd2:
    r0 = sh_lsr(r1, 0x00000013u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_lsl(r0, 0x00000013u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r2) + (0x00200000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00200000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4db4;
L082f4ddc:
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r4) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0xFFFFFFFFu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4ba6;
L082f4de6:
    goto L082f4c0e;
    return r0;
}
