/*
 * app_fn_0835802c -- S865 stock function at 0x0835802C.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 6/6 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0835802c__0835802c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08357fac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e6c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08361e30(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_0835802c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0835802c;
L0835802c:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 232));
    r4 = r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r5 = r5 + r0;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 10));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = r3 & 0xFFFFu;
    r3 = (uint32_t)((int32_t)(r3 << 16) >> 16);
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L0835810a;
L08358048:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = 0x00000008u;
    }
    if (fN) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    }
    if (fN) {
        r3 = 0x00000001u;
    }
    if (fN) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 334)) = (uint8_t)r3;
    }
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 276));
    r3 = (r3 | 0x00000080u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 276)) = (uint8_t)r3;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 128));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 276));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = 0x00000001u;
    }
    r3 = (r3 & ~0x00000040u) | ((r2 << 6) & 0x00000040u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 276)) = (uint8_t)r3;
    r3 = (r3 & 0x00000040u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 292));
    }
    r1 = 0x00000000u - r1;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = 0x00000001u;
    }
    r1 = r1 & 0xFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 292)) = (uint16_t)r2;
    if (r3 != 0) goto L0835810c;
L08358096:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 284));
L0835809a:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 284)) = (uint16_t)r3;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4;
    r0 = r5;
    r0 = ext_08357fac(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 163)) = (uint8_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 228)) = (uint8_t)r6;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r3 = r2 * r3 + r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 156)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    r1 = 0x00000025u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r2 * r3 + r3;
    r2 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r1);
    r3 = r3 - r1 * r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 160)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 136)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 142)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 138)) = (uint16_t)r3;
    r0 = r3 & 0xFFFFu;
    r3 = 0x2710u;
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4 + 0x00000070u;
    r1 = r4 + 0x00000060u;
    r0 = ext_0835e6c4(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 229));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 232));
    r0 = ext_08361e30(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 232)) = (uint32_t)r6;
L0835810a:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0835810c:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835809a;
    return r0;
}
