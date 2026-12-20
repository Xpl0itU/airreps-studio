/*
 * app_fn_08347e70 -- S865 stock function at 0x08347E70.
 *
 * C conversion (Task FS, 2026-12-20) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task FS run, 2026-12-20): byte ladder across GCC
 * 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0 (no byte-identical build); semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 13/13 (full). Pool-relocation class: the literal-pool word lies outside the census span; the faithful VMA runner's verdict decides (Task FQ conviction, ae2_probe pool retry).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08347e70__08347e70.c.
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
uint32_t fn_08347e70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08347e70;
L08347e70:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x04025B98u;
    r5 = 0x142450D0u;
    r3 = 0x142450CCu;
    r2 = 0x101Cu;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r4;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + r2));
    r5 = 0x14208B67u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 32));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r6 = 0x000000FFu;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x000003E8u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r6;
    r2 = r0 ? (r2 / r0) : 0;
    r5 = 0x142450CAu;
    r0 = r2 & 0xFFFFu;
    { int64_t _d = (int64_t)(r0) - (0x000000C7u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000C7u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r4;
    if ((!fC || fZ)) goto L08347f3c;
L08347e9e:
    r2 = r0 - 0x00000064u;
    { int64_t _d = (int64_t)(r0) - (0x00000046u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000046u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 438)) = (uint16_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 436)) = (uint16_t)r0;
L08347eac:
    r2 = 0xAEB4u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 440)) = (uint16_t)r2;
    r2 = 0x100Bu;
    r0 = 0xFFFFFFFFu;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 122)) = (uint8_t)r4;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 388)) = r0;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 388)) + 4) = r2;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 38));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 39));
    if (r4 != 0) goto L08347edc;
L08347ed2:
    r4 = 0x100Du;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r4));
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08347f5c;
L08347edc:
    r4 = 0x00000014u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000004u - r0;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 32)) = (uint16_t)r4;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 34)) = (uint16_t)r0;
    r2 = 0x00000007u - r2;
L08347eea:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 36)) = (uint16_t)r2;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 36));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 34));
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 36)) = (uint16_t)r2;
    }
    r2 = 0xFFFFFFFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint32_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 40)) = (uint16_t)r2;
    r0 = r3 + 0x0000002Au;
    r4 = r3 + 0x0000007Au;
L08347f08:
    { int64_t _d = (int64_t)(r4) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r0)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08347f6c;
L08347f0c:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 442));
    if (r2 != 0) goto L08347f1a;
L08347f12:
    r2 = 0xFFFFFFFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) + 4) = r2;
L08347f1a:
    r2 = 0x142453A8u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint8_t)r2;
    r2 = 0x101Cu;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + r2));
    r1 = 0x000186A0u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 32));
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r2 = 0x00000000u;
    }
    if ((!fC || fZ)) {
        r2 = 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 13)) = (uint8_t)r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r2;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08347f3c:
    r2 = r2 & 0xFFFFu;
    r0 = r2 + sh_lsl(r2, 4u);
    r4 = 0x00000014u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + sh_lsl(r2, 1u);
    r0 = (uint32_t)(r4 == 0 ? 0 : ((int32_t)r0 == (-2147483647 - 1) && (int32_t)r4 == -1) ? (-2147483647 - 1) : (int32_t)r0 / (int32_t)r4);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 436)) = (uint16_t)r0;
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(r0 == 0 ? 0 : ((int32_t)r2 == (-2147483647 - 1) && (int32_t)r0 == -1) ? (-2147483647 - 1) : (int32_t)r2 / (int32_t)r0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 438)) = (uint16_t)r2;
    goto L08347eac;
L08347f5c:
    r4 = 0x0000000Cu;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000003u - r0;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 32)) = (uint16_t)r4;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 34)) = (uint16_t)r0;
    r2 = 0x00000004u - r2;
    goto L08347eea;
L08347f6c:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r2;
    r0 += 1;
    goto L08347f08;
    return r0;
}
