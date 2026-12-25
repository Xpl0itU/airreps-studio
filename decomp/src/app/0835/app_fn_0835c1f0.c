/*
 * app_fn_0835c1f0 -- S865 stock function at 0x0835C1F0.
 *
 * C conversion (Task GT, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GT run, 2026-12-25): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 11/11 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0835c1f0__0835c1f0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342ba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08346750(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835c19c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e52c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e598(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e790(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835eb1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ebb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ec28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0836231c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08365fb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366168(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366578(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083666e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366828(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_0835c1f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t s16 = 0;
    uint32_t s17 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0835c1f0;
L0835c1f0:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = 0x0402445Cu;
    r6 = 0x04025B98u;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    *(uint32_t *)(_frame + 980) = s16;
    *(uint32_t *)(_frame + 984) = s17;
    r3 = 0x000001B4u;
    r3 = r3 * r5 + r6;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1412));
    r9 = r4 + 0x00000048u;
    r0 = r9;
    r0 = ext_0835e598(r0, r1, r2, r3);
    r3 = 0xB0010000u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1536));
    r2 = sh_lsl(r3, 0x0000001Bu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r2 = 0x14245C44u;
    }
    r1 = r3 & 0xFFFFu;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    }
    if (fN) {
        r3 = r3 + 0x00000001u;
    }
    if (fN) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    }
    r3 = sh_lsl(r1, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0835c4bc;
L0835c232:
    r3 = 0xB0010000u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1544));
    r3 = (r3 & 0x000000C3u);
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835c4bc;
L0835c242:
    r0 = ext_0835eb1c(r0, r1, r2, r3);
    r11 = r4 + 0x00000006u;
    r3 = r0 + 0x00000028u;
    r10 = r0;
    r1 = r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 516)) = (uint32_t)r0;
    r0 = r11;
    s16 = r3;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r0 = ext_083666e8(r0, r1, r2, r3);
    r1 = 0x04297350u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 38));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 965));
    r2 = (r2 & 0x00000007u);
    r0 = (r0 & ~0x00000007u) | ((r2 << 0) & 0x00000007u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 965)) = (uint8_t)r0;
    r1 = 0x000001B4u;
    r1 = r1 * r5 + r6;
    r8 = 0x000001B4u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 1404));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 9));
    r0 = (r0 & ~0x00000007u) | ((r2 << 0) & 0x00000007u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 9)) = (uint8_t)r0;
    r2 = r9;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 34));
    r1 = r4 + 0x0000004Cu;
    r0 = ext_0835e790(r0, r1, r2, r3);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 72));
    r1 = r2 + 0x00000271u;
    r1 = r1 & 0xFFFFu;
    r0 = 0x09C3u;
    { int64_t _d = (int64_t)(r1) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r0)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r2 = r2 - 0x00000753u;
    }
    if ((fC && !fZ)) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 72)) = (uint16_t)r2;
    }
    if ((fC && !fZ)) {
        r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 76));
    }
    if ((!fC || fZ)) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 72)) = (uint16_t)r1;
    }
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r2 = r2 + 0x00000004u;
    }
    if ((fC && !fZ)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 76)) = (uint32_t)r2;
    }
    r0 = r9;
    r0 = ext_0835e598(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r11;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r2;
    r0 = r4;
    r0 = ext_08346750(r0, r1, r2, r3);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r10 + 0x00000036u;
    r0 = r4 + 0x00000014u;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r1 = 0x14245C59u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 39));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 98));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 102));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 60)) = (uint8_t)r2;
    r1 = r10 + 0x00000067u;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x0000000Cu;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r9 = r10 + 0x00000054u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 964)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r2;
    *(volatile uint16_t *)((_frame + 972)) = (uint16_t)r2;
    r1 = r9;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    r0 = ext_08365fb8(r0, r1, r2, r3);
    r8 = r8 * r5;
    r11 = r8 + 0x000005E4u;
    if (r0 == 0) goto L0835c384;
L0835c336:
    r1 = r10 + 0x00000046u;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r1;
    r0 = ext_08365fb8(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 956));
    if (r0 == 0) goto L0835c35e;
L0835c348:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 37));
    r2 = (r2 | 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 37)) = (uint8_t)r2;
    r0 = r4 + 0x00000026u;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08342ba0(r0, r1, r2, r3);
L0835c35e:
    r1 = 0x04026170u;
    r2 = 0x000001B4u;
    r2 = r5 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r2;
    r0 = 0x0101u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 4)) = (uint16_t)r0;
    r2 = r2 + r6;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 80));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1504)) = (uint32_t)r1;
    r0 = r6 + r11;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = ext_08342ba0(r0, r1, r2, r3);
L0835c384:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 94));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 96)) = (uint32_t)r2;
    r1 = 0x000001B4u;
    r5 = r1 * r5 + r6;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 80));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1504)) = (uint32_t)r2;
    r1 = r9;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6 + r11;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 340));
    r2 = (r2 & ~0x00000004u);
    r2 = (r2 | 0x00000008u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 340)) = (uint8_t)r2;
    r0 = ext_0835e52c(r0, r1, r2, r3);
    r1 = s16;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 544)) = (uint32_t)r0;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x14242F09u;
    r0 = ext_08365fb8(r0, r1, r2, r3);
    r0 = r0 ? (uint32_t)__builtin_clz(r0) : 32u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 544));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1404));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1488)) = (uint32_t)r2;
    r0 = sh_lsr(r0, 0x00000005u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r9 = 0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 851)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 853)) = (uint8_t)r9;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 8));
    r2 = (r2 | 0x00000020u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 8)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 76));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 34)) = (uint32_t)r2;
    r0 = ext_0835c19c(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1404));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 111));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 10));
    r1 = (r1 & ~0x000000C0u) | ((r0 << 6) & 0x000000C0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 10)) = (uint8_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1404));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 112));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r1 = (r1 & ~0x0000000Cu) | ((r0 << 2) & 0x0000000Cu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint8_t)r1;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 113));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1816)) = (uint8_t)r0;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 114));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1815)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1404));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 11));
    r1 = (r1 & ~0x000000F0u) | ((r0 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 11)) = (uint8_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1404));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1816));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 9));
    r1 = (r1 & ~0x000000F0u) | ((r0 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 9)) = (uint8_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1412));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 119));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 192)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1815));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1816));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 115));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1808)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r1) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = r9;
    }
    if (fZ) {
        r3 = 0x00000000u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1812)) = (uint8_t)r3;
    if (fZ) goto L0835c490;
L0835c472:
    *(volatile uint32_t *)((_frame + 940)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 940)) + 4) = r1;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1813));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r2;
    r0 = r9;
    r1 = 0x060CDE0Du;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366168(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1813)) = (uint8_t)r9;
    r0 = r9;
    r0 = ext_08366828(r0, r1, r2, r3);
L0835c490:
    r0 = r8 + 0x00000578u;
    r0 = r0 + r6;
    r0 = ext_0836231c(r0, r1, r2, r3);
    r2 = 0x0000006Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x04025D44u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366578(r0, r1, r2, r3);
    r2 = 0xB0010000u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1664)) = (uint8_t)r3;
L0835c4ac:
    r2 = 0x000000FFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 28)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 20)) = (uint32_t)r3;
    s16 = *(uint32_t *)(_frame + 980);
    s17 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0835c4bc:
    r0 = ext_0835ec28(r0, r1, r2, r3);
    r0 = ext_0835ebb8(r0, r1, r2, r3);
    r2 = 0xB0010000u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1664)) = (uint8_t)r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 340)) = (uint8_t)r2;
    goto L0835c4ac;
    return r0;
}
