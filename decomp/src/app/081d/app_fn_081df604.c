/*
 * app_fn_081df604 -- S865 stock function at 0x081DF604.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 9/9 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081df604__081df604.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_081df604(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081df604;
L081df604:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = sh_lsl(r1, 0x00000002u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = 0x1420A904u;
    r6 = r6 + sh_lsr(r0, 5u);
    r3 = r1;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r6 << 2)));
    r7 = (r0 & 0x0000001Fu);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r1 << (r7 & 0xFFu);
    r12 = (r5 & r7);
    if (r2 == 0) goto L081df67c;
L081df626:
    { int64_t _d = (int64_t)(r12) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081df662;
L081df62c:
    r1 = sh_lsl(r3, 0x00000004u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r4 + sh_lsl(r3, 4u);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + r1));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 12));
    r1 = 0x06011D87u;
    *(volatile uint32_t *)((_frame + 976)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r2;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339318u;
    r0 = ext_08309e10(r0, r1, r2, r3);
    r1 = 0x06011DF5u;
    r2 = 0x010Du;
L081df654:
    r0 = r1 + 0x00000040u;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L081df662:
    r2 = 0x1420AA64u;
    r3 = r1 << (r3 & 0xFFu);
    r5 = (r5 | r7);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + (r0 << 2)));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r6 << 2))) = (uint32_t)r5;
    r3 = (r3 | r1);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081df674:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + (r0 << 2))) = (uint32_t)r3;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L081df67c:
    { int64_t _d = (int64_t)(r12) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081df6ac;
L081df682:
    r1 = sh_lsl(r3, 0x00000004u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r4 + sh_lsl(r3, 4u);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + r1));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 12));
    r1 = 0x06011E37u;
    *(volatile uint32_t *)((_frame + 976)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r2;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339318u;
    r0 = ext_08309e10(r0, r1, r2, r3);
    r1 = 0x06011EA6u;
    r2 = 0x0000011Cu;
    goto L081df654;
L081df6ac:
    r2 = 0x1420AA64u;
    r3 = r1 << (r3 & 0xFFu);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + (r0 << 2)));
    r5 = (r5 & ~r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r6 << 2))) = (uint32_t)r5;
    r3 = (r1 & ~r3);
    goto L081df674;
    return r0;
}
