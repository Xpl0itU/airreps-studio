/*
 * app_fn_08277f58 -- S865 stock function at 0x08277F58.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 18/18 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08277f58__08277f58.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275804(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275c34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08277f58(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08277f58;
L08277f58:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r1;
    r4 = r0;
    if (r0 == 0) goto L08277f68;
L08277f60:
    r3 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r0 + 20)));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L08277f76;
L08277f68:
    r2 = 0x060D8380u;
    r3 = 0x0000006Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Bu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08277f76:
    r0 = ext_082832d0(r0, r1, r2, r3);
    r5 = 0x14241518u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r1 = 0x0604D0ECu;
    r0 = 0x0830F803u;
    *(volatile uint32_t *)((_frame + 1000)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 396));
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    { int64_t _d = (int64_t)(r2) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r6)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    if (!fC) goto L08277fa4;
L08277f98:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 460));
    if (r3 == 0) goto L08277ff6;
L08277f9e:
    { int64_t _d = (int64_t)(r2) - (0x0000C000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000C000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08277ff6;
L08277fa4:
    { int64_t _d = (int64_t)(r2) - (0x00009000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00009000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08277ffa;
L08277faa:
    r0 = sh_lsl(r2, 0x0000001Au);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08277fc6;
L08277fae:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 396));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08277fc6;
L08277fb6:
    if (r3 != 0) goto L08277fc6;
L08277fb8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    { int64_t _d = (int64_t)(r3) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000014u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08277fc6;
L08277fbe:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 109));
    r2 = sh_lsl(r3, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08277fe4;
L08277fc6:
    r0 = r4;
    r0 = ext_08275804(r0, r1, r2, r3);
L08277fcc:
    r4 = 0x03FFFFF9u;
L08277fce:
    r1 = 0x0604D0A0u;
    r0 = 0x0830F803u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08277fe4:
    r2 = 0x0000000Eu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 | 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 109)) = (uint8_t)r3;
    r0 = ext_08275c34(r0, r1, r2, r3);
    goto L08277fcc;
L08277ff6:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08277fce;
L08277ffa:
    r4 = 0x03FFFFF1u;
    goto L08277fce;
    return r0;
}
