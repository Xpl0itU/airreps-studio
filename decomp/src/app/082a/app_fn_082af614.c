/*
 * app_fn_082af614 -- S865 stock function at 0x082AF614.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 8/8 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082af614__082af614.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083094b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309f70(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082af614(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082af614;
L082af614:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 85));
    r7 = r0 + 0x00000051u;
    r6 = (r3 & 0x000000E0u);
    r3 = (r3 & 0x0000001Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 85)) = (uint8_t)r3;
    r1 = 0x00000005u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r0 = r7;
    r8 = r2;
    r0 = ext_08309f70(r0, r1, r2, r3);
    r5 = r0;
    r0 = ext_083094b0(r0, r1, r2, r3);
    r1 = 0x00000025u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 & 0xFFu;
    r3 = r1 ? (r0 / r1) : 0;
    r0 = r0 - r1 * r3;
    r3 = r0 & 0xFFu;
    r2 = 0x00000026u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = 0x00000001u;
L082af652:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 80));
    { int64_t _d = (int64_t)(r0) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r5)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L082af662;
L082af65a:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = (r2 & 0x000000FFu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082af6aa;
L082af662:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 81));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 86));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 78));
    }
    if (fZ) {
        r3 = (r3 | 0x00000004u);
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 78)) = (uint8_t)r3;
    }
    r2 = (r2 ^ r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 85));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 90));
    r3 = (r3 | r6);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 85)) = (uint8_t)r3;
    r1 = 0x00000005u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 ^ r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 984);
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r0 = ext_08309f70(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r0 = 0x00000000u;
    }
    if ((fC && !fZ)) {
        r0 = 0x00000001u;
    }
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L082af6aa:
    { int64_t _d = (int64_t)(r3) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r0 = 0x00000001u;
    }
    if (fC) {
        r0 = 0x00000002u;
    }
    r0 = r0 + r3;
    lr_ = (r0 >> 3) & 0x0000001Fu;
    r0 = (r0 & 0x00000007u);
    lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + lr_));
    r0 = (uint32_t)((int32_t)lr_ >> (r0 & 0xFFu));
    r0 = sh_lsl(r0, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082af6ee;
L082af6c8:
    r9 = r3 >> (0x00000003u & 0xFFu);
    lr_ = (r3 & 0x00000007u);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r9));
    r10 = (uint32_t)((int32_t)r0 >> (lr_ & 0xFFu));
    _res = (r10 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082af6ee;
L082af6de:
    lr_ = r12 << (lr_ & 0xFFu);
    r0 = (r0 & ~lr_);
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r9)) = (uint8_t)r0;
    r5 = r5 & 0xFFu;
L082af6ee:
    { uint64_t _s = (uint64_t)(r3) + (0x00000007u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000007u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r3 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)r0 == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)r0 / (int32_t)r1);
    r3 = r0 - r1 * r3;
    r3 = r3 & 0xFFu;
    goto L082af652;
    return r0;
}
