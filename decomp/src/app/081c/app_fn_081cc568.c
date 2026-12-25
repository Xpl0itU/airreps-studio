/*
 * app_fn_081cc568 -- S865 stock function at 0x081CC568.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 15/15 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081cc568__081cc568.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08308fc0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_081cc568(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081cc568;
L081cc568:
    { int64_t _d = (int64_t)(r0) - (0x0000001Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000001Cu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(_frame + 1016) = r3;
    *(uint32_t *)(_frame + 1020) = lr_;
    if ((fC && !fZ)) goto L081cc5e8;
L081cc56e:
    r3 = sh_lsr(r0, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r0 & 0x0000001Fu);
    r0 = r2 << (r0 & 0xFFu);
    if (r1 != 0) goto L081cc594;
L081cc57c:
    r2 = 0x040243CCu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = r2 + sh_lsl(r3, 2u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 104)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 176)) = (uint32_t)r0;
L081cc58a:
    r0 = 0x00000064u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308fc0(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081cc592:
    r3 = *(uint32_t *)(_frame + 1016);
    return r0;
L081cc594:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081cc5a8;
L081cc598:
    r2 = 0x040243CCu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = r2 + sh_lsl(r3, 2u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 104)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 168)) = (uint32_t)r0;
    goto L081cc58a;
L081cc5a8:
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081cc5c0;
L081cc5ac:
    r2 = 0x040243CCu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = r2 + sh_lsl(r3, 2u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 112)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 176)) = (uint32_t)r0;
L081cc5ba:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 144)) = (uint32_t)r0;
    goto L081cc58a;
L081cc5c0:
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081cc5d4;
L081cc5c4:
    r2 = 0x040243CCu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = r2 + sh_lsl(r3, 2u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 112)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 168)) = (uint32_t)r0;
    goto L081cc5ba;
L081cc5d4:
    { int64_t _d = (int64_t)(r1) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000004u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081cc5e8;
L081cc5d8:
    r2 = 0x040243CCu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = r2 + sh_lsl(r3, 2u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 112)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 136)) = (uint32_t)r0;
    goto L081cc58a;
L081cc5e8:
    r0 = ~0x00000001u;
    goto L081cc592;
    return r0;
}
