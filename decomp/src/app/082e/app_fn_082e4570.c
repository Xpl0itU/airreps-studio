/*
 * app_fn_082e4570 -- S865 stock function at 0x082E4570.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 6/6 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082e4570__082e4570.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309430(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309c90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309f80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a240(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082e4570(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082e4570;
L082e4570:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r3;
    r8 = r3 + 0x00000012u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 128));
    r7 = r0;
    r0 = r1;
    { int64_t _d = (int64_t)(r3) - (0x000001E0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000001E0u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r1 = 0x000001E0u;
    }
    if (!fC) {
        r1 = r3 ? (r1 / r3) : 0;
    }
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r1 = 0x00000001u;
    }
    r3 = r3 + r1;
    r4 = r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint16_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    r0 = ext_08309430(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    r0 = r4 + 0x00000040u;
    r0 = ext_08309f80(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 54));
    r6 = 0x04E2u;
    r6 = r3 * r6;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r6 ? (r0 / r6) : 0;
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r6 = r6 & 0xFFFFu;
    r2 = r3 * r6;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r3 = r3 + sh_lsl(r2, 2u);
    r3 = (r3 & ~0xF0000000u);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 68));
    *(volatile uint16_t *)((_frame + 980)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000018u;
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000028u;
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000020u;
    r0 = ext_0830a240(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000018u;
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    r0 = ext_08309f80(r0, r1, r2, r3);
    r1 = r8;
    r9 = r0;
    r0 = ext_08309c90(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 54));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 27)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 31)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 33)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000016u;
    if (!fZ) goto L082e46a0;
L082e462c:
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x00000029u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 46));
    { uint64_t _s = (uint64_t)(r3) + (0x0000000Au);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x0000000Au) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L082e463a:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 50)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 37));
    if (r3 == 0) goto L082e4648;
L082e4642:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint8_t)r3;
L082e4648:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r9;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 50));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r1 = 0x060D2171u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 26));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 22));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r2;
    r1 = 0x060D21D0u;
    r3 = (r3 & 0x0000001Fu);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 168));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 26));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 32));
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 & ~0x000000E0u) | ((r3 << 5) & 0x000000E0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 26)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    r6 = r6 + r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 34)) = (uint16_t)r6;
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L082e46a0:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    r3 = r3 + r6;
    goto L082e463a;
    return r0;
}
