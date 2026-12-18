/*
 * app_fn_08200390 -- S865 CM4, span 772.
 *
 * Task FA: full-chain PASS at full coverage.
 * std PASS (33 seeded cases, 20 completed; the rest
 * do not complete on either side); gen 0 compared (no
 * generic case completes), gen2 27 compared, bespoke
 * 12 compared (CQ 1 + HAND 11 in verify_ej.py), zero
 * failures, 74/74 basic blocks covered on the
 * original. The global pointer at 0x14231f50 and the
 * counter pointer at 0x14231f4c are poked to scratch
 * so the context and object fields are
 * case-controlled; the scan loop table callbacks
 * are formed as the FB indirect-call target (record
 * registered in verify_dz.INDIRECT_CALL) with
 * returns declared under indirect_call. Class:
 * coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081febb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fec5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fecdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fff24(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082011d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f4a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822002c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275060(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827601c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_08200390(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08200390;
L08200390:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x14231F50u;
    r1 = 0x0606090Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    if (r2 != 0) goto L082003b4;
L082003a6:
    r1 = 0x06060948u;
    r0 = 0x08338C50u;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_08309260(r0, r1, r2, r3);
L082003b4:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0822002c(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r0;
    r0 = ext_08221b84(r0, r1, r2, r3);
    r9 = r0;
    if (r7 != 0) goto L082003da;
L082003c4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
L082003c8:
    if (r4 != 0) goto L082003ce;
L082003ca:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
L082003ce:
    r11 = 0x88040005u;
L082003d2:
    if (r4 != 0) goto L082003de;
L082003d4:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082003da:
    r4 = r7;
    goto L082003c8;
L082003de:
    r0 = r4;
    r0 = ext_081febb0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r5 = sh_lsl(r3, 0x0000001Cu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = (r3 & ~0x00000006u);
    }
    if (fN) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint8_t)r3;
    }
    if (fN) {
        r3 = 0x00000000u;
    }
    if (fN) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint32_t)r3;
    }
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = sh_lsl(r3, 0x0000001Du);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08200438;
L08200400:
    r3 = *(volatile uint32_t *)((_frame + 976));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08200438;
L0820040a:
    r0 = r4 + 0x0000000Cu;
    r0 = ext_081fecdc(r0, r1, r2, r3);
    if (r0 != 0) goto L08200420;
L08200414:
    r3 = 0x14207045u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L08200438;
L0820041a:
    _res = (r9 & 0x00000030u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200438;
L08200420:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = r9 - 0x00000040u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    { int64_t _d = (int64_t)(0x00000000u) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r1)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r3) + (r1) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r3) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L082004c0;
L08200432:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082004c0;
L08200438:
    r10 = 0x00000000u;
L0820043c:
    r8 = 0x00000000u;
    r1 = r4 + 0x0000000Cu;
L08200444:
    { int64_t _d = (int64_t)(r8) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000020u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082004c6;
L0820044a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    r1 = 0x06060989u;
    r0 = 0x08338C50u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08200608;
L0820045e:
    r0 = ext_0821e998(r0, r1, r2, r3);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = r0;
    if (r5 != 0) goto L0820046c;
L08200468:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
L0820046c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r2 = sh_lsl(r3, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0820064a;
L08200476:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 28)) + 4);
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820064a;
L08200488:
    r2 = 0x14231F4Cu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    { uint64_t _s = (uint64_t)(r2) + (0x000000ACu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x000000ACu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
L08200492:
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08200584;
L08200496:
    r10 = 0x00000000u;
L0820049a:
    r8 = r4 + 0x0000000Cu;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 != 0) goto L082004b0;
L082004a8:
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820064a;
L082004b0:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r0 = ext_0827601c(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820059a;
L082004bc:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820064a;
L082004c0:
    r10 = 0x00000001u;
    goto L0820043c;
L082004c6:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r8 + 0x00000004u;
    r5 = r3 << (r8 & 0xFFu);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r2 << 2)));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r0 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 44)) + 4);
    r12 = (r2 | r0);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820044a;
L082004e0:
    if (r3 != 0) goto L082004f4;
L082004e2:
    r2 = (r2 & ~r5);
    r5 = (r0 & ~r5);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint32_t)r5;
L082004ee:
    r8 = r8 + 0x00000001u;
    goto L08200444;
L082004f4:
    _res = (r5 & r0);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200536;
L082004f8:
    { int64_t _d = (int64_t)(r5) - (0x00000100u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000100u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200508;
L082004fe:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r2 = (r2 | r0);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 & ~0x00000100u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082004ee;
L08200508:
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r1;
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082004ee;
L08200514:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r3 = (r3 & ~r5);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r3 = (r3 | r0);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _res = (r3 & r5);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = ~r5;
    if (fZ) goto L082004ee;
L0820052a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r2 = (r2 & r0);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = (r5 | r3);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r2;
    goto L082004ee;
L08200536:
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082004ee;
L0820053c:
    _res = (r2 & r5);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082004ee;
L08200540:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    _res = (r5 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082004ee;
L08200546:
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r1;
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 980));
    if (r0 != 0) goto L08200574;
L08200550:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r2 = (r2 & ~r5);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    _res = (r5 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    }
    r0 = ~r5;
    r3 = (r3 & r0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r5 = (r5 | r2);
    }
    if (fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r5;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r3;
    goto L082004ee;
L08200574:
    r3 = 0x03FFFFF5u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    }
    if (fZ) {
        r5 = (r3 & ~r5);
    }
    if (fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint32_t)r5;
    }
    goto L082004ee;
L08200584:
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 18));
    _res = (r12 & 0x000000FDu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200594;
L0820058e:
    { int64_t _d = (int64_t)(r4) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r2)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r2;
    if (!fZ) goto L0820049a;
L08200594:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x00000034u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000034u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L08200492;
L0820059a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082005be;
L082005a0:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0822002c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082005be;
L082005aa:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
L082005b0:
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082005ca;
L082005b6:
    r1 = r5 & 0xFFu;
    r0 = r8;
    r0 = ext_0821f4a4(r0, r1, r2, r3);
L082005be:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18)) = (uint8_t)r0;
    r1 = r4;
    r0 = ext_081fec5c(r0, r1, r2, r3);
    goto L082004bc;
L082005ca:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082005de;
L082005d2:
    r0 = r10 + 0x0000000Cu;
    r0 = ext_081fecdc(r0, r1, r2, r3);
    if (r0 != 0) goto L082005de;
L082005dc:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
L082005de:
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 4));
    goto L082005b0;
L08200608:
    if (!fZ) goto L08200666;
L0820060a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r3 = (r3 & ~r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082004bc;
L08200614:
    r8 = r4 + 0x0000000Cu;
    r0 = r8;
    r0 = ext_08275060(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082004bc;
L08200626:
    r3 = r0;
    r2 = 0x081FEB9Du;
    r1 = 0xEA60u;
    r0 = r11;
    r0 = ext_082011d4(r0, r1, r2, r3);
    r1 = r8;
    r0 = 0x14231F45u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18)) = (uint8_t)r3;
    r1 = r4;
    r0 = r5;
    r0 = ext_081fec5c(r0, r1, r2, r3);
L0820064a:
    r0 = 0x08338C50u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    r1 = 0x060609D5u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081febb0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082003d4;
L08200662:
    r4 = r5;
    goto L082003d2;
L08200666:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082004bc;
L0820066c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    if (r3 == 0) goto L08200676;
L08200670:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18)) = (uint8_t)r3;
    goto L082004bc;
L08200676:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r3 = sh_lsl(r3, 0x0000001Du);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082004bc;
L08200680:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082004bc;
L08200688:
    r1 = 0x00000016u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_081fff24(r0, r1, r2, r3);
    goto L0820064a;
    return r0;
}
