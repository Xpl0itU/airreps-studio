/*
 * app_fn_081dcc04 -- S865 stock function at 0x081DCC04.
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
 * cwork/fp-band1/sim/fn_081dcc04__081dcc04.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cd310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cd36a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dacac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081db750(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081db7dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081db9f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dc49c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dcb14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309fb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a390(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_081dcc04(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081dcc04;
L081dcc04:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x1420A7CFu;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r6 = 0x1420A77Cu;
    r5 = sh_lsl(r4, 0x00000003u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (r3 == 0) goto L081dcc30;
L081dcc14:
    r3 = 0x1420A75Cu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r3 = sh_asr(r3, r4);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = sh_lsl(r3, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081dcc30;
L081dcc1e:
    r5 = r5 + r6;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + (r4 << 3)));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    r0 = ext_081dcb14(r0, r1, r2, r3);
L081dcc2c:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L081dcc30:
    r3 = 0x1420A6F4u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 22));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dccde;
L081dcc38:
    r5 = r5 + r6;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    if (r3 == 0) goto L081dcc8e;
L081dcc3e:
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000014u;
    r0 = ext_08309fb0(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    r7 = 0x1420A6B4u;
    r0 = ext_081db750(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + (r4 << 3)));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    r0 = *(volatile uint32_t *)((_frame + 996));
    r3 = r3 + sh_lsl(r3, 2u);
    r2 = r7 + sh_lsl(r2, 1u);
    r3 = r3 + sh_lsl(r3, 2u);
    r3 = sh_lsl(r3, 0x00000002u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 26)) = (uint16_t)r3;
    r0 = ext_0830a390(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    r1 = 0x0600FFBDu;
    r7 = r7 + sh_lsl(r3, 1u);
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r7 + 26)));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081dcc84:
    r0 = 0x08338DBCu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_081db7dc(r0, r1, r2, r3);
L081dcc8e:
    r3 = 0x1420A7CEu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 != 0) goto L081dccbc;
L081dcc94:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + (r4 << 3)));
    r5 = 0x1420A72Cu;
    r2 = 0x1420A7CAu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + (r4 << 2)));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r4)) = (uint8_t)r3;
    r0 = ext_081cd310(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + (r4 << 2)));
    r1 = 0x060100A9u;
    r0 = 0x08338DBCu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081dccbc:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + (r4 << 3)));
    r3 = 0x1420A390u;
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dcd2c;
L081dccc6:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r2 = sh_asr(r2, r4);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_lsl(r2, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081dcc2c;
L081dccce:
    r3 = r3 + r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dcc2c;
L081dccd6:
    r0 = r4;
    r0 = ext_081dc49c(r0, r1, r2, r3);
    goto L081dcc2c;
L081dccde:
    r5 = r5 + r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000014u;
    r0 = ext_08309fb0(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + (r4 << 3)));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    r7 = 0x1420A6B4u;
    r0 = ext_081db750(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + (r4 << 3)));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    r0 = *(volatile uint32_t *)((_frame + 996));
    r3 = r3 + sh_lsl(r3, 2u);
    r2 = r7 + sh_lsl(r2, 1u);
    r3 = r3 + sh_lsl(r3, 2u);
    r3 = sh_lsl(r3, 0x00000002u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 26)) = (uint16_t)r3;
    r0 = ext_0830a390(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    r1 = 0x06010033u;
    r7 = r7 + sh_lsl(r3, 1u);
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r7 + 26)));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + (r4 << 3)));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081dcc84;
L081dcd2c:
    r5 = r3 + sh_lsl(r4, 1u);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dcc2c;
L081dcd38:
    r7 = 0x1420A73Cu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + (r4 << 2)));
    r0 = ext_081cd36a(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + (r4 << 2)));
    r7 = 0x1420A74Cu;
    r0 = ext_081cd310(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + (r4 << 2)));
    r0 = ext_081cd36a(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + (r4 << 2)));
    r0 = ext_081cd310(r0, r1, r2, r3);
    r3 = 0x1420A6B4u;
    r3 = r3 + r4;
    r0 = r4;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r0 = ext_081dacac(r0, r1, r2, r3);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1 << (r4 & 0xFFu);
    r0 = r0 & 0xFFu;
    r0 = ext_081db9f0(r0, r1, r2, r3);
    r0 = 0x08338DBCu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1)) = (uint8_t)r6;
    r2 = r1;
    r3 = r4;
    r1 = 0x060100F4u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081dcc2c;
    return r0;
}
