/*
 * app_fn_081e80fc -- S865 stock function at 0x081e80fc (ledger extent 686 bytes).
 *
 * C conversion (Task EG, 2026-12-16) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_eg.py, 2026-12-16): span 686; standard seeded differential PASS (128 cases); generic directed corpora 148+96 compared, zero failures; bespoke corpus 7 cases (the Task EE corpus), zero failures; block coverage 24/24. The Task EE bespoke divergence (candidate non-terminating loop) is ROOT-CAUSED as a harness callee-abstraction re-entry defect, not a candidate defect: the candidate's call to callee 0x081e84ac returns to an address that is itself a callee entry, and the old abstraction re-fired on the return arrival with the same stale LR (PC <- LR self-loop; the candidate burned the 300,000 cap at one PC while the original returns in 1,644 instructions). The fix (ArrivalTracker in itstate_fix.py, wired into all four runner chooks) abstracts an in-window callee visit only on a genuine call arrival. Task EE's named frame-slot hypothesis is refuted by audit: the original's [sp+0x24] store and reload map consistently to the candidate's _frame + 916. Regression: the exposed promoted population re-verified unchanged (adjudication-eg-sweep.json / -b.json).
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e5f40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e5f68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e61a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e61f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e6658(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e68e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e84ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e858c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e85e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e8bd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e8c14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t app_fn_081e80fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L081e80fc;
L081e80fc:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = 0x14230368u;
    r6 = r1;
    r8 = r2;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    r2 = 0x0000001Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + r2));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r1 = 0x0000000Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 * r1;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + r1));
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r5;
    { int64_t _d = (int64_t)(r2) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Cu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r2;
    r5 = r3;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r0 + 0x000000B4u;
L081e812e:
    r3 = *(volatile uint32_t *)((_frame + 900));
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L081e8188;
L081e8134:
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r2 = r7;
    r3 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000040u;
    r1 = r6;
    r0 = r4;
    r0 = ext_081e85e0(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)((_frame + 951));
    r3 = *(volatile uint8_t *)((_frame + 950));
    r3 = r3 + r2;
    r2 = *(volatile uint16_t *)((_frame + 952));
    { uint64_t _s = (uint64_t)(r3) + (0x00000016u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000016u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r11 = r3 + r2;
    r3 = *(volatile uint32_t *)((_frame + 900));
    { int64_t _d = (int64_t)(r3) - (r11);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r11)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L081e816a;
L081e815e:
    r2 = *(volatile uint32_t *)((_frame + 900));
    r3 = r7 + r11;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    if ((fZ || (fN != fV))) goto L081e8190;
L081e816a:
    r0 = r4;
    r0 = ext_081e84ac(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 944));
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 900));
    r0 = 0x0601BA04u;
    *(volatile uint32_t *)((_frame + 880)) = r11;
    *(volatile uint32_t *)((uint8_t *)((_frame + 880)) + 4) = r3;
    r2 = r6;
    r3 = r7;
    r1 = 0x00000005u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e5f40(r0, r1, r2, r3);
L081e8188:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L081e8190:
    r2 = *(volatile uint8_t *)((_frame + 944));
    { int64_t _d = (int64_t)(r2) - (0x000000FCu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FCu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e81b6;
L081e8198:
    if ((fC && !fZ)) goto L081e81ac;
L081e819a:
    { int64_t _d = (int64_t)(r2) - (0x000000F8u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000F8u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e822a;
L081e819e:
    r0 = 0x0601C8CBu;
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r7;
    r3 = r6;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e5f68(r0, r1, r2, r3);
    goto L081e8188;
L081e81ac:
    { uint64_t _s = (uint64_t)(r2) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081e8188;
L081e81b4:
    goto L081e819e;
L081e81b6:
    r3 = *(volatile uint16_t *)((_frame + 946));
    r2 = *(volatile uint8_t *)((_frame + 954));
    r1 = *(volatile uint8_t *)((_frame + 945));
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = r3 << (0x00000008u & 0xFFu);
    }
    if (!fZ) {
        r3 = r3 & 0xFFFFu;
    }
    if (!fZ) {
        r2 = r2 + r3;
    }
    r3 = r2 + sh_lsl(r2, 2u);
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 908));
    r2 = *(volatile uint32_t *)((_frame + 920));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r3 = r3 + r2;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r10 = 0x00000000u;
    }
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r10 = 0x00000001u;
    }
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e81f6;
L081e81ee:
    r1 = *(volatile uint16_t *)((_frame + 948));
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e822e;
L081e81f6:
    *(volatile uint32_t *)((_frame + 884)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 884)) + 4) = r11;
    r0 = 0x0601C915u;
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r2;
    r3 = r7;
    r2 = r6;
    r1 = 0x00000005u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e5f68(r0, r1, r2, r3);
    r3 = 0x000000F8u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 941)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r2 = r7;
    r1 = r6;
    r0 = r4;
    r3 = (uint32_t)(uintptr_t)(_frame + 880) + 0x0000003Du;
    r0 = ext_081e858c(r0, r1, r2, r3);
    r2 = r11;
    r1 = r6;
    r0 = r4;
    r0 = ext_081e8bd4(r0, r1, r2, r3);
L081e822a:
    r7 = *(volatile uint32_t *)((_frame + 916));
    goto L081e812e;
L081e822e:
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000040u;
    r0 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000054u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    *(volatile uint8_t *)((_frame + 965)) = (uint8_t)r8;
    *(volatile uint16_t *)((_frame + 968)) = (uint16_t)r5;
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e824e;
L081e8246:
    r3 = 0x0000FF00u;
    *(volatile uint16_t *)((_frame + 966)) = (uint16_t)r3;
L081e824e:
    r0 = ext_081e61a8(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 948));
    r2 = r6;
    { uint64_t _s = (uint64_t)(r3) + (0x00000014u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000014u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = r4;
    r0 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000054u;
    r0 = ext_081e6658(r0, r1, r2, r3);
    *(volatile uint16_t *)((_frame + 942)) = (uint16_t)r0;
    r0 = ext_081e61f0(r0, r1, r2, r3);
    r3 = 0x000000FEu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 941)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r2 = r5;
    r3 = (uint32_t)(uintptr_t)(_frame + 880) + 0x0000003Du;
    r1 = r8;
    r0 = r4;
    r0 = ext_081e858c(r0, r1, r2, r3);
    r3 = 0x00000013u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000055u;
    r1 = r8;
    r0 = r4;
    r0 = ext_081e858c(r0, r1, r2, r3);
    r3 = r7 + 0x00000014u;
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    r3 = r5 + 0x00000014u;
    r2 = *(volatile uint8_t *)((_frame + 951));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 950));
    r10 = *(volatile uint32_t *)((_frame + 924));
    r3 = r3 + r2;
    r2 = *(volatile uint16_t *)((_frame + 952));
    r3 = r3 + r2;
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r3;
    r3 = sh_asr(r3, 0x00000007u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
L081e82be:
    r3 = *(volatile uint32_t *)((_frame + 928));
    r2 = *(volatile uint32_t *)((_frame + 912));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L081e8372;
L081e82c6:
    r7 = (r3 & ~sh_asr(r3, 31u));
    r3 = *(volatile uint32_t *)((_frame + 904));
    r10 = (r3 & 0x0000007Fu);
    _res = r10;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r7 << (0x00000007u & 0xFFu);
    if (fZ) goto L081e8312;
L081e82d6:
    r2 = 0x00000080u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 904));
    r2 = *(volatile uint32_t *)((_frame + 924));
    { int64_t _d = (int64_t)(0x00000000u) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r3)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (r3 & 0x0000007Fu);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fN) {
        r10 = 0x00000000u - r3;
    }
    r2 = r2 + r7;
    r3 = r9;
    r1 = r6;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r10;
    r0 = ext_081e85e0(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 932));
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r10;
    r3 = r9;
    r2 = r2 + r7;
    r1 = r8;
    r0 = r4;
    r0 = ext_081e858c(r0, r1, r2, r3);
L081e8312:
    r3 = *(volatile uint8_t *)((_frame + 951));
    r2 = *(volatile uint8_t *)((_frame + 950));
    r2 = r2 + r3;
    r3 = *(volatile uint16_t *)((_frame + 952));
    { uint64_t _s = (uint64_t)(r2) + (0x00000014u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000014u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 + r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r2 = r2 + r5;
    r3 = (uint32_t)(uintptr_t)(_frame + 880) + 0x0000003Eu;
    r1 = r8;
    r0 = r4;
    r0 = ext_081e858c(r0, r1, r2, r3);
    r3 = 0x000000FCu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 941)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r2 = r5;
    r3 = (uint32_t)(uintptr_t)(_frame + 880) + 0x0000003Du;
    r1 = r8;
    r0 = r4;
    r0 = ext_081e858c(r0, r1, r2, r3);
    r2 = r11;
    r1 = r8;
    r0 = r4;
    r0 = ext_081e8c14(r0, r1, r2, r3);
    r0 = ext_081e61a8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 908));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r3 = *(volatile uint32_t *)((_frame + 920));
    r1 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000054u;
    r0 = r0 + r3;
    r5 = r5 + r11;
    r0 = ext_081e68e0(r0, r1, r2, r3);
    r0 = ext_081e61f0(r0, r1, r2, r3);
    goto L081e822a;
L081e8372:
    r2 = 0x00000080u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r10;
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r1 = r6;
    r3 = r9;
    r0 = r4;
    r0 = ext_081e85e0(r0, r1, r2, r3);
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r5) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r7)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r2 = r2 + r10;
    r3 = r9;
    r1 = r8;
    r0 = r4;
    r0 = ext_081e858c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 912));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r10 = r10 + 0x00000080u;
    goto L081e82be;
    return r0;
}
