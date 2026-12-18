/*
 * lc_fn_082d9840 -- S865 stock function at 0x082d9840 (ledger extent 604 bytes).
 *
 * C conversion (Task EJ, 2026-12-16) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, 2026-12-16): span 604; standard seeded differential PASS (127 cases compared of 128; the original does not complete in the rest at the applied cap); generic directed corpora 148+96 compared, zero failures; bespoke corpus 7 cases (1 carried from the Task EI corpus + 6 hand-built), zero failures; block coverage 50/50. Task EI figure was 36/50. Global-state handler: r5 = the sysram struct base 0x04025b98 (literal at 0x082d9a9c); entry r4 = [base+0x2ac] is the current object -- NULL returns at once, which is why the seeded corpora stall. The bespoke corpus forms the object in scratch ([CUR+0x10] <= [CUR+0xe] takes the parse arm, [CUR+0x12] = 0x100 sets the dispatch byte at [CUR+0x104]) and steers: type 0x22 with [base+0x364] = 5 (the 0x082d994e bit-field copy arm); type 6 with [base+0x154] = 0x80 (blocks 0x082d99c0..0x082d99da); type 0x1c with the mode byte at 0x14244d3a = 9 / 4 / 7 (blocks 0x082d99f6, 0x082d9a06, 0x082d9a16); type 0x14 falling through to the join with [base+0x2e0] / [base+0x2e4] != CUR (the 0x082d9a26 arm: [base+0x1011] = 0, [base+0x1012] = 1, [base+0x610] a formed object -> blocks 0x082d9a6c, 0x082d9a74, 0x082d9a82).
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308c00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308dc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083094d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083094f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309c40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309f50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309fe0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a0e0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t lc_fn_082d9840(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082d9840;
L082d9840:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x04025B98u;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 684));
    r6 = r0;
    r5 = r3;
    if (r4 == 0) goto L082d987a;
L082d9850:
    r8 = 0x00000000u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 666)) = (uint8_t)r8;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 836)) = (uint32_t)r8;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    { uint64_t _s = (uint64_t)(r0) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08308dc0(r0, r1, r2, r3);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082d9880;
L082d986c:
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = r3 + r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4)) = (uint16_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint8_t)r3;
L082d987a:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082d9880:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4)) = (uint16_t)r3;
    r3 = r3 + r4;
    r2 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r3 + 4)));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L082d98fc;
L082d9890:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 250));
    r3 = 0x14246010u;
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = r1 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 250)) = (uint8_t)r1;
    if (r2 == 0) goto L082d98aa;
L082d98a2:
    { int64_t _d = (int64_t)(r7) - (0x00000081u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000081u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r8;
    }
L082d98aa:
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r5 + 340)));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itett: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    }
    if ((fN != fV)) {
        r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    }
    if ((fN == fV)) {
        r3 = r3 + r4;
    }
    if ((fN == fV)) {
        r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -2));
    }
    r0 = ext_08309c40(r0, r1, r2, r3);
    if (r0 == 0) goto L082d98c8;
L082d98c2:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 250)) = (uint8_t)r3;
L082d98c8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 736));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d98da;
L082d98d0:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 740));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d9a26;
L082d98da:
    r0 = r7;
    r0 = ext_08309fe0(r0, r1, r2, r3);
    if (r0 != 0) goto L082d98ee;
L082d98e2:
    r1 = 0x08331116u;
    r0 = 0x0832E881u;
    r2 = 0x0D38u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082d98ee:
    r0 = r7;
    r0 = ext_083094d0(r0, r1, r2, r3);
L082d98f4:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 684)) = (uint32_t)r3;
    goto L082d987a;
L082d98fc:
    { int64_t _d = (int64_t)(r7) - (0x00000017u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000017u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d9926;
L082d9900:
    r3 = 0x142423F4u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L082d991e;
L082d9906:
    r3 = 0x142423EFu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L082d991e;
L082d990c:
    r3 = 0x101Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 22));
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    }
    if (fZ) {
        r2 = 0x00000001u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 14)) = (uint8_t)r2;
    }
L082d991e:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 628)) = (uint8_t)r3;
    goto L082d98c8;
L082d9926:
    { int64_t _d = (int64_t)(r7) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x0000000Du)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d993a;
L082d992a:
    r0 = ext_0830a0e0(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x000000F0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x000000F0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = (r0 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 624)) = (uint32_t)r0;
    goto L082d98c8;
L082d993a:
    { int64_t _d = (int64_t)(r7) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000004u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d9a22;
L082d993e:
    { int64_t _d = (int64_t)(r7) - (0x00000022u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000022u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d99bc;
L082d9942:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 868));
    r2 = (r3 & 0x00000005u);
    { int64_t _d = (int64_t)(r2) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000005u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d99ae;
L082d994e:
    r3 = 0x04297350u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 402));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 966));
    r2 = (r2 & ~0x000000C0u) | ((r1 << 6) & 0x000000C0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 966)) = (uint8_t)r2;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 401));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 964));
    r2 = (r2 & ~0x0000000Cu) | ((r1 << 2) & 0x0000000Cu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 964)) = (uint8_t)r2;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 416));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 965));
    r2 = (r2 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 965)) = (uint8_t)r2;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 416));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 967));
    r2 = (r2 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 967)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 868)) = (uint8_t)r8;
L082d9994:
    r3 = 0x14208D00u;
    r1 = 0x060CE001u;
    r2 = 0xFFFFFFFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 868));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    goto L082d98c8;
L082d99ae:
    r3 = (r3 & ~0x00000001u);
    r3 = (r3 | 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 868)) = (uint8_t)r3;
    goto L082d9994;
L082d99bc:
    { int64_t _d = (int64_t)(r7) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000006u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d99e8;
L082d99c0:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 340));
    r0 = sh_lsl(r2, 0x0000001Au);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082d98c8;
L082d99ca:
    r1 = sh_lsl(r2, 0x00000018u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082d98c8;
L082d99d0:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    _res = (r2 & 0x000000FDu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d98c8;
L082d99da:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 17));
    r0 = r6 + 0x00000150u;
    r0 = ext_08309f50(r0, r1, r2, r3);
    goto L082d98c8;
L082d99e8:
    { int64_t _d = (int64_t)(r7) - (0x0000001Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x0000001Cu)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d98c8;
L082d99ee:
    r2 = 0x14244D3Au;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r3) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000009u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d9a02;
L082d99f6:
    r1 = 0x060CE04Au;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082d99fa:
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
    goto L082d98c8;
L082d9a02:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d9a16;
L082d9a06:
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r0 = ext_083094f0(r0, r1, r2, r3);
    r1 = 0x060CE088u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d99fa;
L082d9a16:
    r1 = 0x060CE0C3u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    goto L082d98c8;
L082d9a22:
    r7 = 0x00000003u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d98c8;
L082d9a26:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = r3 + r4;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -1));
    r3 = (r2 >> 1) & 0x00000001u;
    r2 = sh_lsl(r2, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082d9a50;
L082d9a36:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 340));
    r3 = (r3 & 0x00000021u);
    { int64_t _d = (int64_t)(r3) - (0x00000021u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000021u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    }
    if (fZ) {
        r0 = 0x000000FFu;
    }
    r2 = r4;
    r1 = 0x0000000Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308c00(r0, r1, r2, r3);
    goto L082d98f4;
L082d9a50:
    r2 = 0x1011u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r2));
    { int64_t _d = (int64_t)(r2) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FFu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d9a6a;
L082d9a5a:
    r3 = 0x1012u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = 0x00000000u;
    }
    if ((!fC || fZ)) {
        r3 = 0x00000001u;
    }
L082d9a6a:
    if (r3 == 0) goto L082d9a94;
L082d9a6c:
    r7 = (r7 & 0x000000FBu);
    { int64_t _d = (int64_t)(r7) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000010u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d9a94;
L082d9a74:
    r3 = 0x000001B4u;
    r2 = r3 * r2 + r5;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1552));
    if (r2 == 0) goto L082d9a94;
L082d9a82:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 22));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 16));
    r2 = 0x1014u;
    r3 = r3 - sh_lsl(r1, 1u);
    r3 = (r3 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + r2)) = (uint32_t)r3;
L082d9a94:
    r0 = r4;
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082d98f4;
    return r0;
}
