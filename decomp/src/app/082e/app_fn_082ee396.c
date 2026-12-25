/*
 * app_fn_082ee396 -- S865 stock function at 0x082EE396.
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
 * cwork/fp-band1/sim/fn_082ee396__082ee396.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082eb394(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ec3ac(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082ee396(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082ee396;
L082ee396:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r1;
    r5 = r2;
    r11 = 0x00000000u;
    r8 = r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    r7 = r0;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 36));
    r0 = *(volatile uint32_t *)((_frame + 1032));
    r3 = r0 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsl(r3, 0x00000002u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = sh_lsl(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
L082ee3ba:
    r10 = 0x00000000u;
    r9 = *(volatile uint32_t *)((_frame + 972));
L082ee3c2:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r1 = r1 * r11 + r10;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + (r1 << 2)));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082ee436;
L082ee3d0:
    r0 = ext_082eb394(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r4 = (uint32_t)((int32_t)(r0 << 16) >> 16);
L082ee3d8:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r12 = r4 - 0x0000000Du;
    r1 = r1 * r11 + r10;
    { int64_t _d = (int64_t)(r12) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + (r1 << 2)));
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r1 = 0x0000000Du - r4;
    }
    if ((fZ || (fN != fV))) {
        r0 = r0 << (r1 & 0xFFu);
    }
    if ((!fZ && (fN == fV))) {
        r0 = (uint32_t)((int32_t)r0 >> (r12 & 0xFFu));
    }
    r0 = (uint32_t)((int32_t)(r0 << 16) >> 16);
    r0 = sh_lsl(r0, 0x00000003u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_082ec3ac(r0, r1, r2, r3);
    r1 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r9)));
    r9 += 2;
    r3 = *(volatile uint32_t *)((_frame + 1032));
    { int64_t _d = (int64_t)(r4) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Eu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = _res;
    r1 = r3 * r1;
    r0 = (uint32_t)((int32_t)(r0 << 16) >> 16);
    if (!fN) goto L082ee43a;
L082ee410:
    r12 = 0x0000000Eu - r4;
L082ee414:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + (r1 << 2)));
    r3 = *(volatile uint32_t *)((_frame + 1032));
    r4 = r4 << (r12 & 0xFFu);
    r4 = (uint32_t)((int32_t)(int16_t)(r4 & 0xFFFFu) * (int32_t)(int16_t)(r0 & 0xFFFFu));
    r4 = sh_asr(r4, 0x0000000Fu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + (r1 << 1))) = (uint16_t)r4;
    r4 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r9)));
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r4 = r3 * r4;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r4) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r1)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L082ee414;
L082ee434:
    goto L082ee45a;
L082ee436:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ee3d8;
L082ee43a:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + (r1 << 2)));
    r3 = *(volatile uint32_t *)((_frame + 1032));
    r4 = (uint32_t)((int32_t)r4 >> (r12 & 0xFFu));
    r4 = (uint32_t)((int32_t)(int16_t)(r4 & 0xFFFFu) * (int32_t)(int16_t)(r0 & 0xFFFFu));
    r4 = sh_asr(r4, 0x0000000Fu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + (r1 << 1))) = (uint16_t)r4;
    r4 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r9)));
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r4 = r3 * r4;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r4) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r1)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L082ee43a;
L082ee45a:
    r3 = *(volatile uint32_t *)((_frame + 1024));
    r10 = r10 + 0x00000001u;
    { int64_t _d = (int64_t)(r10) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r3)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L082ee3c2;
L082ee464:
    r3 = *(volatile uint32_t *)((_frame + 980));
    r11 = r11 + 0x00000001u;
    r6 = r6 + r3;
    r3 = *(volatile uint32_t *)((_frame + 976));
    r5 = r5 + r3;
    r3 = *(volatile uint32_t *)((_frame + 1028));
    { int64_t _d = (int64_t)(r11) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (r3)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L082ee3ba;
L082ee476:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
