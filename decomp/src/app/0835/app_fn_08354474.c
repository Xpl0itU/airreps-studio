/*
 * app_fn_08354474 -- S865 stock function at 0x08354474.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 9/9 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08354474__08354474.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342ba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083519b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ec28(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08354474(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08354474;
L08354474:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x0402445Cu;
    r4 = 0x04025B98u;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = 0x000001B4u;
    r3 = r3 * r5 + r4;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1812));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1412));
    if (r1 == 0) goto L083544a6;
L0835448e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 40));
    r2 = 0xB0010000u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 436));
    r1 = (r1 & ~0x0FFF0000u) | ((r0 << 16) & 0x0FFF0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 436)) = (uint32_t)r1;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1404));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 388)) = (uint32_t)r3;
L083544a6:
    r3 = 0xB0010000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1640));
    r2 &= ~0x00000FFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1640)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1536));
    r0 = 0x1831u;
    _res = (r0 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 & 0xFFFFu;
    if (fZ) goto L0835452a;
L083544c2:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1544));
    r0 = 0x4044u;
    _res = (r0 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835452a;
L083544ce:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1552));
    r2 = sh_lsl(r2, 0x00000017u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0835452a;
L083544d6:
    r0 = 0x000001B4u;
    r0 = r5 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1796)) = (uint8_t)r7;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1544));
    r2 = 0x4004u;
    _res = (r2 & r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083544fa;
L083544f0:
    r0 = r0 + 0x00000578u;
    r0 = r0 + r4;
    r0 = ext_083519b0(r0, r1, r2, r3);
L083544fa:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r6) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = 0x04024488u;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r1 = 0x0402448Eu;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r3 = 0x000001B4u;
    r4 = r3 * r5 + r4;
    r2 = 0x14245C59u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1412));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 36)) = (uint8_t)r2;
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L0835452a:
    r0 = ext_0835ec28(r0, r1, r2, r3);
    goto L083544fa;
    return r0;
}
