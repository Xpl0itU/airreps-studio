/*
 * app_fn_0834bc10 -- S865 stock function at 0x0834BC10.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 11/11 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0834bc10__0834bc10.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342ba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366578(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_0834bc10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0834bc10;
L0834bc10:
    { int64_t _d = (int64_t)(r0) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000FFu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    if (fZ) goto L0834bc8c;
L0834bc18:
    r4 = 0x04025B98u;
    r3 = 0x1008u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    if (r1 == 0) goto L0834bc8c;
L0834bc22:
    r6 = r4 + 0x00001000u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 & 0xFFFFu;
L0834bc2a:
    r5 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r1) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r5)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0834bc8c;
L0834bc30:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    r6 += 2;
    r2 = r2 & 0xFFu;
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r3 + 0x00000001u;
    if (!fZ) goto L0834bcac;
L0834bc3e:
    r3 = r3 + 0x00000800u;
    r2 = 0x000000FFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r5 + 0x00000800u;
    r0 = 0x00000028u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + (r3 << 1))) = (uint16_t)r2;
    r7 = r4 + sh_lsl(r7, 1u);
    r0 = r0 * r5 + r4;
    r6 = r5;
L0834bc58:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r0 + 0x00000028u;
    if ((!fC || fZ)) goto L0834bc90;
L0834bc60:
    r3 = 0x1006u;
    r2 = 0x000000FFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + r3)) = (uint16_t)r2;
    r0 = 0x04026AD0u;
    r2 = 0x00000028u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366578(r0, r1, r2, r3);
    r2 = 0x100Au;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r2));
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = r3 + 0xFFFFFFFFu;
    }
    if ((fC && !fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r2)) = (uint8_t)r3;
    }
    r2 = 0x1008u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r2));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r2)) = (uint8_t)r3;
L0834bc8c:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0834bc90:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7)) = (uint16_t)r3;
    r7 += 2;
    r1 = r0 + 0x00000EE8u;
    r2 = 0x00000028u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000EC0u;
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r6 = r6 & 0xFFu;
    r0 = r8;
    goto L0834bc58;
L0834bcac:
    r3 = r7;
    goto L0834bc2a;
    return r0;
}
