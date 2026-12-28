/*
 * app_fn_082d93dc -- S865 stock function at 0x082D93DC.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 10/10 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082d93dc__082d93dc.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08308ec0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309240(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083093a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309500(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083095d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083096f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309c70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a040(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a0e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a2f0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082d93dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d93dc;
L082d93dc:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x04026C30u;
    r6 = 0xB0010000u;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 2944));
    r8 = 0x0402445Cu;
    r0 = 0x00000024u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083093a0(r0, r1, r2, r3);
    r3 = 0x14208938u;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 388)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 12));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r5 = r4;
    r1 = (r0 >> 1) & 0x00000001u;
    r0 = (r0 & 0x00000001u);
    r0 = ext_08309240(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r5 += 28;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d9490;
L082d941c:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 2));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1674)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 6));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082d948a;
L082d9438:
    r0 = ext_0830a040(r0, r1, r2, r3);
L082d943c:
    r3 = 0xB0010000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 176)) = (uint32_t)r9;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 2));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    }
    if (!fC) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    }
    r0 = ext_0830a2f0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r0 = 0x0271u;
    r2 = r5;
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = ext_08309500(r0, r1, r2, r3);
    r3 = 0xB0010000u;
    r2 = 0x00000027u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 784)) = (uint32_t)r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r2;
    r3 = 0x082D92DDu;
L082d947c:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 20)) = (uint32_t)r3;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 28)) = (uint32_t)r3;
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L082d948a:
    r0 = ext_08309c70(r0, r1, r2, r3);
    goto L082d943c;
L082d9490:
    r9 = 0x00000000u;
    r0 = ext_08308ec0(r0, r1, r2, r3);
    r0 = ext_0830a0e0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 504)) = (uint32_t)r9;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r10 = r4 + 0x00000024u;
    if (r7 != 0) goto L082d94f6;
L082d94a8:
    r0 = r5;
    r0 = ext_083096f0(r0, r1, r2, r3);
    r2 = r5;
    r1 = r5;
    r0 = 0x09C4u;
    r0 = ext_08309500(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint16_t)r7;
    r2 = r5;
    r1 = r10;
    r0 = 0x00000020u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083095d0(r0, r1, r2, r3);
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 492)) = (uint32_t)r3;
L082d94cc:
    r5 = 0xB0010000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 496)) = (uint32_t)r7;
    r3 = 0x000000EBu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 784)) = (uint32_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 420)) = (uint8_t)r3;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r0 = ext_0830a2f0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 500)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 504)) = (uint32_t)r3;
    r3 = 0x082D92EDu;
    goto L082d947c;
L082d94f6:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r7 = 0x0271u;
    r2 = r5;
    r1 = r5;
    r0 = r7 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309500(r0, r1, r2, r3);
    r2 = r5;
    r1 = r10;
    r0 = 0x00000020u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083095d0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 492)) = (uint32_t)r9;
    goto L082d94cc;
    return r0;
}
