/*
 * app_fn_0829e70c -- S865 stock function at 0x0829E70C.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 4/4 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0829e70c__0829e70c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_0829e70c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0829e70c;
L0829e70c:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    r5 = 0x14242404u;
    r1 = 0x0000003Eu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r2)) = (uint8_t)r1;
    r1 = 0x000000DCu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = r1 * r4 + r5;
    { uint64_t _s = (uint64_t)(r3) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1315));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r6;
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1384));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint16_t)r6;
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1386));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r6;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1349));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint8_t)r6;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1344));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 7)) = (uint8_t)r6;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1347));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)r6;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1345));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r6;
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1358));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 10)) = (uint16_t)r6;
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1354));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint16_t)r6;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1340));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 14)) = (uint8_t)r6;
    r2 = r2 + 0x00000534u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829e766:
    r7 = r1 & 0xFFu;
    { int64_t _d = (int64_t)(r6) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r7)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0829e780;
L0829e76c:
    r3 = 0x000000DCu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r3 * r4 + r5;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1324)) = (uint32_t)r5;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = r5;
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0829e780:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += 4;
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r7 = r3 + sh_lsl(r1, 1u);
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 15)) = (uint16_t)r12;
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L0829e766;
    return r0;
}
