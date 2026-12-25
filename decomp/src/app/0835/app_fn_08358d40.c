/*
 * app_fn_08358d40 -- S865 stock function at 0x08358D40.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 13/13 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08358d40__08358d40.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835ec28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083611ee(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366a48(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08358d40(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08358d40;
L08358d40:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 216));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = r0;
    r6 = r1;
    if (!fN) goto L08358e18;
L08358d50:
    r1 = r0 + 0x00000008u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 72));
    r0 = ext_083611ee(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 88));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 104));
    r3 = sh_lsl(r3, 0x00000002u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = r0 * r3;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 52));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r7 + 52)) + 4);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366a48(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 120));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 322));
    r1 = sh_lsl(r3, 0x00000001u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = sh_lsl(r0, 0x00000002u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = r1 + 0x00000270u;
    r3 = 0x0271u;
    r3 = r3 ? (r1 / r3) : 0;
    r2 = r0 * r2 + r3;
    r2 = r2 + r5;
L08358d8e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 325));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08358e84;
L08358d96:
    r5 = sh_lsl(r6, 0x0000001Eu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 336));
    r0 = r6 >> (0x00000008u & 0xFFu);
    if (!fZ) goto L08358e62;
L08358da2:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08358e64;
L08358da6:
    r0 = 0x04026C30u;
    r3 = r3 + 0x0000056Eu;
    r3 = r0 + sh_lsl(r3, 2u);
    r6 = 0x00000002u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 328));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r3 = r3 ? (r5 / r3) : 0;
    r5 = 0xB0010000u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 468)) = (uint8_t)r6;
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 14));
    r5 = (r5 >> 0) & 0x00001FFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 14)) = (uint16_t)r5;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 128));
    r2 = r2 + r5;
    r2 = (r2 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 52));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 18)) = (uint16_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 13)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 330));
    r1 = r3 & 0xFFu;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)r2 == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)r2 / (int32_t)r1);
    r3 = r2 - r1 * r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 325));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 330)) = (uint8_t)r3;
    r2 = r2 + 0x0000056Eu;
    r2 = r0 + sh_lsl(r2, 2u);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 328));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r3 = r3 & 0xFFu;
    r3 = r1 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint32_t)r3;
L08358e0c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 349));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 349)) = (uint8_t)r3;
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08358e18:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 234));
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 101));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 88));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r5 = (uint32_t)(r5 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r5 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r5);
    r3 = r5 & 0xFFu;
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 235));
    }
    if ((!fC || fZ)) {
        r3 = r3 - r1;
    }
    if ((!fC || fZ)) {
        r5 = r3 * r5 + r5;
    }
    r2 = r2 << (0x00000002u & 0xFFu);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r5 = r2;
    }
    if ((!fC || fZ)) {
        r5 = r5 * r2 + r2;
    }
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 104));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 52));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r7 + 52)) + 4);
    r0 = ext_08366a48(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 322));
    r3 = sh_lsl(r3, 0x00000002u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r3 * r2 + r5;
    goto L08358d8e;
L08358e62:
    if (r0 != 0) goto L08358e8a;
L08358e64:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 351));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 351)) = (uint8_t)r3;
L08358e6e:
    r3 = 0x0402445Cu;
    r2 = 0xFFFFFFFFu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4)) = (uint32_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 13)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 216));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 52));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 18)) = (uint16_t)r3;
L08358e84:
    r0 = ext_0835ec28(r0, r1, r2, r3);
    goto L08358e0c;
L08358e8a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 350));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 350)) = (uint8_t)r3;
    goto L08358e6e;
    return r0;
}
