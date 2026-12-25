/*
 * app_fn_08339cb0 -- S865 stock function at 0x08339CB0.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 14/14 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08339cb0__08339cb0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833979c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08339948(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833fee0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08340000(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08339cb0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08339cb0;
L08339cb0:
    r0 = (r0 & 0x00000007u);
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(_frame + 992) = r3;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    if (fZ) goto L08339cd2;
L08339cbc:
    if ((fC && !fZ)) goto L08339cc8;
L08339cbe:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08339ccc;
L08339cc2:
    r0 = ext_08339948(r0, r1, r2, r3);
    goto L08339ccc;
L08339cc8:
    { int64_t _d = (int64_t)(r0) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000005u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08339cc2;
L08339ccc:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(_frame + 992);
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L08339cd2:
    r4 = 0xA2040000u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08339ccc;
L08339cdc:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 516));
    r9 = 0x00020787u;
    r2 = 0x00000061u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x007F0000u) | ((r2 << 16) & 0x007F0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 516)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    r3 = (r3 | 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    r3 = (r3 | 0x00000100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0833fee0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r0 = 0x07ED6B40u;
    r3 = (r3 | 0x01000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    r3 &= ~0x001F0000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r0 = ext_08340000(r0, r1, r2, r3);
    r5 = 0x00000020u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r0;
    r7 = 0x00000007u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r5;
L08339d2e:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r2 = (r5 & 0x0000003Fu);
    if (!fZ) goto L08339d6c;
L08339d36:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    r0 = 0x17C841C0u;
    r9 = 0x00061697u;
    r3 = (r3 & ~0x3F000000u) | ((r2 << 24) & 0x3F000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r0 = ext_08340000(r0, r1, r2, r3);
    r5 = 0x00000010u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0xA2040000u;
    r8 = r0;
    r7 = 0x00000006u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r5;
L08339d56:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r2 = (r5 & 0x0000001Fu);
    if (!fZ) goto L08339da8;
L08339d5e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    r3 = (r3 & ~0x001F0000u) | ((r2 << 16) & 0x001F0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    goto L08339ccc;
L08339d6c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r3 &= ~0x01000000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    r3 = (r3 & ~0x3F000000u) | ((r2 << 24) & 0x3F000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0833fee0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r3 = (r3 | 0x01000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    r1 = r8;
    r0 = 0x00000010u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0833979c(r0, r1, r2, r3);
    r3 = sh_lsr(r6, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r0) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r9)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r6 = r3 - r6;
    }
    if ((fC && !fZ)) {
        r5 = r5 + r6;
    }
    if ((!fC || fZ)) {
        r5 = r5 + r3;
    }
    r5 = r5 & 0xFFu;
    r6 = r3;
    goto L08339d2e;
L08339da8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r3 &= ~0x01000000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    r3 = (r3 & ~0x001F0000u) | ((r2 << 16) & 0x001F0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0833fee0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r3 = (r3 | 0x01000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    r1 = r8;
    r0 = 0x0000000Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0833979c(r0, r1, r2, r3);
    r3 = sh_lsr(r6, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r0) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r9)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r6 = r3 - r6;
    }
    if ((fC && !fZ)) {
        r5 = r5 + r6;
    }
    if ((!fC || fZ)) {
        r5 = r5 + r3;
    }
    r5 = r5 & 0xFFu;
    r6 = r3;
    goto L08339d56;
    return r0;
}
