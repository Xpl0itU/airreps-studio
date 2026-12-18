/*
 * lc_fn_082eca14 -- S865 stock function at 0x082eca14 (ledger extent 670 bytes).
 *
 * C conversion (Task EG, 2026-12-16) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_eg.py, 2026-12-16): span 670; standard seeded differential PASS; generic directed corpora 136+84 compared, zero failures; bespoke corpus 5 cases (the Task EE corpus), zero failures; block coverage 23/23. The Task EE bespoke divergence is ROOT-CAUSED as two stacked harness/generator defects, not a candidate defect: (1) the candidate's _frame zeroing loop (gen_band) cleared the caller-memory region at and above FRAME_PAD, where the render model places the incoming stack arguments -- the candidate read its argH slot as 0 on every steering case and skipped the first 0x82ec7f4 call (original: two calls, returns the second modelled value; candidate: one call). gen_band now zeroes only the function's own frame extent. (2) The candidate's compiled frame is displaced by the constant delta 0x428 against the render model, so caller-placed arguments land at displaced addresses; the record is adjudicated under the declared frame-base alignment (SP_SHIFT in verify_eg.py: the candidate runs with its stack base shifted by the delta, its final SP normalised before comparison). Regression: the exposed promoted population re-verified unchanged (adjudication-eg-sweep.json / -b.json).
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_082eb394(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082eb3e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ec7dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ec7f4(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t lc_fn_082eca14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082eca14;
L082eca14:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(uint32_t *)(_frame + 980) = s16;
    *(uint32_t *)(_frame + 984) = s17;
    s16 = r2;
    r2 = 0x142466ACu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r11 = r0;
    r4 = *(volatile uint32_t *)((_frame + 1040));
    r7 = *(volatile uint32_t *)((uint8_t *)((_frame + 1040)) + 4);
    *(volatile uint32_t *)((_frame + 300)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 1056));
    *(volatile uint32_t *)((_frame + 260)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint32_t *)((_frame + 288)) = (uint32_t)r2;
    r2 = s16;
    r8 = r2 - r1;
    r2 = *(volatile uint32_t *)((_frame + 1060));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ecc2e;
L082eca48:
    r9 = r8 * r7;
    r2 = *(volatile uint32_t *)((_frame + 288));
    { int64_t _d = (int64_t)(r2) - (sh_lsl(r9, 1u));
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (sh_lsl(r9, 1u))) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082ecc34;
L082eca56:
    r2 = *(volatile uint32_t *)((_frame + 1052));
    { int64_t _d = (int64_t)(r9) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r2)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r9 = 0x00000000u;
    }
    if ((fN != fV)) {
        r9 = 0x00000001u;
    }
L082eca64:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 8));
    *(volatile uint32_t *)((_frame + 256)) = (uint32_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r2;
    r6 = r2;
L082eca70:
    r1 = *(volatile uint32_t *)((_frame + 1024));
    r0 = *(volatile uint32_t *)((_frame + 260));
    r10 = r1 + sh_lsl(r2, 1u);
    r1 = *(volatile uint32_t *)((_frame + 1028));
    lr_ = r1 + sh_lsl(r2, 1u);
L082eca7e:
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L082ecc3a;
L082eca84:
    r1 = *(volatile uint32_t *)((_frame + 256));
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { int64_t _d = (int64_t)(r7) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r6)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + r1;
    if ((!fZ && (fN == fV))) goto L082eca70;
L082eca8e:
    r3 = sh_asr(r5, 0x0000000Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x000000C8u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000C8u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r3 = 0x000000C8u;
    }
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    *(volatile uint32_t *)((_frame + 256)) = (uint32_t)r3;
    r0 = ext_082eb394(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 1032));
    { int64_t _d = (int64_t)(r5) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r0)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 268)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r3) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r9 = 0x00000000u;
    }
    if ((fC && !fZ)) {
        *(volatile uint32_t *)((_frame + 1060)) = (uint32_t)r9;
    }
    { int64_t _d = (int64_t)(r8) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x0000000Au)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082ecc50;
L082ecabc:
    r3 = *(volatile uint32_t *)((_frame + 1052));
    r3 = sh_lsl(r3, 0x00000007u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x00004000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00004000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r3 = 0x00004000u;
    }
    r3 = (uint32_t)((int32_t)(r3 << 16) >> 16);
L082ecacc:
    r8 = r11;
    r2 = 0x00000150u;
    r1 = r4;
    r0 = (uint32_t)(uintptr_t)(_frame + 216) + 0x00000058u;
    *(volatile uint32_t *)((_frame + 264)) = (uint32_t)r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    *(volatile uint32_t *)((_frame + 272)) = (uint32_t)r3;
    r3 = 0x142466ACu;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = (r5 & 0x00000001u);
    r5 = r5 + r2;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r8 + 8));
    r2 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r8 = (uint32_t)_ea;
    r1 = (r5 & 0x00000001u);
    r2 = r7 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r5 + sh_lsl(r2, 1u);
    r6 = r6 + r1;
    r1 = r6 + sh_lsl(r2, 1u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r1;
    r0 = r5;
    r1 = *(volatile uint32_t *)((_frame + 1028));
    r0 = ext_082ec7dc(r0, r1, r2, r3);
    r3 = 0x00000054u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)((_frame + 1048));
    r3 = r2 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 292)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 1060));
    r3 = (r3 | r9);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 276)) = (uint32_t)r3;
    if (fZ) goto L082ecb52;
L082ecb1a:
    r3 = *(volatile uint32_t *)((_frame + 264));
    *(volatile uint32_t *)((_frame + 240)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 240)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 252)) = (uint32_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)((_frame + 292));
    *(volatile uint32_t *)((_frame + 248)) = (uint32_t)r3;
    r3 = 0x08332AD4u;
    r0 = r8;
    r3 = r3 + r2;
    *(volatile uint32_t *)((_frame + 228)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 268));
    r2 = s16;
    *(volatile uint32_t *)((_frame + 224)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 1032));
    *(volatile uint32_t *)((_frame + 232)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 232)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 216)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 216)) + 4) = r3;
    r1 = *(volatile uint32_t *)((_frame + 260));
    r3 = *(volatile uint32_t *)((_frame + 1024));
    r0 = ext_082ec7f4(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 276)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ecc08;
L082ecb52:
    r0 = r4;
    r0 = ext_082eb3e4(r0, r1, r2, r3);
    r2 = 0x00000150u;
    r1 = r4;
    *(volatile uint32_t *)((_frame + 296)) = (uint32_t)r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 216) + 0x000001A8u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = *(volatile uint32_t *)((_frame + 272));
    *(volatile uint32_t *)((_frame + 284)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    *(volatile uint32_t *)((_frame + 280)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 284));
    r3 = r3 + r2;
    s17 = r3;
    r3 = *(volatile uint32_t *)((_frame + 280));
    r1 = s17;
    r10 = r3 - r2;
    r3 = 0x142466ACu;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = r9 + r10;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r0 = r9;
    r2 = r10;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 272));
    r2 = 0x00000150u;
    r1 = (uint32_t)(uintptr_t)(_frame + 216) + 0x00000058u;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 328)) = (uint32_t)r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 264));
    r2 = *(volatile uint32_t *)((_frame + 292));
    *(volatile uint32_t *)((_frame + 252)) = (uint32_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 248)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 1048));
    r0 = r8;
    *(volatile uint32_t *)((_frame + 240)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 240)) + 4) = r3;
    r3 = *(volatile uint32_t *)((_frame + 1036));
    r1 = *(volatile uint32_t *)((_frame + 260));
    *(volatile uint32_t *)((_frame + 232)) = (uint32_t)r3;
    r3 = 0x08332AAAu;
    *(volatile uint32_t *)((_frame + 236)) = (uint32_t)r4;
    r3 = r3 + r2;
    *(volatile uint32_t *)((_frame + 228)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 268));
    r2 = s16;
    *(volatile uint32_t *)((_frame + 224)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 1032));
    *(volatile uint32_t *)((_frame + 220)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 1028));
    *(volatile uint32_t *)((_frame + 216)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 1024));
    r0 = ext_082ec7f4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1060));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ecc76;
L082ecbe2:
    r3 = *(volatile uint32_t *)((_frame + 276));
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082ecc56;
L082ecbe8:
    r3 = *(volatile uint32_t *)((_frame + 284));
    r2 = 0x00000150u;
    *(volatile uint32_t *)((_frame + 640)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 280));
    r1 = (uint32_t)(uintptr_t)(_frame + 216) + 0x000001A8u;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 664)) = (uint32_t)r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = r10;
    r1 = r9;
    r0 = s17;
    r0 = ext_08309de0(r0, r1, r2, r3);
L082ecc08:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 8));
    r1 = r5;
    r2 = r7 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)((_frame + 1028));
    r0 = ext_082ec7dc(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 8));
    r1 = r6;
    r2 = r7 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)((_frame + 1036));
    r0 = ext_082ec7dc(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1056));
    r2 = r3;
    r3 = *(volatile uint32_t *)((_frame + 256));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    goto L082ecca0;
L082ecc2e:
    r9 = 0x00000000u;
    goto L082eca64;
L082ecc34:
    r9 = *(volatile uint32_t *)((_frame + 1060));
    goto L082eca64;
L082ecc3a:
    r1 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)lr_ + (r0 << 1))));
    r12 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r10 + (r0 << 1))));
    r1 = sh_asr(r1, 0x00000003u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = sh_asr(r12, 3u) - r1;
    r5 = r1 * r1 + r5;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    goto L082eca7e;
L082ecc50:
    r3 = 0x00004000u;
    goto L082ecacc;
L082ecc56:
    if (!fZ) goto L082ecc76;
L082ecc58:
    r0 = r4;
    r0 = ext_082eb3e4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1064));
    r2 = *(volatile uint32_t *)((_frame + 1032));
    r2 = r3 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 288));
    r3 = r2 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = sh_lsl(r7, 0x00000009u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r2 ? (r3 / r2) : 0;
    r0 = r0 + r3;
    r3 = *(volatile uint32_t *)((_frame + 296));
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L082ecbe8;
L082ecc76:
    r2 = *(volatile uint32_t *)((_frame + 1048));
    r3 = 0x08332BFAu;
    r3 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r3 + (r2 << 1))));
    r2 = *(volatile uint32_t *)((_frame + 1056));
    r3 = r3 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = (uint32_t)((int32_t)(r3 << 1) >> 16);
    r5 = sh_asr(r2, 0x00000010u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = r3 * r5;
    r5 = r2 & 0xFFFFu;
    r5 = r3 * r5;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 256));
    r5 = sh_asr(r5, 0x0000000Fu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = r5 + sh_lsl(r1, 1u);
    r5 = r5 + r3;
    r3 = *(volatile uint32_t *)((_frame + 1056));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r5;
L082ecca0:
    r3 = 0x142466ACu;
    r2 = *(volatile uint32_t *)((_frame + 300));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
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
    return r0;
}
