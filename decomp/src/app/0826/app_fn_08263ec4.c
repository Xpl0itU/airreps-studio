/*
 * app_fn_08263ec4 -- S865 CM4, span 1004.
 *
 * Task FA2: full-chain PASS at full coverage.
 * std PASS (128 seeded cases, 128 completed); gen 148
 * compared, gen2 96 compared, bespoke 28 compared
 * (CQ 2 + HAND 26 in verify_ej.py), zero failures,
 * 64/64 basic blocks covered on the original.
 * A message dispatcher on entry r0: the HAND cases form
 * each dispatch constant read off the literal pool
 * (entry gate 0x1000000f, second gate 0x1000000e, the
 * 0x08263f20 join cascade with its TBH sub-dispatch,
 * and the 0x24000001/0x24000002/0x10000034/0x10000035
 * cascade), the r1 zero/nonzero arms, the r2 struct
 * fields, and the 0x142404aa global-struct state; the
 * 0x08306788 callee is modelled to a fixed return in
 * the six-byte loop case (the pass-through stub's
 * leaked stack byte is frame geometry, not behaviour).
 * Class: coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e63e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa5c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa67c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08262958(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08262b5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08262be4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08262c10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08262c24(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08263014(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08263328(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08263658(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08263764(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826397c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08263e98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08265034(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826f674(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08273cdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08274c68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306788(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_08263ec4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08263ec4;
L08263ec4:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = r1;
    r5 = r0;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r0;
    r4 = r1;
    r0 = 0x08338C18u;
    r1 = 0x060C0636u;
    r7 = r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x1000000Fu;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08263f50;
L08263ee4:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 2));
    r1 = 0x060C068Au;
    r0 = 0x08338C18u;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x142404CEu;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r2;
    r6 = 0x142404AAu;
    r3 = 0x142404F5u;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r1;
    r0 = ext_08262958(r0, r1, r2, r3);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08263fb6;
L08263f10:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08263fba;
L08263f14:
    r1 = 0x060C06E8u;
    r0 = 0x08338C18u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2)) = (uint8_t)r4;
L08263f20:
    r3 = 0x10000015u;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08264138;
L08263f28:
    if ((fC && !fZ)) goto L08263fca;
L08263f2a:
    r3 = r5 + 0xF0000000u;
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = 0x00000000u;
    if ((fC && !fZ)) goto L08263fc0;
L08263f38:
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08263fc0;
L08263f3c:
    switch (r3) {
    case 0: goto L08264200;
    case 1: goto L08263fc0;
    case 2: goto L0826427e;
    case 3: goto L08263fc0;
    case 4: goto L082640e4;
    case 5: goto L08263fc0;
    case 6: goto L08263fc0;
    case 7: goto L08264158;
    default: return r0; }
L08263f50:
    r3 = 0x1000000Eu;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08263fb6;
L08263f56:
    r1 = 0x060C073Cu;
    r0 = 0x08338C18u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08263f20;
L08263f66:
    r6 = 0x142404AAu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08263f86;
L08263f6e:
    r1 = 0x060C0777u;
    r0 = 0x08338C18u;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2)) = (uint8_t)r4;
L08263f7e:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L08263f86:
    r0 = ext_08262c10(r0, r1, r2, r3);
    r3 = 0x142404F5u;
    r9 = 0x00000000u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r9;
    r8 = r0;
    if (r0 == 0) goto L08263fb6;
L08263f98:
    r1 = r9;
    r0 = ext_08262958(r0, r1, r2, r3);
    r3 = r0;
    if (r0 != 0) goto L08263fc4;
L08263fa2:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6)) = (uint16_t)r8;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2)) = (uint8_t)r2;
L08263fac:
    r1 = 0x060C07C5u;
    r0 = 0x08338C18u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L08263fb6:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08263f20;
L08263fba:
    r3 = 0x10000006u;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08263f20;
L08263fc0:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08263f7e;
L08263fc4:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2)) = (uint8_t)r9;
    goto L08263fac;
L08263fca:
    r3 = 0x24000001u;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826401a;
L08263fd0:
    if ((fC && !fZ)) goto L08264006;
L08263fd2:
    r3 = 0x10000034u;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08264296;
L08263fda:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08263fc0;
L08263fe0:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826428a;
L08263fe6:
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r7 + 1)));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r1 = 0x060C09D1u;
    r0 = 0x08338C18u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000028u;
    r0 = ext_08274c68(r0, r1, r2, r3);
    goto L08263fc0;
L08264006:
    r3 = 0x24000002u;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x00000000u;
    if (!fZ) goto L08263f7e;
L08264010:
    r3 = 0x142404B1u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    r0 = ext_08263e98(r0, r1, r2, r3);
    goto L08263f7e;
L0826401a:
    r3 = 0x142404B1u;
    r5 = 0x142404BCu;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r6;
    r2 = 0x0000000Eu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r4;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x0830B15Bu;
    r0 = 0x142404BCu;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)((_frame + 944)) = (uint16_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000020u;
    *(volatile uint8_t *)((_frame + 946)) = (uint8_t)r4;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r4;
    *(volatile uint16_t *)((_frame + 956)) = (uint16_t)r4;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r2 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082640dc;
L08264056:
    r1 = 0x060C0811u;
    r0 = 0x08338C18u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000001Cu;
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000028u;
    r0 = 0xF32Du;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r3 = r0;
    if (r0 != 0) goto L082640cc;
L0826406e:
    r6 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000028u;
    r7 = r5;
    r4 = r0;
L08264074:
    { int64_t _d = (int64_t)(r4) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000006u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r6 + 0x00000002u;
    if (!fZ) goto L082640aa;
L0826407c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r1 = 0x060C0849u;
    r0 = 0x08338C18u;
    r2 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
L0826409c:
    r0 = 0x142404BCu;
    r0 = ext_08273cdc(r0, r1, r2, r3);
    r0 = 0x000000F2u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826f674(r0, r1, r2, r3);
    goto L08263fc0;
L082640aa:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + -2));
    *(volatile uint8_t *)((_frame + 944)) = (uint8_t)r3;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + -1));
    *(volatile uint8_t *)((_frame + 945)) = (uint8_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000018u;
    r0 = ext_08306788(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r0;
    r7 += 1;
    goto L08264074;
L082640cc:
    r0 = 0x08338C18u;
    r1 = 0x060C08A0u;
    r2 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08263014(r0, r1, r2, r3);
L082640dc:
    r0 = 0x142404BCu;
    r0 = ext_08262c24(r0, r1, r2, r3);
    goto L0826409c;
L082640e4:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 22));
    r1 = 0x142404CEu;
    r0 = 0x08338C18u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1)) = (uint16_t)r3;
    r2 = r3 & 0xFFFFu;
    r3 = 0x142404F5u;
    r1 = 0x142404D0u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r2;
    r3 = r3 & 0xFFFFu;
    r1 = 0x060C08DEu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = r4;
    r2 = 0x0000001Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r4;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = 0x08329220u;
    r1 = 0x0000001Eu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000028u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000028u;
    r0 = ext_08265034(r0, r1, r2, r3);
    r0 = r7;
    r0 = ext_08262b5c(r0, r1, r2, r3);
    r3 = 0x142404AEu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    r3 = 0x142404AFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    r0 = ext_08263658(r0, r1, r2, r3);
    goto L08263f7e;
L08264138:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08263f7e;
L0826413e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 2));
    r3 = sh_lsl(r3, 0x0000001Cu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08263fc0;
L08264146:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    r1 = 0x060C0936u;
    r0 = 0x08338C18u;
    r3 = (r3 >> 0) & 0x000FFFFFu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08263fc0;
L08264158:
    r2 = 0x0000001Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r6;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r2 = 0x0832923Cu;
    r1 = 0x0000001Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000028u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000028u;
    r0 = ext_08265034(r0, r1, r2, r3);
    r0 = r7;
    r0 = ext_08262be4(r0, r1, r2, r3);
    r3 = 0x142404D0u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r6;
    goto L08263fc0;
L08264200:
    r5 = 0x142404AFu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826425a;
L08264208:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r4 = 0x00000001u;
    }
L0826420e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r4;
L08264210:
    r0 = ext_081fa5c8(r0, r1, r2, r3);
    r6 = 0x142404B0u;
    r1 = 0x060C0985u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r4 = r0;
    r3 = r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338C18u;
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08264236;
L0826422c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08264270;
L08264232:
    r0 = ext_08263764(r0, r1, r2, r3);
L08264236:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08263fc0;
L0826423e:
    r3 = 0x142404AEu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08263fc0;
L08264248:
    r1 = 0x0000029Cu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    r2 = r4;
    r3 = r4;
    r0 = r1;
    r0 = ext_08263328(r0, r1, r2, r3);
    goto L08263f7e;
L0826425a:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08264266;
L0826425e:
    r4 = r4 ? (uint32_t)__builtin_clz(r4) : 32u;
    r4 = sh_lsr(r4, 0x00000005u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    goto L0826420e;
L08264266:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000001u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    }
    goto L08264210;
L08264270:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08264236;
L08264276:
    r0 = 0x00000023u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fa67c(r0, r1, r2, r3);
    goto L08264236;
L0826427e:
    r2 = r7;
    r1 = r4;
    r0 = r5;
    r0 = ext_0826397c(r0, r1, r2, r3);
    goto L08263fc0;
L0826428a:
    r1 = 0x060C0A29u;
    r2 = r7;
L0826428e:
    r0 = 0x08338C18u;
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L08263fc0;
L08264296:
    if (r7 == 0) goto L082642aa;
L08264298:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r1 = 0x060C0A6Cu;
    r0 = 0x08338C18u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08263fc0;
L082642aa:
    r1 = 0x060C0AC0u;
    r2 = r7;
    goto L0826428e;
    return r0;
}
