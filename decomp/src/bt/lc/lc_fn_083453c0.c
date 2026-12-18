/*
 * lc_fn_083453c0 -- S865 CM4, span 716.
 *
 * Task FA2: full-chain PASS at full coverage.
 * std PASS (128 seeded cases, 128 completed); gen 148
 * compared, gen2 96 compared, bespoke 10 compared
 * (HAND 10 in verify_ej.py), zero failures, 61/61
 * basic blocks covered on the original.
 * A 0x55aa-magic command handler: entry r0 carries
 * the magic, a table index (low byte) and a selector
 * (bits[15:8]). The per-index record at [0x14206db0]
 * and the selector record's +0x60 word are poked;
 * 0x083451e8 is modelled to form the [sp+0x1b] table
 * index byte. The record's +0x1c word is called
 * through the indirect-call model (registered target
 * 0x0F000000) with a canary-guarded stack descriptor:
 * the model leaves the canaries intact, rewrites one
 * to the "Wire" signature, smashes it, or flips the
 * record's +0x34 state byte to 2 mid-call
 * (abs_writes), steering every post-call arm; the
 * RAM callback-struct fields (0x14206db4-indexed)
 * are poked to an unmapped thumb address so the
 * table calls abstract as pass-throughs, and one
 * case seed is chosen whose harness-seeded SCB ICSR
 * page reads as no-active-interrupt. Class:
 * coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083451e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083452ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08345310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08345354(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083456a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083456c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366278(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083665f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366898(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366928(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t lc_fn_083453c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L083453c0;
L083453c0:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r6;
    r3 = 0x55AAu;
    { int64_t _d = (int64_t)(r3) - (sh_lsr(r0, 16u));
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (sh_lsr(r0, 16u))) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r0;
    r4 = r1;
    r8 = r2;
    if (!fZ) goto L0834567c;
L083453de:
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0834567c;
L083453e4:
    r7 = r0 & 0xFFu;
    r1 = (uint32_t)(uintptr_t)(_frame + 864) + 0x0000001Bu;
    r0 = r7;
    r0 = ext_083451e8(r0, r1, r2, r3);
    r3 = 0x00000038u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r7 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r3 = 0x14206DB0u;
    r2 = *(volatile uint32_t *)((_frame + 880));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 876)) = (uint32_t)r0;
    r3 = r3 + r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 52));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08345680;
L0834540a:
    r2 = (r9 >> 8) & 0x000000FFu;
    *(volatile uint32_t *)((_frame + 884)) = (uint32_t)r2;
    r1 = 0x1422F844u;
    r0 = *(volatile uint32_t *)((_frame + 884));
    r2 = 0x00000068u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 * r0 + r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 96));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08345684;
L08345422:
    r11 = r6;
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
L08345426:
    { int64_t _d = (int64_t)(r11) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (r8)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08345492;
L0834542a:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08345624;
L08345432:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 28));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0834550a;
L0834543e:
    r11 = 0xDEADBEEFu;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r11;
    r2 = (uint32_t)(uintptr_t)(_frame + 864) + 0x00000030u;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r11;
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r2;
    r1 = (uint32_t)(uintptr_t)(_frame + 864) + 0x00000054u;
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 904)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 904)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 28));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36));
    *(volatile uint32_t *)((_frame + 868)) = (uint32_t)r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 864) + 0x00000028u;
    r5 = r2;
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r3;
    r2 = r8;
    r3 = (uint32_t)(uintptr_t)(_frame + 864) + 0x00000020u;
    r1 = r4;
    r0 = r9;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r5)(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 944));
    { int64_t _d = (int64_t)(r3) - (r11);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r11)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0834547a;
L08345474:
    r2 = *(volatile uint32_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0834549e;
L0834547a:
    r2 = 0x57697265u;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08345688;
L08345482:
    r0 = *(volatile uint32_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x0000000Fu;
    }
    if (fZ) {
        r0 = 0x00000012u;
    }
L0834548c:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08345492:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + (r11 << 3)));
    r11 = r11 + 0x00000001u;
    r6 = r6 + r1;
    goto L08345426;
L0834549e:
    r3 = *(volatile uint32_t *)((_frame + 900));
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08345688;
L083454a6:
    r2 = *(volatile uint32_t *)((_frame + 908));
    { int64_t _d = (int64_t)(r2) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000020u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08345688;
L083454ae:
    r9 = r3 + r2;
    r9 = r9 + r6;
L083454b4:
    r3 = 0x14206DB0u;
    r2 = *(volatile uint32_t *)((_frame + 880));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = r3 + r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 52));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08345524;
L083454c4:
    r1 = *(volatile uint32_t *)((_frame + 896));
    if (r1 == 0) goto L083454dc;
L083454c8:
    r2 = *(volatile uint8_t *)((_frame + 891));
    r3 = 0x0830E3A8u;
    r0 = *(volatile uint8_t *)((_frame + 876));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r2 << 2)));
    r2 = *(volatile uint32_t *)((_frame + 900));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L083454dc:
    r9 = *(volatile uint8_t *)((_frame + 876));
    r10 = 0x0830E3A8u;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L083454e6:
    { int64_t _d = (int64_t)(r7) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r8)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 + 0x00000008u;
    if (!fZ) goto L0834550e;
L083454ee:
    r1 = *(volatile uint32_t *)((_frame + 904));
    if (r1 == 0) goto L08345506;
L083454f2:
    r2 = *(volatile uint8_t *)((_frame + 891));
    r3 = 0x0830E3A8u;
    r0 = *(volatile uint8_t *)((_frame + 876));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r2 << 2)));
    r2 = *(volatile uint32_t *)((_frame + 908));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L08345506:
    r0 = r6 & 0xFFu;
    goto L0834548c;
L0834550a:
    r9 = r6;
    goto L083454b4;
L0834550e:
    r3 = *(volatile uint8_t *)((_frame + 891));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + (r3 << 2)));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -8));
    r2 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + -8)) + 4);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r0 = r9;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L083454e6;
L08345524:
    r3 = 0xE000ED00u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = (r3 >> 0) & 0x000001FFu;
    if (r3 != 0) goto L08345540;
L0834552e:
    r0 = ext_08366278(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08345540;
L08345536:
    r3 = 0; /* mrs basepri_max: modelled 0 */
    if (r3 != 0) goto L08345540;
L0834553c:
    r0 = ext_08366928(r0, r1, r2, r3);
L08345540:
    r0 = (uint32_t)(uintptr_t)(_frame + 864) + 0x0000001Cu;
    r0 = ext_083456a8(r0, r1, r2, r3);
    r1 = r9;
    r0 = r7;
    r0 = ext_08345310(r0, r1, r2, r3);
    if (r0 != 0) goto L0834558a;
L08345550:
    r1 = *(volatile uint32_t *)((_frame + 884));
    r3 = 0x1422F844u;
    r0 = *(volatile uint32_t *)((_frame + 892));
    r2 = 0x00000068u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r2 * r1 + r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 88)) = (uint32_t)r2;
    r0 = ext_083456c4(r0, r1, r2, r3);
    r3 = 0xE000ED00u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = (r3 >> 0) & 0x000001FFu;
    if (r3 != 0) goto L08345580;
L0834556e:
    r0 = ext_08366278(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08345580;
L08345576:
    r3 = 0; /* mrs basepri_max: modelled 0 */
    if (r3 != 0) goto L08345580;
L0834557c:
    r0 = ext_08366898(r0, r1, r2, r3);
L08345580:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10)) = (uint32_t)r3;
    r0 = 0x0000000Du;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0834548c;
L0834558a:
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)((_frame + 892));
    r0 = ext_083456c4(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 896));
    r2 = *(volatile uint32_t *)((_frame + 880));
    if (r1 == 0) goto L083455a2;
L08345598:
    r3 = *(volatile uint32_t *)((_frame + 900));
    r0 = r7;
    r0 = ext_083452ac(r0, r1, r2, r3);
    r2 = r0;
L083455a2:
    r9 = 0x00000000u;
L083455a6:
    { int64_t _d = (int64_t)(r9) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r8)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 + 0x00000008u;
    if (!fZ) goto L08345612;
L083455ae:
    r1 = *(volatile uint32_t *)((_frame + 904));
    if (r1 == 0) goto L083455ba;
L083455b2:
    r3 = *(volatile uint32_t *)((_frame + 908));
    r0 = r7;
    r0 = ext_083452ac(r0, r1, r2, r3);
L083455ba:
    r4 = 0x0830E3A8u;
    r3 = *(volatile uint8_t *)((_frame + 891));
    r5 = *(volatile uint8_t *)((_frame + 876));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r3 << 2)));
    r0 = r5;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36));
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0834548c;
L083455d4:
    r0 = r7;
    r0 = ext_08345354(r0, r1, r2, r3);
    r3 = 0xE000ED00u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = (r3 >> 0) & 0x000001FFu;
    if (r3 != 0) goto L083455f6;
L083455e4:
    r0 = ext_08366278(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083455f6;
L083455ec:
    r3 = 0; /* mrs basepri_max: modelled 0 */
    if (r3 != 0) goto L083455f6;
L083455f2:
    r0 = ext_08366898(r0, r1, r2, r3);
L083455f6:
    r3 = *(volatile uint8_t *)((_frame + 891));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r3 << 2)));
L083455fe:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 40));
    r0 = r5;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0834548c;
L0834560a:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10)) = (uint32_t)r6;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0834548c;
L08345612:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -8));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + -8)) + 4);
    r0 = r7;
    r0 = ext_083452ac(r0, r1, r2, r3);
    r9 = r9 + 0x00000001u;
    r2 = r0;
    goto L083455a6;
L08345624:
    r0 = (uint32_t)(uintptr_t)(_frame + 864) + 0x0000001Cu;
    r0 = ext_083456a8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r11) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000001u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint8_t *)((_frame + 876));
    r7 = 0x0830E3A8u;
    if (!fZ) goto L0834566c;
L08345636:
    r3 = *(volatile uint8_t *)((_frame + 891));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + (r3 << 2)));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4)) + 4);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 48));
    r0 = r5;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L08345648:
    r0 = *(volatile uint32_t *)((_frame + 892));
    r0 = ext_083456c4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 891));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + (r3 << 2)));
    r0 = r5;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36));
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0834548c;
L08345662:
    r3 = *(volatile uint8_t *)((_frame + 891));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + (r3 << 2)));
    goto L083455fe;
L0834566c:
    r1 = 0x06018A45u;
    r2 = 0x081Cu;
    r0 = r1 + 0x0000002Cu;
    r0 = ext_083665f8(r0, r1, r2, r3);
    goto L08345648;
L0834567c:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0834548c;
L08345680:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0834548c;
L08345684:
    r0 = 0x0000000Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0834548c;
L08345688:
    r0 = 0x0000000Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0834548c;
    return r0;
}
