/*
 * app_fn_082eb418 -- S865 stock function at 0x082EB418.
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
 * coverage 6/6 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082eb418__082eb418.c.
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
uint32_t fn_082eb418(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082eb418;
L082eb418:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 328));
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)((int32_t)r1 >> (0x00000008u & 0xFFu));
    if ((fN != fV)) goto L082eb450;
L082eb426:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r5 = r5 + r4;
    { int64_t _d = (int64_t)(r5) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r6)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    }
    r2 = r2 + r3;
    /* itett: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r6 = r4 + 0x00000001u;
    }
    if (fC) {
        r4 = 0xFFFFFFFFu;
    }
    if (!fC) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24)) = (uint32_t)r6;
    }
    if (!fC) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r4)) = (uint8_t)r2;
    }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r4 = 0x00000000u;
    }
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 332));
    r2 = (r2 | r4);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 332)) = (uint32_t)r2;
L082eb450:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 36));
    if (r2 == 0) goto L082eb488;
L082eb454:
    r2 = r3 + 0x000000FFu;
L082eb458:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r4 = r4 + r3;
    { int64_t _d = (int64_t)(r4) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r5)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    }
    if (!fC) {
        r5 = r3 + 0x00000001u;
    }
    if (fC) {
        r4 = 0xFFFFFFFFu;
    }
    if (!fC) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24)) = (uint32_t)r5;
    }
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3)) = (uint8_t)r2;
    }
    if (!fC) {
        r4 = 0x00000000u;
    }
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 332));
    r3 = (r3 | r4);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 332)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 36));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 36)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082eb458;
L082eb488:
    r1 = r1 & 0xFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 328)) = (uint32_t)r1;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
