/*
 * app_fn_082de898 -- S865 stock function at 0x082DE898.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 1/1 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082de898__082de898.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308dc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309200(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309a90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309ba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e80(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082de898(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082de898;
L082de898:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r6 = 0x04025B98u;
    r5 = r5 + r0;
    r11 = 0x000001B4u;
    r10 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -2));
    r11 = r11 * r10;
    r9 = r11 + 0x00000578u;
    r11 = r11 + r6;
    r8 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 1412));
    { uint64_t _s = (uint64_t)(r0) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08308dc0(r0, r1, r2, r3);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 1404));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    r0 = ext_08309ba0(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    r1 = (r1 & 0x0000000Fu);
    r7 = (r7 & ~0x0000000Fu) | ((r1 << 0) & 0x0000000Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    r7 = (r7 & ~0x0000000Fu) | ((r1 << 0) & 0x0000000Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10)) = (uint8_t)r7;
    r2 = r0;
    { int64_t _d = (int64_t)(r1) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000004u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 1404));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 1412));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r1 = (r1 >> 4) & 0x00000001u;
    r4 = (r4 & ~0x00000001u) | ((r1 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint8_t)r4;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r4 = (r4 >> 5) & 0x00000001u;
    r0 = r0 + sh_lsl(r0, 2u);
    r1 = (r1 & ~0x00000010u) | ((r4 << 4) & 0x00000010u);
    r0 = sh_lsl(r0, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r0 & 0xFFFFu;
    r1 = (r1 & ~0x00000020u) | ((r4 << 5) & 0x00000020u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 18)) = (uint16_t)r0;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 16)) = (uint16_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 28)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    r1 = (r1 >> 0) & 0x0000000Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 11)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    r1 = (r1 >> 0) & 0x0000000Fu;
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r9 + r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 10)) = (uint8_t)r1;
    r1 = 0x0101u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 26)) = (uint16_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 14)) = (uint8_t)r7;
    r0 = r9;
    r0 = ext_08309a90(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 976));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 1552)) = (uint32_t)r0;
    r11 = 0x00000000u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r11;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 28)) = (uint32_t)r9;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r3 = *(volatile uint32_t *)((_frame + 980));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 22)) = (uint8_t)r1;
    r4 = r0;
    { uint64_t _s = (uint64_t)(r3) + (r7);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r0 = ext_08309e80(r0, r1, r2, r3);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint32_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 21)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint8_t)r11;
    r2 = r2 + 0x000001E0u;
    r2 = (r2 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint32_t)r2;
    r2 = 0x1092u;
    r3 = *(volatile uint32_t *)((_frame + 976));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r2)) = (uint8_t)r7;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 57)) = (uint8_t)r7;
    { int64_t _d = (int64_t)(r2) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FFu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x100Eu;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = 0x060D0718u;
    }
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r2));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = 0x060D0763u;
    }
    *(volatile uint32_t *)((_frame + 968)) = r10;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r2;
    r0 = r7;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = 0x100Eu;
    r0 = r8;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r2));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r2)) = (uint8_t)r3;
    r0 = ext_08309200(r0, r1, r2, r3);
    r0 = 0x142453B4u;
    r2 = 0x00000050u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
