/*
 * app_fn_0829afd0 -- S865 stock function at 0x0829AFD0.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 3/3 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0829afd0__0829afd0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0829aa14(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_0829afd0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0829afd0;
L0829afd0:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x14241D8Cu;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    r3 = 0x14241D50u;
    r2 = 0x14208925u;
    r6 = 0x14208938u;
    r4 = r0;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r1 = r1 & 0xFFu;
    r3 = r5;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829aa14(r0, r1, r2, r3);
    *(volatile uint8_t *)((_frame + 999)) = (uint8_t)r0;
    r2 = *(volatile uint8_t *)((_frame + 999));
    r3 = 0x14208924u;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)((_frame + 999));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r7 = ~0x80000000u;
    r2 = r2 + r7;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + (r2 << 1)));
    r3 = 0x14208948u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint16_t)r2;
    r3 = 0x142423E8u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 != 0) goto L0829b068;
L0829b016:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r5 = 0x14241DA8u;
    r3 = 0x14241D6Cu;
    r2 = 0x14208937u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r1 = r1 & 0xFFu;
    r3 = r5;
    r0 = 0x0000000Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829aa14(r0, r1, r2, r3);
    *(volatile uint8_t *)((_frame + 999)) = (uint8_t)r0;
    r2 = *(volatile uint8_t *)((_frame + 999));
    r3 = 0x14208936u;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)((_frame + 999));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = r2 + r7;
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + (r2 << 1)));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint16_t)r2;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r3 = 0x14241D68u;
    r2 = 0x14208935u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r1 = r1 & 0xFFu;
    r3 = 0x14241DA4u;
    r0 = ext_0829aa14(r0, r1, r2, r3);
    *(volatile uint8_t *)((_frame + 999)) = (uint8_t)r0;
    r3 = *(volatile uint8_t *)((_frame + 999));
    r2 = 0x14208934u;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
L0829b068:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r7 = 0x14241D98u;
    r3 = 0x14241D5Cu;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r2 = 0x1420892Fu;
    r3 = r7;
    r1 = r1 & 0xFFu;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829aa14(r0, r1, r2, r3);
    *(volatile uint8_t *)((_frame + 999)) = (uint8_t)r0;
    r2 = *(volatile uint8_t *)((_frame + 999));
    r3 = 0x1420892Eu;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)((_frame + 999));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r5 = ~0x80000000u;
    r2 = r2 + r5;
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + (r2 << 1)));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r6 = 0x14241D78u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint16_t)r2;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r3 = 0x14241D54u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r2 = 0x1420892Bu;
    r3 = 0x14241D90u;
    r1 = r1 & 0xFFu;
    r0 = ext_0829aa14(r0, r1, r2, r3);
    *(volatile uint8_t *)((_frame + 999)) = (uint8_t)r0;
    r3 = *(volatile uint8_t *)((_frame + 999));
    r2 = 0x1420892Au;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r4 = 0x14241D3Cu;
    r2 = 0x1420891Fu;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    r3 = r6;
    r1 = r1 & 0xFFu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829aa14(r0, r1, r2, r3);
    *(volatile uint8_t *)((_frame + 999)) = (uint8_t)r0;
    r2 = *(volatile uint8_t *)((_frame + 999));
    r3 = 0x1420891Eu;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)((_frame + 999));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = r2 + r5;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + (r2 << 1)));
    r3 = 0x14208944u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint16_t)r2;
    r3 = *(volatile uint8_t *)((_frame + 999));
    r3 = r3 + r5;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + (r3 << 1)));
    r2 = *(volatile uint8_t *)((_frame + 999));
    r5 = r5 + r2;
    r3 = r3 & 0xFFFFu;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + (r5 << 1)));
    r3 = (r3 | sh_lsl(r2, 16u));
    r2 = 0xB1000034u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -48));
    r3 = (r3 | 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -48)) = (uint32_t)r3;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
