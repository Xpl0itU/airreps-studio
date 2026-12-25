/*
 * app_fn_082dda18 -- S865 stock function at 0x082DDA18.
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
 * cwork/fp-band1/sim/fn_082dda18__082dda18.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082dda18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082dda18;
L082dda18:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x04025B98u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3596));
    if (r3 == 0) goto L082dda30;
L082dda24:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3624));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ddada;
L082dda30:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3668));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ddad6;
L082dda38:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3696));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ddad6;
L082dda44:
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082dda46:
    r4 = 0x142453B4u;
    r1 = 0x060CFE88u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 23));
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 66));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 38));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 34));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 58));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 30));
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = 0x0000002Eu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000016u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 76));
    if (r3 == 0) goto L082ddab2;
L082dda98:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 77));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r1 = 0x060CFF17u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 76));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 76)) = (uint16_t)r3;
L082ddab2:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 30));
    if (r3 == 0) goto L082ddad6;
L082ddab6:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 34));
    r2 = 0x00000064u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r1 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(r3 == 0 ? 0 : ((int32_t)r2 == (-2147483647 - 1) && (int32_t)r3 == -1) ? (-2147483647 - 1) : (int32_t)r2 / (int32_t)r3);
    r2 = r2 & 0xFFu;
    r3 = 0x00000048u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r2) - (0x00000046u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000046u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r3 * r6 + r5;
    if ((!fC || fZ)) goto L082ddade;
L082ddacc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3616));
    r3 = sh_lsr(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
L082ddad2:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3655)) = (uint8_t)r3;
L082ddad6:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ddada:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082dda46;
L082ddade:
    { int64_t _d = (int64_t)(r2) - (0x00000023u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000023u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = 0x00000002u;
    }
    if ((!fC || fZ)) {
        r3 = 0x00000001u;
    }
    goto L082ddad2;
    return r0;
}
