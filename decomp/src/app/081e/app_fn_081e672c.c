/*
 * app_fn_081e672c -- S865 stock function at 0x081E672C.
 *
 * C conversion (Task NB-A / NB1, 2026-12-29) -- promoted to
 * C-semantic under the no-assembly rule. Acceptance is
 * behavioural equivalence on the emulator differential
 * runner, NOT byte identity.
 * Proof (harvested-entry-state adjudication, Task NB1;
 * RESULTS-NB1): the formed chain produced no comparable
 * case for this record (GJ ceiling: the input structure --
 * a 600-entry, 5-byte-stride typed table reached through
 * the global at 0x14230370 -- is outside the seeder's
 * derived shapes). Entry states were harvested from a
 * genuine-SoC stock boot (phase-1 entry hits 84, span
 * instructions 457,602 -- exactly the boot-trace ranking
 * figures); 3 verified snapshots. Differential PASS on all
 * 3 harvested states plus 6 modelled-callee variants
 * (allocation-failure and string-compare-equal environment
 * models, Task DZ/GW M1 call models): 9 comparable cases,
 * zero failures, block coverage 23/23 (full), candidate
 * gcc13@-Os. Adjudication through the ae2run daemon only
 * (target-v2 build, md5 51ad2e046334ba7131a94dbae42a9a86;
 * cross-validated: fn_diff_test 0x0834615c IDENTICAL
 * [a:35], matching RESULTS-LZ section 3.1).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fp-band1/sim/fn_081e672c__081e672c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb170(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e5f40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e6234(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e6238(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e85e0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_081e672c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e672c;
L081e672c:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r1;
    r1 = 0x14230368u;
    r8 = r2;
    r2 = 0x0000001Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r0 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 8));
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + r2));
    r6 = r0;
    r10 = r1 + r2;
    r0 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000010u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081e674c:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r2));
    if (r1 != 0) goto L081e6796;
L081e6750:
    r1 = r8 + 0xFFFFFFFFu;
    r0 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000010u;
L081e6756:
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r1 + 1));
    r5 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r1 = (uint32_t)_ea;
    if (r5 != 0) goto L081e679c;
L081e675c:
    r1 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000050u;
    r1 = r1 + r2;
    r12 = 0x0005C6B7u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + -64)) = (uint8_t)r5;
    r0 = 0xF8C9u;
    r1 = r5;
    r4 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000010u;
L081e6770:
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L081e67a2;
L081e6774:
    if (r3 == 0) goto L081e6778;
L081e6776:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r5;
L081e6778:
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e6234(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L081e67b2;
L081e6782:
    r1 = r0;
    r0 = 0x0830EA15u;
    r0 = ext_081e5f40(r0, r1, r2, r3);
    r5 = ~0x00000001u;
L081e678e:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L081e6796:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r0)) = (uint8_t)r1;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L081e674c;
L081e679c:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r0)) = (uint8_t)r5;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L081e6756;
L081e67a2:
    lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r4));
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r5 = r0 * r5 + lr_;
    r0 = r12 * r0;
    goto L081e6770;
L081e67b2:
    r3 = r5 & 0xFFu;
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081e67b8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 24));
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L081e67c6;
L081e67c0:
    r5 = 0xFFFFFFFFu;
    goto L081e6846;
L081e67c6:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 16));
    r9 = r5 + sh_lsl(r5, 2u);
    r3 = r2 + r9;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r9));
    { int64_t _d = (int64_t)(r2) - (0x000000FCu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FCu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e67de;
L081e67da:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L081e67b8;
L081e67de:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r1 = *(volatile uint32_t *)((_frame + 916));
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e67da;
L081e67e6:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r3;
    r0 = r6;
    r3 = r4;
    r0 = ext_081e85e0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 16));
    r3 = r3 + r9;
    r0 = r6;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r2) + (0x00000014u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000014u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000010u;
    r0 = ext_081e85e0(r0, r1, r2, r3);
    r1 = r7;
    r0 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000010u;
    r0 = ext_081cb170(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e67da;
L081e681a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 16));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r9 = r9 + r3;
    { uint64_t _s = (uint64_t)(r2) + (0x00000014u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000014u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 2));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1));
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r3;
    r2 = r2 + r0;
    r3 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000010u;
    r0 = r6;
    r0 = ext_081e85e0(r0, r1, r2, r3);
    r1 = r8;
    r0 = (uint32_t)(uintptr_t)(_frame + 904) + 0x00000010u;
    r0 = ext_081cb170(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e67da;
L081e6846:
    r0 = r4;
    r0 = ext_081e6238(r0, r1, r2, r3);
    goto L081e678e;
    return r0;
}
