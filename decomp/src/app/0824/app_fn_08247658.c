/*
 * app_fn_08247658 -- S865 stock function at 0x08247658.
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
 * coverage 3/3 (full). Pool-relocation class: the literal-pool word lies outside the census span; the faithful VMA runner's verdict decides (Task FQ conviction, ae2_probe pool retry).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08247658__08247658.c.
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
uint32_t fn_08247658(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08247658;
L08247658:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x1423AD10u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r2 == 0) goto L082476b6;
L08247660:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1));
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 5));
    r4 = (r4 | sh_lsl(r2, 8u));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 3));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r1 = (r1 | sh_lsl(r2, 8u));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 146));
    r6 = 0x00000002u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0x00000006u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = (uint32_t)((int32_t)(int16_t)(r5 & 0xFFFFu) * (int32_t)(int16_t)(r2 & 0xFFFFu) + (int32_t)r6);
    r0 = (r0 | sh_lsl(r7, 8u));
    { uint64_t _s = (uint64_t)(r3) + (r5);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r0 = (uint32_t)((int32_t)(r0 << 16) >> 20);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + r5)) = (uint16_t)r0;
    r1 = (uint32_t)((int32_t)(r1 << 16) >> 20);
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = 0x00000018u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = (uint32_t)((int32_t)(r4 << 16) >> 20);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint16_t)r1;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2)) = (uint16_t)r4;
    r1 = (uint32_t)(r0 == 0 ? 0 : ((int32_t)r2 == (-2147483647 - 1) && (int32_t)r0 == -1) ? (-2147483647 - 1) : (int32_t)r2 / (int32_t)r0);
    r2 = r2 - r0 * r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 146)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 147));
    { int64_t _d = (int64_t)(r2) - (0x00000017u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000017u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r2 = r2 + 0x00000001u;
    }
    if ((!fC || fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 147)) = (uint8_t)r2;
    }
L082476b6:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
