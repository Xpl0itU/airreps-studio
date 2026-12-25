/*
 * app_fn_082dc7b8 -- S865 stock function at 0x082DC7B8.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 17/17 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082dc7b8__082dc7b8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08308d60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308ec0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309360(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309650(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309670(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082dc7b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082dc7b8;
L082dc7b8:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0xB0010000u;
    r4 = 0x04026C30u;
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1540));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2912));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1556));
    r5 = r5 & 0xFFFFu;
    if (r6 != 0) goto L082dc7de;
L082dc7ce:
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r1 = 0x083311D2u;
    r0 = 0x0832E881u;
    r2 = 0x0161u;
    return r0;
L082dc7de:
    r3 = 0x14245CACu;
    r1 = (r5 & 0x00000004u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itett: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    }
    if (fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r1;
    }
    if (!fZ) {
        r1 = r1 + 0x00000001u;
    }
    if (!fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r1;
    }
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2930));
    }
    if (!fZ) {
        r1 = r1 + 0x00000001u;
    }
    if (!fZ) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2930)) = (uint16_t)r1;
    }
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2936));
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082dc826;
L082dc804:
    r1 = 0x7FFF0000u;
    r1 = (r1 & r2);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (r1 == 0) goto L082dc826;
L082dc80a:
    r0 = sh_lsl(r2, 0x00000002u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fN) {
        r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2928));
    }
    if (!fN) {
        r1 = r1 + 0x00000001u;
    }
    if (!fN) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2928)) = (uint16_t)r1;
    }
    r1 = sh_lsl(r2, 0x00000001u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fN) {
        r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2926));
    }
    if (!fN) {
        r2 = r2 + 0x00000001u;
    }
    if (!fN) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2926)) = (uint16_t)r2;
    }
L082dc826:
    r2 = (r5 & 0x00000011u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = 0x0402445Cu;
    if (fZ) goto L082dc894;
L082dc82e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r0 >> 1) & 0x00000001u;
    r0 = r3 * r0 + r6;
    r0 = r0 + 0x00000106u;
    r0 = ext_08308d60(r0, r1, r2, r3);
    r2 = sh_lsl(r5, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082dc858;
L082dc848:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2935)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2920));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2920)) = (uint16_t)r3;
L082dc858:
    r3 = sh_lsl(r5, 0x0000001Bu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2924));
    }
    if (fN) {
        r3 = r3 + 0x00000001u;
    }
    if (fN) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2924)) = (uint16_t)r3;
    }
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2936));
    if (r3 == 0) goto L082dc884;
L082dc86c:
    r0 = ext_08309670(r0, r1, r2, r3);
    r2 = r0;
    if (r0 == 0) goto L082dc884;
L082dc874:
    r3 = 0x142465C1u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 18)) = (uint16_t)r5;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 10)) = (uint8_t)r3;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309360(r0, r1, r2, r3);
L082dc884:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2916)) = (uint8_t)r3;
    r0 = ext_08309650(r0, r1, r2, r3);
L082dc88e:
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 28)) = (uint32_t)r3;
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082dc894:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2916));
    if (r1 == 0) goto L082dc8a4;
L082dc89a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2916)) = (uint8_t)r2;
    }
L082dc8a4:
    r0 = ext_08309650(r0, r1, r2, r3);
    r0 = ext_08308ec0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2916));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082dc88e;
L082dc8b4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56));
    r3 = r3 + 0x00000104u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56)) = (uint32_t)r3;
    goto L082dc88e;
    return r0;
}
