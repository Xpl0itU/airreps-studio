/*
 * app_fn_081ce8d0 -- S865 stock function at 0x081CE8D0.
 *
 * C conversion (Task FS, 2026-12-20) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task FS run, 2026-12-20): byte ladder across GCC
 * 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0 (no byte-identical build); semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 5/5 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081ce8d0__081ce8d0.c.
 */
#include <stdint.h>
#include <stddef.h>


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
uint32_t fn_081ce8d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ce8d0;
L081ce8d0:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    { int64_t _d = (int64_t)(r0) - (0x00000017u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000017u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x00000408u;
    *(volatile uint16_t *)((_frame + 1004)) = (uint16_t)r4;
    if ((fC && !fZ)) goto L081ce966;
L081ce8de:
    r4 = 0x0830C4AFu;
    r5 = 0x00000016u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 * r0 + r4;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 6));
    { int64_t _d = (int64_t)(r5) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x000000FFu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ce966;
L081ce8ee:
    r4 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000008u;
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r4 = r4 + 0x00000001u;
    }
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -4));
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 5));
    r1 = r1 + r4;
    r1 = r1 + 0xA2000000u;
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + 0x000C0000u;
    r6 = r4 << (r6 & 0xFFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r6;
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000008u;
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = r1 + 0x00000001u;
    }
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + -4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r2 = r2 + 0xA2000000u;
    r2 = r2 + 0x000C0000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + r1)) = (uint32_t)r6;
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000008u;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = r1 + 0x00000001u;
    }
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 7));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + -4));
    r3 = r3 + 0xA2000000u;
    r3 = r3 + 0x000C0000u;
    r1 = r4 << (r5 & 0xFFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r2)) = (uint32_t)r1;
    r3 = *(volatile uint8_t *)((_frame + 1024));
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000008u;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = r1 + 0x00000001u;
    }
    r5 = r5 + r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + -4));
    r3 = r3 + 0xA2000000u;
    r3 = r3 + 0x000C0000u;
    r4 = sh_lsl(r4, r5);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r2)) = (uint32_t)r4;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081ce962:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ce966:
    r0 = ~0x00000001u;
    goto L081ce962;
    return r0;
}
