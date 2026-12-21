/*
 * app_fn_081dec34 -- S865 stock function at 0x081DEC34.
 *
 * C conversion (Task FV, 2026-12-20) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task FV run, 2026-12-20): byte ladder across GCC
 * 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0 (no byte-identical build); semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 8/8 (full).
 * Winning candidate source: gen_band — tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fv/cand/sim/fn_081dec34__081dec34.c.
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
uint32_t fn_081dec34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081dec34;
L081dec34:
    *(uint32_t *)(_frame + 1020) = r4;
    r2 = 0x0830A4D8u;
    r3 = r0;
    r4 = r1;
    _ea = (uintptr_t)r2;
    r0 = *(volatile uint32_t *)((uint8_t *)_ea + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)_ea + 4);
    r2 = *(volatile uint32_t *)((uint8_t *)_ea + 8);
    r12 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000010u;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 - 12)) = r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 - 8)) = r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 - 4)) = r2;
    if (fZ) goto L081dec70;
L081dec4c:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dec74;
L081dec50:
    if (r3 != 0) goto L081dec78;
L081dec52:
    r2 = 0xA2080050u;
L081dec54:
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000010u;
    r3 = r1 + sh_lsl(r3, 2u);
    r4 = r4 & 0xFFFFu;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -12));
    r4 = (r4 | sh_lsl(r1, 16u));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r4;
    r4 = *(volatile uint32_t *)((_frame + 1020));
    return r0;
L081dec70:
    r2 = 0xA2080054u;
    goto L081dec54;
L081dec74:
    r2 = 0xA2080058u;
    goto L081dec54;
L081dec78:
    r4 = *(volatile uint32_t *)((_frame + 1020));
    return r0;
    return r0;
}
