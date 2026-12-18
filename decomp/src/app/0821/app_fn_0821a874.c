/*
 * app_fn_0821a874 -- S865 CM4, span 650.
 *
 * Task FA2: full-chain PASS, converted under the
 * maintainer's 2026-12-18 dead-arm gate: all reachable
 * blocks covered (57/58) + zero failures across std
 * PASS (128 seeded cases, 128 completed), gen 148,
 * gen2 96 and bespoke 22 compared (HAND 22 in
 * verify_ej.py), and the 1 uncovered block proven
 * unreachable by a recorded invariant:
 *   0x0821aa24 -- the "mov ip, r2" arm of the
 *   sub-entry scan, reached only when r1 != 0 at
 *   0x0821aa20. r1 there is the matched record's
 *   +0x11 byte, loaded at 0x0821a914 from the record
 *   table at 0x08310f38 and never rewritten before
 *   0x0821aa20; every one of the table's 12 records
 *   (0x14 bytes each, flash-resident and immutable)
 *   has byte +0x11 == 0x00, so the cmp at
 *   0x0821aa20 always takes the beq to 0x0821a92a
 *   and 0x0821aa24 can never execute. The arm is
 *   reproduced below as unreachable C, per the gate.
 * The HAND cases model ext_0821a1f0 to the scratch
 * object, form the [[obj+8]] descriptor and the
 * sub-entry masks in scratch, and steer the table
 * matches (records 0/1), the build arms, the
 * exhausted-table TBB dispatch (entry r0 -
 * 0xf8120006, cases 0..23) and the low-bit region.
 * Class: coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c974(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c97c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e486(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e492(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e51c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e520(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821a1f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821a2d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821a7d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821a7f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821a850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t app_fn_0821a874(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821a874;
L0821a874:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = (r0 >> 16) & 0x0000000Fu;
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = sh_lsl(r7, r3);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = r1;
    r6 = r0;
    r0 = ext_0821a1f0(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_0820e51c(r0, r1, r2, r3);
    _res = (r7 & 0x0000000Cu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821aadc;
L0821a898:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    if (r0 != 0) goto L0821a8a8;
L0821a89c:
    r2 = r5;
    r1 = r6;
    r0 = r4;
    r0 = ext_0821a850(r0, r1, r2, r3);
    goto L0821aad8;
L0821a8a8:
    r3 = 0x08310F38u;
    r10 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r2;
    r7 = r2;
    lr_ = r3;
    r8 = r4 + 0x000000CCu;
L0821a8ba:
    r2 = *(volatile uint32_t *)((_frame + 948));
    { int64_t _d = (int64_t)(r2) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Cu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821a908;
L0821a8c0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821aad2;
L0821a8c8:
    r0 = ext_081fdb00(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821aaf2;
L0821a8d2:
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821aa82;
L0821a8e2:
    r3 = 0x07EDFFFAu;
    r3 = r3 + r6;
    { int64_t _d = (int64_t)(r3) - (0x00000017u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000017u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0821aa7e;
L0821a8ec:
    switch (r3) {
    case 0: goto L0821aa68;
    case 1: goto L0821aa68;
    case 2: goto L0821aa7e;
    case 3: goto L0821aa7e;
    case 4: goto L0821aa48;
    case 5: goto L0821aa7e;
    case 6: goto L0821aa48;
    case 7: goto L0821aa7e;
    case 8: goto L0821aa7e;
    case 9: goto L0821aa7e;
    case 10: goto L0821aa48;
    case 11: goto L0821aa6c;
    case 12: goto L0821aa74;
    case 13: goto L0821aa48;
    case 14: goto L0821aa7e;
    case 15: goto L0821aa7e;
    case 16: goto L0821aa7e;
    case 17: goto L0821aa7e;
    case 18: goto L0821aa7e;
    case 19: goto L0821aa7e;
    case 20: goto L0821aa48;
    case 21: goto L0821aa48;
    case 22: goto L0821aa48;
    case 23: goto L0821aa70;
    default: return r0; }
L0821a908:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821a92a;
L0821a90e:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r10)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821a92a;
L0821a914:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 17));
    r9 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r1 = r2;
    r12 = 0x00000000u;
    r2 = r4 + 0x0000000Cu;
L0821a924:
    { int64_t _d = (int64_t)(r8) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r2)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821aa10;
L0821a928:
    r7 = r12;
L0821a92a:
    { uint64_t _s = (uint64_t)(r3) + (0x00000014u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000014u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821aa40;
L0821a932:
    r3 = *(volatile uint32_t *)((_frame + 948));
    r1 = 0x0607DC87u;
    r0 = 0x08339484u;
    r6 = 0x00000014u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r6 * r3 + lr_;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r8 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) + 4);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r8;
    r3 = r9;
    r0 = ext_08309260(r0, r1, r2, r3);
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821a9d4;
L0821a954:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821a962;
L0821a95c:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821a9d4;
L0821a962:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    *(volatile uint32_t *)((_frame + 952)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r1;
    *(volatile uint32_t *)((_frame + 959)) = (uint32_t)r1;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = ext_081fdb00(r0, r1, r2, r3);
    r3 = 0x0B01u;
    r2 = r0 - 0x00000040u;
    *(volatile uint16_t *)((_frame + 952)) = (uint16_t)r3;
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r3) + (r2) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)((_frame + 954)) = (uint8_t)r3;
    r1 = r7;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 955)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 1;
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r3;
    r6 = r0;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000015u;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r3 = 0x0000003Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000010u;
    *(volatile uint8_t *)((_frame + 964)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r6) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000040u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0000000Bu;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r10;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    if (!fZ) goto L0821aa2a;
L0821a9c2:
    r0 = ext_0820c97c(r0, r1, r2, r3);
L0821a9c6:
    r3 = r0;
    r1 = 0x0607DCEAu;
    r0 = 0x08339484u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0821a9d4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821aa30;
L0821a9dc:
    r2 = r5;
    r1 = r9;
    r0 = r4;
    r0 = ext_0821a7f8(r0, r1, r2, r3);
L0821a9e6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821aa38;
L0821a9ec:
    r2 = r5;
    r1 = r8;
    r0 = r4;
    r0 = ext_0821a7f8(r0, r1, r2, r3);
L0821a9f6:
    r5 = r0;
    if (r6 == 0) goto L0821aa04;
L0821a9fa:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = r4;
    r0 = ext_0821a2d0(r0, r1, r2, r3);
L0821aa04:
    r0 = ext_0820e520(r0, r1, r2, r3);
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
L0821aa10:
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r2;
    if (fZ) goto L0821aa26;
L0821aa16:
    r11 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    _res = (r9 & r11);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821aa26;
L0821aa20:
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821a92a;
    /* UNREACHABLE ARM -- block 0x0821aa24: r1 is the matched record's +0x11 byte, 0x00 in all 12 records of the flash table at 0x08310f38, so the guard at 0x0821aa20 always branches away (see header invariant). */
L0821aa24:
    r12 = r2;
L0821aa26:
    { uint64_t _s = (uint64_t)(r2) + (0x00000020u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000020u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L0821a924;
L0821aa2a:
    r0 = ext_0820c974(r0, r1, r2, r3);
    goto L0821a9c6;
L0821aa30:
    r0 = r9;
    r0 = ext_0821a7d0(r0, r1, r2, r3);
    goto L0821a9e6;
L0821aa38:
    r0 = r8;
    r0 = ext_0821a7d0(r0, r1, r2, r3);
    goto L0821a9f6;
L0821aa40:
    r2 = *(volatile uint32_t *)((_frame + 948));
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r2;
    goto L0821a8ba;
L0821aa48:
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0821aa4a:
    r1 = 0x0607DD2Du;
    r0 = 0x08339484u;
    r3 = r7;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L0821aa56:
    r0 = r7 + 0x00000010u;
    r0 = r0 & 0xFFFFu;
    r0 = ext_0820e492(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0821aa86;
L0821aa64:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821aa04;
L0821aa68:
    r7 = 0x00000006u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821aa4a;
L0821aa6c:
    r7 = 0x00000007u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821aa4a;
L0821aa70:
    r7 = 0x0000000Cu;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821aa4a;
L0821aa74:
    r0 = r5;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r7 = r0;
    goto L0821aa4a;
L0821aa7e:
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821aa4a;
L0821aa82:
    r7 = r5;
    goto L0821aa56;
L0821aa86:
    r3 = 0x1003u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0)) = (uint16_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = r6;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4)) + 4) = r7;
    r2 = r7;
    r1 = r5;
    { uint64_t _s = (uint64_t)(r0) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r3 = 0x0000003Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 964)) = (uint8_t)r3;
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r0 = ext_081fdb00(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821aace;
L0821aab2:
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    r0 = ext_0820c974(r0, r1, r2, r3);
    r5 = r0;
L0821aaba:
    r0 = r4;
    r0 = ext_0820e486(r0, r1, r2, r3);
    r1 = 0x0607DD70u;
    r0 = 0x08339484u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0821aa64;
L0821aace:
    r5 = 0x03FFFFF1u;
    goto L0821aaba;
L0821aad2:
    r0 = r6;
    r0 = ext_0821a7d0(r0, r1, r2, r3);
L0821aad8:
    r5 = r0;
    goto L0821aa04;
L0821aadc:
    _res = (r7 & 0x00000030u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821a89c;
L0821aae4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821a89c;
L0821aaec:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821aad2;
L0821aaf2:
    r2 = r5;
    r1 = r6;
    r0 = r4;
    r0 = ext_0821a7f8(r0, r1, r2, r3);
    goto L0821aad8;
    return r0;
}
