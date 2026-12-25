/*
 * app_fn_08364b68 -- S865 stock function at 0x08364B68.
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
 * cwork/fp-band1/sim/fn_08364b68__08364b68.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08347608(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08361d2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0836240c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083642b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08364974(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08364988(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08364b68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08364b68;
L08364b68:
    *(uint32_t *)(_frame + 992) = r3;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x04026C30u;
    { int64_t _d = (int64_t)(r1) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000005u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r8 = r1;
    r3 = r3 & 0xFFu;
    r1 = 0x00000170u;
    r3 = r1 * r3 + r2;
    r2 = 0x15E4u;
    r4 = r0;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r2));
    r3 = 0xB0010000u;
    r0 = r8;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 414));
    r0 = ext_083642b4(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000054u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000054u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r6 = r6 & 0xFFu;
    if ((fN != fV)) goto L08364c4a;
L08364b96:
    r9 = r6 >> (0x00000001u & 0xFFu);
    r6 = r7 + sh_lsr(r6, 1u);
    r0 = r4;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 116));
    r1 = r5;
    r0 = ext_08364988(r0, r1, r2, r3);
    r0 = r0 + r5;
    r4 = r0 & 0xFFu;
    { int64_t _d = (int64_t)(r4) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000001Fu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r7 + 0x0000009Cu;
    if ((!fC || fZ)) goto L08364c2a;
L08364bb6:
    r4 = 0x00000020u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 116)) = (uint8_t)r4;
L08364bbc:
    r1 = r9;
    r0 = r5;
    r0 = ext_08364974(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Au)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 116)) = (uint8_t)r3;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r4 = 0x00000000u;
    }
    if ((fC && !fZ)) {
        r4 = 0x00000001u;
    }
L08364bd4:
    r1 = 0x00000005u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08347608(r0, r1, r2, r3);
    r0 = 0x00000028u - r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 162));
    r0 = r0 & 0xFFu;
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r4 = 0x00000001u;
    }
    { int64_t _d = (int64_t)(r3) - (0x00000FA0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000FA0u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08364c02;
L08364bf2:
    r3 = r7 + 0x00000074u;
L08364bf6:
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08364c36;
L08364bfa:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 162)) = (uint16_t)r3;
    if (r0 != 0) goto L08364c06;
L08364c02:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08364c40;
L08364c06:
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_0836240c(r0, r1, r2, r3);
    if (r0 == 0) goto L08364c1c;
L08364c12:
    r2 = r7 + 0x00000074u;
    r1 = r5;
    r0 = ext_08361d2c(r0, r1, r2, r3);
L08364c1c:
    r0 = r5;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(_frame + 992);
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L08364c2a:
    { int64_t _d = (int64_t)(r4) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000006u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 116)) = (uint8_t)r4;
    if ((fC && !fZ)) goto L08364bbc;
L08364c32:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08364bd4;
L08364c36:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = sh_lsr(r2, 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r3 += 1;
    goto L08364bf6;
L08364c40:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 162));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 162)) = (uint16_t)r3;
L08364c4a:
    r3 = *(uint32_t *)(_frame + 992);
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
