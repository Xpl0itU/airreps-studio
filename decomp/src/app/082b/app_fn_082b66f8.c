/*
 * app_fn_082b66f8 -- S865 stock function at 0x082B66F8.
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
 * cwork/fp-band1/sim/fn_082b66f8__082b66f8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5f4e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082b66f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082b66f8;
L082b66f8:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 88));
    r5 = r1;
    if (r1 != 0) goto L082b670e;
L082b6702:
    r1 = 0x0832FD93u;
    r0 = 0x0832E881u;
    r2 = 0x053Fu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082b670e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 24)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 25)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 23));
    r7 = 0x14242404u;
    r3 = (r3 >> 0) & 0x0000000Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 23));
    r3 = (r3 >> 4) & 0x0000000Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 29)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 26)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 27)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r2 = (r2 & 0x0000000Fu);
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 34)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    r2 = (r2 & 0x0000000Fu);
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 36)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 15));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 38)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 40)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 33));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 31));
    r3 = r3 + sh_lsl(r2, 16u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 72)) = (uint32_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 30));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r3 = r3 + sh_lsl(r2, 16u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 76)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 34));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 42)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r3 = r3 + sh_lsl(r2, 16u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 60)) = (uint32_t)r3;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 44)) = (uint8_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = (r3 >> 7) & 0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 46)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 47)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 48)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 5));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000000u;
    }
    if (!fZ) {
        r3 = 0x000000FAu;
    }
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 50)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 26));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 52)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    r2 = (r3 & 0x0000000Fu);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    r3 = r3 + sh_lsl(r2, 16u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 72)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    r2 = (r3 & 0x0000000Fu);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r3 = r3 + sh_lsl(r2, 16u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 76)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 321));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b684a;
L082b67d2:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 320));
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b684a;
L082b67da:
    r2 = r3 + sh_lsl(r3, 2u);
    r2 = r3 + sh_lsl(r2, 1u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 84)) = (uint8_t)r3;
    r1 = r1 + 0x00000147u;
    r0 = r6 + 0x00000055u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 323));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 46)) = (uint16_t)r2;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 325));
L082b67fe:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 38));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 26));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 48)) = (uint16_t)r3;
    r0 = ext_082b5f4e(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 40));
    r2 = r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 27));
    r0 = ext_082b5f4e(r0, r1, r2, r3);
    r0 = r0 + r2;
    r0 = r0 + 0x0000012Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 68)) = (uint32_t)r0;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 52));
    r3 = 0x04E2u;
    r2 = r3 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19));
    r1 = 0x00000064u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r1 * r0 + r3;
    r3 = r2 ? (r3 / r2) : 0;
    r3 = r3 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 15)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    r3 = r3 + r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 15));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1028));
    r3 = r3 + r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1028)) = (uint16_t)r3;
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082b684a:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 84)) = (uint8_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 46)) = (uint16_t)r3;
    goto L082b67fe;
    return r0;
}
