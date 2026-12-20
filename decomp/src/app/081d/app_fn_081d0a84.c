/*
 * app_fn_081d0a84 -- S865 stock function at 0x081D0A84.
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
 * coverage 10/10 (full). Pool-relocation class: the literal-pool word lies outside the census span; the faithful VMA runner's verdict decides (Task FQ conviction, ae2_probe pool retry). Steering: directed cases covered the blocks the standard sweep missed; every steered case strict-compared equal.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081d0a84__081d0a84.c.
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
uint32_t fn_081d0a84(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d0a84;
L081d0a84:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x0830C904u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r0 << 2)));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r4 | 0x00000022u);
    if (fZ) goto L081d0ad6;
L081d0a98:
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d0aa8;
L081d0a9c:
    if (r2 != 0) goto L081d0aee;
L081d0a9e:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 12));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint32_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 68)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 20));
    goto L081d0ab4;
L081d0aa8:
    r0 = (r4 | 0x00000072u);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 12));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint32_t)r4;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 16));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 68)) = (uint32_t)r4;
L081d0ab4:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r2 = sh_lsl(r2, 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r2 & 0xFFu;
L081d0abc:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 148)) = (uint32_t)r2;
L081d0ac0:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 2));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 | 0x00000004u);
    }
    if (!fZ) {
        r0 = (r0 & ~0x00000004u);
    }
    r2 = 0x0000001Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 28)) = (uint32_t)r2;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L081d0ad6:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 16));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint32_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 68)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 22));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r2 = sh_lsl(r2, 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r2 & 0xFFu;
    r2 = (r2 | 0x00000001u);
    goto L081d0abc;
L081d0aee:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24)) = (uint32_t)r2;
    goto L081d0ac0;
    return r0;
}
