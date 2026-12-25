/*
 * app_fn_082e3028 -- S865 stock function at 0x082E3028.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 14/14 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082e3028__082e3028.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cae38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308f40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083095d0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082e3028(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082e3028;
L082e3028:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 324));
    r5 = 0x04026C30u;
    r3 = r3 + 0x0000056Au;
    r3 = r5 + sh_lsl(r3, 2u);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r4 = r0;
    if (r3 == 0) goto L082e3048;
L082e3042:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 112));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 32)) = (uint32_t)r2;
L082e3048:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 325));
    r3 = r3 + 0x0000056Eu;
    r3 = r5 + sh_lsl(r3, 2u);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    if (r3 == 0) goto L082e305e;
L082e3058:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 114));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 32)) = (uint32_t)r2;
L082e305e:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 110));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 88));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = r2 * r3;
    r3 = 0x04E2u;
    r3 = r0 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r0) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Au)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e319e;
L082e307a:
    { int64_t _d = (int64_t)(r0) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000005u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r6 = 0x00000064u;
    }
    if (!fZ) {
        r6 = 0x00000000u;
    }
L082e3082:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 120));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 540)) = (uint8_t)r1;
    r2 = sh_lsl(r2, 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 524)) = (uint32_t)r2;
    r3 = r3 + r0;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 128));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 528)) = (uint32_t)r2;
    r3 = r3 + r6;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 132));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 536)) = (uint16_t)r2;
    r6 = 0x09C4u;
    r2 = 0x04E2u;
    r2 = r2 ? (r3 / r2) : 0;
    r3 = sh_lsl(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_lsl(r2, 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 532)) = (uint32_t)r2;
    r2 = r6 ? (r3 / r6) : 0;
    r3 = r3 - r6 * r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 538)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r2 = r4 + 0x00000080u;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000020u;
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_083095d0(r0, r1, r2, r3);
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 104));
    r6 = *(volatile uint32_t *)((_frame + 992));
    r7 = *(volatile uint16_t *)((_frame + 996));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 548)) = (uint32_t)r6;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 552)) = (uint16_t)r7;
    { int64_t _d = (int64_t)(r12) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e31a2;
L082e30ec:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3)) + 4);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 325));
    r3 = r3 + 0x0000056Eu;
    r3 = r5 + sh_lsl(r3, 2u);
    { int64_t _d = (int64_t)(r0) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r12)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 328));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20));
    r2 = r3 ? (r2 / r3) : 0;
    { int64_t _d = (int64_t)(r1) - (0x00000000u) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = r2 & 0xFFu;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081cae38(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 541)) = (uint8_t)r2;
L082e311e:
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 103));
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 128));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 109));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 544)) = (uint32_t)r8;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 542)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r12) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e31a8;
L082e3138:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3)) + 4);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 324));
    r3 = r3 + 0x0000056Au;
    r5 = r5 + sh_lsl(r3, 2u);
    { int64_t _d = (int64_t)(r0) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r12)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 326));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20));
    r2 = r3 ? (r2 / r3) : 0;
    { int64_t _d = (int64_t)(r1) - (0x00000000u) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = r2 & 0xFFu;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081cae38(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 543)) = (uint8_t)r2;
L082e316a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 538));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 532));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 120));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r0 = 0x060D1CC2u;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r6;
    *(volatile uint32_t *)((_frame + 968)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 132));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r1 = 0x00000009u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r8;
    r0 = ext_08308f40(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082e319e:
    r6 = 0x00000064u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082e3082;
L082e31a2:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 540)) = (uint16_t)r12;
    goto L082e311e;
L082e31a8:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 542)) = (uint16_t)r12;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 544)) = (uint32_t)r12;
    goto L082e316a;
    return r0;
}
