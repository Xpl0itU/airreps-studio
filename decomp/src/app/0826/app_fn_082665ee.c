/*
 * app_fn_082665ee -- S865 stock function at 0x082665EE.
 *
 * C conversion (Task FR, 2026-12-20) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task FR run, 2026-12-20): byte ladder across GCC
 * 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0 (no byte-identical build); semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 9/9 (full). Pool-relocation class: the literal-pool word lies outside the census span; the faithful VMA runner's verdict decides (Task FQ conviction, ae2_probe pool retry).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082665ee__082665ee.c.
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
uint32_t fn_082665ee(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082665ee;
L082665ee:
    { int64_t _d = (int64_t)(r1) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000004u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08266612;
L082665f2:
    r12 = (r0 & 0x00000003u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826662c;
L082665f8:
    r12 = 0x00000004u - r12;
    { int64_t _d = (int64_t)(r12) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000002u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r2;
        r0 += 1;
    }
    r1 = r1 - r12;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0)) = (uint16_t)r2;
        r0 += 2;
    }
    goto L0826662c;
L08266612:
    r12 = sh_lsl(r1, 0x0000001Fu);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r2;
        r0 += 1;
    }
    if (fC) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r2;
        r0 += 1;
    }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r2;
        r0 += 1;
    }
    return r0;
L0826662c:
    *(volatile uint32_t *)((_frame + 1020)) = (uint32_t)lr_;
    r3 = r2;
    r12 = r2;
    lr_ = r2;
    { int64_t _d = (int64_t)(r1) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000020u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    if (!fC) goto L08266650;
L0826663a:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    r4 = r2;
    r5 = r2;
    r6 = r2;
    r7 = r2;
L08266646:
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r0 + 0) = r2;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r0 + 4) = r3;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r0 + 8) = r4;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r0 + 12) = r5;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r0 + 16) = r6;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r0 + 20) = r7;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r0 + 24) = r12;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r0 + 28) = lr_;
    r0 += 32;
    { int64_t _d = (int64_t)(r1) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000020u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    if (fC) goto L08266646;
L0826664e:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
L08266650:
    r1 = sh_lsl(r1, 0x0000001Cu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)r0 + 0) = r2;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)r0 + 4) = r3;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)r0 + 8) = r12;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)r0 + 12) = lr_;
        r0 += 16;
    }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)r0 + 0) = r2;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)r0 + 4) = r3;
        r0 += 8;
    }
    lr_ = *(volatile uint32_t *)((_frame + 1020));
    r1 = sh_lsl(r1, 0x00000002u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r2;
        r0 += 4;
    }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        return r0;
    }
    return r0;
}
