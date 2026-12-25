/*
 * app_fn_08214080 -- S865 stock function at 0x08214080.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 7/7 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08214080__08214080.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ec9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ed80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082114b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212ec4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08214650(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08214e18(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t fn_08214080(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08214080;
L08214080:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r3;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r5 = r1;
    r0 = ext_082114b8(r0, r1, r2, r3);
    r7 = r0;
    r0 = r4;
    r0 = ext_08214e18(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08214132;
L0821409a:
    r4 = 0x142330A8u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 14));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 16));
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 164));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 17));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 18));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint16_t)r3;
    r0 = r8;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 20));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint16_t)r3;
    r0 = ext_0820ec9c(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9)) = (uint8_t)r0;
    r0 = ext_08212ec4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 14));
    { int64_t _d = (int64_t)(r7) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r0)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = (r3 | 0x00000001u);
    }
    if (!fZ) {
        r3 = (r3 & 0x000000FEu);
    }
    r2 = sh_lsl(r2, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = (r3 | 0x00000002u);
    }
    if (!fN) {
        r3 = (r3 & 0x000000FDu);
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 20));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082140fe;
L082140e6:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 164));
    r0 = ext_0820ed80(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = (r3 | 0x00000004u);
    }
    if (!fZ) {
        r3 = (r3 & ~0x00000004u);
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10)) = (uint8_t)r3;
L082140fe:
    r2 = 0x1423300Cu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r1 = 0x060771FAu;
    r0 = 0x08339484u;
    { int64_t _d = (int64_t)(r2) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r7)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = (r3 | 0x00000008u);
    }
    if (!fZ) {
        r3 = (r3 & 0x000000F7u);
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 170));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 11)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L08214132:
    if (r6 == 0) goto L08214162;
L08214134:
    r4 = 0x142330A8u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 11));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r3;
    r0 = ext_0820ec9c(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9)) = (uint8_t)r0;
    r0 = ext_08214650(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    r1 = 0x06077254u;
    { int64_t _d = (int64_t)(r6) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r0)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = (r3 | 0x00000001u);
    }
    if (!fZ) {
        r3 = (r3 & 0x000000FEu);
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10)) = (uint8_t)r3;
    r0 = 0x08339484u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L08214162:
    r1 = 0x142330A8u;
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
