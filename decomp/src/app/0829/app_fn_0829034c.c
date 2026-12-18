/*
 * app_fn_0829034c -- S865 CM4, span 802.
 *
 * Task FA: full-chain PASS at full coverage.
 * std PASS (128 seeded cases, 128 completed); gen 148
 * compared, gen2 96 compared, bespoke 15 compared
 * (CQ 3 + HAND 12 in verify_ej.py: the TBH dispatch
 * table at 0x0829037a read off the image -- byte 17,
 * 49, 7, 37, 8 and 40 cases formed on plain object
 * and message fields: [obj+0x84], [obj+0x2b], the
 * signed [obj+0x40], the [msg+8] low-nibble vs
 * [obj+0x2c] high-nibble compare, ext_0828d860 /
 * ext_0828e9dc / ext_0828e73a return models), zero
 * failures, 45/45 basic blocks covered on the
 * original. Class: coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08277cfc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08279f18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a060(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828d860(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828de10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828e73a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828e830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828e8b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828e92c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828e9dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828f75c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828fafc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828fb28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08290070(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08290f84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829109c(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t app_fn_0829034c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0829034c;
L0829034c:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 43));
    *(volatile uint32_t *)((_frame + 880)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 880)) + 4) = r3;
    r5 = r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r4 = r0;
    r6 = r1;
    r0 = 0x0830F7D5u;
    r1 = 0x060348A1u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000032u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000032u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08290662;
L08290376:
    switch (r3) {
    case 0: goto L082903e0;
    case 1: goto L082903e0;
    case 2: goto L08290662;
    case 3: goto L082903e0;
    case 4: goto L08290548;
    case 5: goto L08290662;
    case 6: goto L082904c6;
    case 7: goto L08290644;
    case 8: goto L08290662;
    case 9: goto L082903e0;
    case 10: goto L082903e0;
    case 11: goto L082903e0;
    case 12: goto L08290662;
    case 13: goto L08290662;
    case 14: goto L08290662;
    case 15: goto L08290662;
    case 16: goto L082903ee;
    case 17: goto L08290662;
    case 18: goto L08290662;
    case 19: goto L08290662;
    case 20: goto L08290662;
    case 21: goto L08290662;
    case 22: goto L08290662;
    case 23: goto L08290662;
    case 24: goto L08290662;
    case 25: goto L08290662;
    case 26: goto L08290662;
    case 27: goto L08290662;
    case 28: goto L08290662;
    case 29: goto L08290662;
    case 30: goto L08290662;
    case 31: goto L08290662;
    case 32: goto L08290662;
    case 33: goto L08290662;
    case 34: goto L08290662;
    case 35: goto L082903e0;
    case 36: goto L082905d4;
    case 37: goto L08290662;
    case 38: goto L0829053e;
    case 39: goto L0829064e;
    case 40: goto L08290662;
    case 41: goto L082903e0;
    case 42: goto L082903e0;
    case 43: goto L08290662;
    case 44: goto L08290610;
    case 45: goto L08290662;
    case 46: goto L08290662;
    case 47: goto L08290662;
    case 48: goto L08290422;
    case 49: goto L08290662;
    case 50: goto L082903e0;
    default: return r0; }
L082903e0:
    r2 = r5;
    r1 = r6;
    r0 = r4;
    r0 = ext_0828fb28(r0, r1, r2, r3);
L082903ea:
    r5 = r0;
    goto L082904be;
L082903ee:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 132));
    if (r1 != 0) goto L0829040a;
L082903f4:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 132)) = (uint32_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 137)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 43)) = (uint8_t)r1;
L08290402:
    r0 = r6;
    r0 = ext_08279f18(r0, r1, r2, r3);
    goto L082903ea;
L0829040a:
    r3 = r4 + 0x00000060u;
    r1 = 0x0603483Fu;
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r0 = 0x0830F7D5u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 43));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08290402;
L08290422:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 43));
    { int64_t _d = (int64_t)(r3) - (0x00000011u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000011u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08290430;
L0829042a:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08290610;
L08290430:
    r2 = 0x00000028u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000020u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = ext_0828d860(r0, r1, r2, r3);
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r4 + 64)));
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x00000002u;
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 137)) = (uint8_t)r8;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 43)) = (uint8_t)r5;
    r9 = r4 + 0x00000044u;
    r6 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000048u;
    if ((fN == fV)) goto L08290472;
L0829045c:
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 916)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r6;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r9;
    r1 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000020u;
L0829046a:
    r0 = r4;
    r0 = ext_0828de10(r0, r1, r2, r3);
    goto L082903ea;
L08290472:
    r2 = 0x00000024u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 880) + 0x0000004Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 142)) = (uint8_t)r5;
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r3;
    r0 = r4;
    r3 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000018u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r5;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r9;
    r0 = ext_0828de10(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = ext_0828e9dc(r0, r1, r2, r3);
    r6 = r0;
    if (r7 != 0) goto L082904be;
L082904a4:
    if (r0 == 0) goto L082904be;
L082904a6:
    r0 = r4;
    r0 = ext_0827a060(r0, r1, r2, r3);
    *(volatile uint8_t *)((_frame + 902)) = (uint8_t)r6;
    *(volatile uint16_t *)((_frame + 900)) = (uint16_t)r0;
    *(volatile uint8_t *)((_frame + 903)) = (uint8_t)r8;
    r0 = *(volatile uint32_t *)((_frame + 900));
    r0 = ext_08277cfc(r0, r1, r2, r3);
L082904be:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L082904c6:
    r3 = 0x14241904u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = ext_0828e73a(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r3 &= ~0x00000080u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r2 = (r3 & 0x0000000Fu);
    { int64_t _d = (int64_t)(r2) - (sh_lsr(r1, 4u));
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (sh_lsr(r1, 4u))) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829052a;
L082904ec:
    if (r0 == 0) goto L0829052a;
L082904ee:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 137));
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829053a;
L082904f6:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 43));
    { int64_t _d = (int64_t)(r2) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000008u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829053a;
L082904fe:
    r2 = 0x00000028u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000048u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000060u;
    r0 = ext_0828e830(r0, r1, r2, r3);
    r3 = 0x2704u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 42)) = (uint16_t)r3;
    r3 = r4 + 0x00000044u;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000020u;
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r5;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
L08290526:
    r1 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000048u;
    goto L0829046a;
L0829052a:
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829052c:
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r1 = 0x00000007u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000048u;
L08290532:
    r0 = r4;
    r0 = ext_0828f75c(r0, r1, r2, r3);
    goto L082903ea;
L0829053a:
    r2 = 0x00000031u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829052c;
L0829053e:
    r1 = r5;
    r0 = r4;
    r0 = ext_0828e92c(r0, r1, r2, r3);
    goto L082903ea;
L08290548:
    r3 = 0x14241904u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = ext_0828e73a(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r3 &= ~0x00000080u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r3 = (r3 & 0x0000000Fu);
    { int64_t _d = (int64_t)(r3) - (sh_lsr(r2, 4u));
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (sh_lsr(r2, 4u))) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    if (!fZ) goto L082905a6;
L08290570:
    if (r0 == 0) goto L082905a6;
L08290572:
    r1 = r5 + 0x0000000Cu;
    r0 = r1;
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r1;
    r0 = ext_08290f84(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 892));
    r6 = r0;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = ext_0829109c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r6 = r0;
    }
L08290590:
    r1 = 0x060347E3u;
    r0 = 0x0830F7D5u;
    r3 = r6;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    if (r6 == 0) goto L082905aa;
L0829059e:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r6;
    r1 = 0x00000005u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08290532;
L082905a6:
    r6 = 0x00000012u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08290590;
L082905aa:
    r1 = r6;
    r2 = 0x00000028u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000048u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x2503u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 42)) = (uint16_t)r3;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r3;
    r1 = r5 + 0x0000000Cu;
    r3 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000020u;
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x14241914u;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
    goto L08290526;
L082905d4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 43));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08290610;
L082905dc:
    r2 = 0x00000024u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 880) + 0x0000004Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 43)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    if (r3 == 0) goto L08290614;
L082905f2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r1 = 0x06034796u;
    r0 = 0x0830F7D5u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r3 = 0x03FFFFF1u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
L08290602:
    r3 = 0x00000015u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 880) + 0x00000048u;
    r0 = r4;
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r3;
    r0 = ext_0828de10(r0, r1, r2, r3);
L08290610:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082904be;
L08290614:
    r1 = 0x14241914u;
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000044u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    goto L08290602;
L08290644:
    r1 = r5;
    r0 = r4;
    r0 = ext_08290070(r0, r1, r2, r3);
    goto L082903ea;
L0829064e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 43));
    _res = (r3 & 0x000000F7u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08290610;
L08290658:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r0 = r4;
    r0 = ext_0828e8b0(r0, r1, r2, r3);
    goto L082903ea;
L08290662:
    r2 = r5 + 0x00000008u;
    r0 = r4;
    r0 = ext_0828fafc(r0, r1, r2, r3);
    goto L082903ea;
    return r0;
}
