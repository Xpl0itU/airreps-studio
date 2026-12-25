/*
 * app_fn_08357c12 -- S865 stock function at 0x08357C12.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 7/7 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08357c12__08357c12.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08357be4(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08357c12(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08357c12;
L08357c12:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 276));
    r4 = r0;
    r0 = sh_lsl(r3, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08357cc2;
L08357c1e:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 7));
    r1 = sh_lsl(r2, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08357c2a;
L08357c26:
    r2 = sh_lsl(r3, 0x0000001Bu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08357cc2;
L08357c2a:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 276));
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 310));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 292)) = (uint16_t)r5;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 163)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 188)) = (uint8_t)r3;
    r2 = (r2 & ~0x00000010u) | ((r3 << 4) & 0x00000010u);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 296));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 288)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 302));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 284)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 314));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 276)) = (uint8_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 296)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 7));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 312));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08357c74;
L08357c6a:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 10));
    r2 = r5;
    r0 = ext_08357be4(r0, r1, r2, r3);
    r1 = r0;
L08357c74:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 294)) = (uint16_t)r1;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 10));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 276));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 290)) = (uint16_t)r1;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r3 = 0x00000000u;
    }
    if (!fC) {
        r3 = 0x00000001u;
    }
    r2 = (r2 & ~0x00000020u) | ((r3 << 5) & 0x00000020u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 276)) = (uint8_t)r2;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 318));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 316));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 138)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 128));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 136)) = (uint16_t)r2;
    r5 = r2 * r5 + r5;
    r3 = r5 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 156)) = (uint32_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 9));
    r3 = 0x00000025u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r2 * r5;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(r3 == 0 ? 0 : ((int32_t)r5 == (-2147483647 - 1) && (int32_t)r3 == -1) ? (-2147483647 - 1) : (int32_t)r5 / (int32_t)r3);
    r5 = r5 - r3 * r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 160)) = (uint8_t)r5;
L08357cc2:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
