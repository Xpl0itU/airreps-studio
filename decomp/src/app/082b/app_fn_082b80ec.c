/*
 * app_fn_082b80ec -- S865 stock function at 0x082B80EC.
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
 * cwork/fp-band1/sim/fn_082b80ec__082b80ec.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b7b28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b7bd0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b7c30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b7c4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b7c76(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t fn_082b80ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082b80ec;
L082b80ec:
    *(uint32_t *)(_frame + 992) = r3;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    { int64_t _d = (int64_t)(r3) - (0x00000022u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000022u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r5 = r1;
    if (fZ) goto L082b810a;
L082b80fa:
    { int64_t _d = (int64_t)(r3) - (0x0000003Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b810a;
L082b80fe:
    r1 = 0x0832FDBDu;
    r0 = 0x0832E881u;
    r2 = 0x000002A0u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082b810a:
    r1 = r5;
    r0 = r4 + 0x000000A0u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 2;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r3 = sh_lsl(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 | sh_lsr(r2, 7u));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r2 = (r2 & 0x00000007u);
    r3 = (r3 | sh_lsl(r2, 9u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 42)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r3 = (r3 >> 0) & 0x0000001Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 37)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r3 = (r3 >> 5) & 0x00000007u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    r3 = (r3 | sh_lsl(r2, 8u));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    r2 = (r2 & 0x0000000Fu);
    r3 = (r3 | sh_lsl(r2, 16u));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 60)) = (uint32_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    r2 = (r2 >> 4) & 0x0000000Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 35)) = (uint8_t)r2;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 11));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r6 = (r6 | sh_lsl(r0, 8u));
    r1 = (r1 & 0x0000000Fu);
    r6 = (r6 | sh_lsl(r1, 16u));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint32_t)r6;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r2 = (r2 >> 4) & 0x0000000Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 33)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 46)) = (uint16_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 15));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 84)) = (uint32_t)r2;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 19));
    r2 = (r2 | sh_lsl(r1, 8u));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 21));
    r1 = (r1 & 0x0000000Fu);
    r2 = (r2 | sh_lsl(r1, 16u));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 22));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 21));
    r2 = sh_lsl(r2, 0x00000004u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 | sh_lsr(r1, 4u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 23));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 52)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 29));
    r2 = (r2 & 0x000000E0u);
    { int64_t _d = (int64_t)(r2) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000020u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r8 = 0x00000002u;
    }
    if (!fZ) {
        r8 = 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 29)) = (uint8_t)r8;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 34));
    r2 = (r2 >> 7) & 0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 11));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r1 = (r1 | sh_lsl(r2, 8u));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r2 = (r2 & 0x0000000Fu);
    r1 = (r1 | sh_lsl(r2, 16u));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    r2 = (r2 | sh_lsl(r0, 8u));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    r0 = (r0 & 0x0000000Fu);
    r2 = (r2 | sh_lsl(r0, 16u));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r2 = 0x00000001u;
    }
    if (fC) {
        r2 = 0x00000000u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 30)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r6 = r3;
    }
    r7 = r4 + 0x0000001Cu;
    r1 = (r2 & 0x0000001Fu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56)) = (uint32_t)r6;
    r2 = sh_lsr(r2, 0x00000005u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r7;
    r2 = (uint32_t)(r2 == 0 ? 0 : ((int32_t)r1 == (-2147483647 - 1) && (int32_t)r2 == -1) ? (-2147483647 - 1) : (int32_t)r1 / (int32_t)r2);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint8_t)r2;
    r0 = ext_082b7bd0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    { int64_t _d = (int64_t)(r6) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r0)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r3 = (r3 >> 3) & 0x0000001Fu;
    r6 = r6 & 0xFFFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint8_t)r3;
    r1 = r6;
    r0 = r7;
    r0 = ext_082b7c30(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 76)) = (uint32_t)r0;
    r0 = r0 + r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 80)) = (uint32_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint8_t)r9;
    r0 = r7;
    r0 = ext_082b7c4c(r0, r1, r2, r3);
    _res = (r8 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 39));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 72)) = (uint32_t)r0;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000126u;
    }
    if (fZ) {
        r3 = 0x000000E2u;
    }
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint16_t)r3;
    if (r2 == 0) goto L082b8298;
L082b8260:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = (uint32_t)(r8 == 0 ? 0 : ((int32_t)r2 == (-2147483647 - 1) && (int32_t)r8 == -1) ? (-2147483647 - 1) : (int32_t)r2 / (int32_t)r8);
    r3 = r3 + r8;
    r1 = r5 + 0x00000023u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint16_t)r3;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000068u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = r4 + 0x00000070u;
    r1 = r5 + 0x0000002Bu;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r3;
    r0 = r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = r4 + 0x00000080u;
    r1 = r5;
    r0 = r4 + 0x00000058u;
    r0 = ext_082b7b28(r0, r1, r2, r3);
L082b8298:
    r0 = r4;
    r0 = ext_082b7c76(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 42));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r3 = 0x04E2u;
    r1 = r3 * r1;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 37));
    r3 = (uint32_t)((int32_t)(int16_t)(r3 & 0xFFFFu) * (int32_t)(int16_t)(r2 & 0xFFFFu));
    r2 = r3 & 0xFFu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    r3 = r2 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = 0x00000064u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + r1;
    r3 = r0 * r3 + r2;
    r0 = r7;
    r3 = r1 ? (r3 / r1) : 0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint8_t)r3;
    r3 = *(uint32_t *)(_frame + 992);
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
