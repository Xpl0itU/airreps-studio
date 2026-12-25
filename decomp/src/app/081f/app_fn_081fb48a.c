/*
 * app_fn_081fb48a -- S865 stock function at 0x081FB48A.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 6/6 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081fb48a__081fb48a.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fb1d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb302(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb374(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb3e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb402(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb43a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb462(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb482(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_081fb48a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fb48a;
L081fb48a:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r3)));
    r4 = r0;
    r9 = r1;
    r0 = r2;
    r1 = r6;
    r5 = r2;
    r7 = r3;
    r0 = ext_081fb302(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fb5cc;
L081fb4aa:
    r2 = r7;
    r1 = r9;
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000008u;
    r0 = ext_081fb482(r0, r1, r2, r3);
    r3 = r7;
    r2 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000008u;
    r1 = r4;
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000028u;
    r0 = ext_081fb462(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000008u;
    r0 = r1;
    r2 = r7;
    r0 = ext_081fb482(r0, r1, r2, r3);
    r3 = r7;
    r2 = r5;
    r1 = r9;
    r0 = r9;
    r0 = ext_081fb462(r0, r1, r2, r3);
    r8 = r7 + 0x00000004u;
    r2 = r7;
    r1 = r5;
    r0 = r5;
    r0 = ext_081fb482(r0, r1, r2, r3);
    r3 = r8;
    r2 = r5;
    r1 = r4;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r6;
    r0 = ext_081fb402(r0, r1, r2, r3);
    r3 = r8;
    r2 = r5;
    r1 = r5;
    r0 = r5;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r6;
    r0 = ext_081fb402(r0, r1, r2, r3);
    r3 = r8;
    r2 = r5;
    r1 = r4;
    r0 = r5;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r6;
    r0 = ext_081fb43a(r0, r1, r2, r3);
    r3 = r7;
    r2 = r5;
    r1 = r4;
    r0 = r4;
    r0 = ext_081fb462(r0, r1, r2, r3);
    r3 = r8;
    r2 = r4;
    r1 = r4;
    r0 = r5;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r6;
    r0 = ext_081fb402(r0, r1, r2, r3);
    r3 = r8;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r6;
    r2 = r5;
    r1 = r4;
    r0 = r4;
    r0 = ext_081fb402(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081fb5d2;
L081fb53c:
    r3 = r6;
    r2 = r8;
    r1 = r4;
    r0 = r4;
    r0 = ext_081fb1d0(r0, r1, r2, r3);
    r1 = r6;
    r10 = r0;
    r0 = r4;
    r0 = ext_081fb3e8(r0, r1, r2, r3);
    r3 = r6 + 0x40000000u;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r3 << 2)));
    r2 = (r2 | sh_lsl(r10, 31u));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r3 << 2))) = (uint32_t)r2;
L081fb564:
    r2 = r7;
    r1 = r4;
    r0 = r5;
    r0 = ext_081fb482(r0, r1, r2, r3);
    r3 = r8;
    r2 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000028u;
    r1 = r5;
    r0 = r5;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r6;
    r0 = ext_081fb43a(r0, r1, r2, r3);
    r3 = r8;
    r2 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000028u;
    r1 = r5;
    r0 = r5;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r6;
    r0 = ext_081fb43a(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000028u;
    r0 = r1;
    r3 = r8;
    r2 = r5;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r6;
    r0 = ext_081fb43a(r0, r1, r2, r3);
    r3 = r7;
    r2 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000028u;
    r1 = r4;
    r0 = r4;
    r0 = ext_081fb462(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000008u;
    r3 = r8;
    r0 = r2;
    r1 = r4;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r6;
    r0 = ext_081fb43a(r0, r1, r2, r3);
    r2 = r6;
    r1 = r5;
    r0 = r4;
    r0 = ext_081fb374(r0, r1, r2, r3);
    r1 = r9;
    r0 = r5;
    r0 = ext_081fb374(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000008u;
    r0 = r9;
    r0 = ext_081fb374(r0, r1, r2, r3);
L081fb5cc:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L081fb5d2:
    r1 = r6;
    r0 = r4;
    r0 = ext_081fb3e8(r0, r1, r2, r3);
    goto L081fb564;
    return r0;
}
