/*
 * app_fn_08360320 -- S865 stock function at 0x08360320.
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
 * cwork/fp-band1/sim/fn_08360320__08360320.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834ab7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834e5f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834e868(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e764(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ea84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ea9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0836248c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366168(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366848(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08360320(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08360320;
L08360320:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r5 = 0x04026C30u;
    r6 = r6 + r0;
    r3 = 0x00000170u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + -2));
    r9 = r2 - 0x00000005u;
    r9 = r9 & 0xFFu;
    r3 = r3 * r9 + r5;
    r1 = 0x15E4u;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    r1 = 0x060D1469u;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 7));
    r4 = sh_lsl(r4, 0x00000006u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = (r4 & 0x00000040u);
    r4 = (r4 | r2);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x1658u;
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r2));
    r3 = 0x0753u;
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r11 = r3;
    }
    r3 = 0x142451B4u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r2 = r11 + 0x00000139u;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r11 = r3;
    }
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r11;
    r7 = r0;
    r0 = r2;
    r0 = ext_08366168(r0, r1, r2, r3);
    r3 = 0x04E1u;
    r4 = (r4 | ~0x0000007Fu);
    { int64_t _d = (int64_t)(r11) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (r3)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r6;
    r4 = r4 & 0xFFu;
    if ((fC && !fZ)) goto L083603a2;
L08360396:
    r1 = 0x08331528u;
    r0 = 0x0832E881u;
    r2 = 0x0C54u;
    r0 = ext_08366848(r0, r1, r2, r3);
L083603a2:
    r3 = 0x00000170u;
    r5 = r3 * r9 + r5;
    r5 = r5 + 0x00001600u;
    { uint64_t _s = (uint64_t)(r5) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r9 = 0x00000000u;
    r11 = r11 & 0xFFFFu;
L083603b8:
    { int64_t _d = (int64_t)(r9) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000006u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083603d8;
L083603be:
    r0 = r4;
    r0 = ext_0834e868(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 10));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 8)) = (uint16_t)r3;
    r0 = r7;
    r0 = ext_0836248c(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L083603d8:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 1));
    r3 = r9 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08360448;
L083603e4:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 956)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 956)) + 4) = r2;
    r3 = 0x142451B4u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 18));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r2 = r11;
    r3 = r4;
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r0 = ext_0834e5f4(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    r0 = r2;
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r0 = ext_0835ea9c(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    r0 = r2;
    r1 = r8 + 0x0000006Cu;
    r0 = ext_0835ea84(r0, r1, r2, r3);
    r3 = 0x142451B4u;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 18));
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    r1 = sh_lsl(r1, 0x00000002u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r5;
    r0 = ext_0834ab7c(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    r0 = r5;
    r0 = ext_0835e764(r0, r1, r2, r3);
    r3 = 0x04E2u;
    r0 = r3 ? (r0 / r3) : 0;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 10)) = (uint16_t)r0;
L08360434:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 10));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 4));
    r3 = r3 + r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 12)) = (uint16_t)r3;
    r9 = r9 + 0x00000001u;
    { uint64_t _s = (uint64_t)(r6) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L083603b8;
L08360448:
    r3 = 0xFFFFFFFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 10)) = (uint16_t)r3;
    goto L08360434;
    return r0;
}
