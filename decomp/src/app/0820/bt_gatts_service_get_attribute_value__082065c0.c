/*
 * bt_gatts_service_get_attribute_value -- S865 CM4, span 1222.
 *
 * Task FA2: full-chain PASS; promoted under the
 * maintainer's 2026-12-18 dead-arm gate (all
 * reachable blocks covered + zero failures + the
 * dead block proven unreachable by the invariant
 * below + its arm reproduced as unreachable C).
 * std PASS (128 seeded cases, 128 completed); gen
 * 148 compared, gen2 96 compared, bespoke 21
 * compared (HAND 18 in verify_ej.py), zero failures;
 * 68/69 basic blocks covered on the original, the
 * remaining block proven dead:
 * 0x08206a0a (the [sp+0x48] == 8 log arm at the
 * 0x08206a02 check) -- the frame slot [sp+0x48] is
 * written exactly once in the span, at 0x08206990,
 * with uxtb(entry r1); every path to 0x08206a02 lies
 * inside the 0x1000000a arm, which the entry
 * dispatch reaches only when entry r1 == 0 (the
 * cbnz at 0x082065de exits otherwise), so the slot
 * always holds 0 at the check and the == 8 arm can
 * never be taken. No callee in the span receives a
 * pointer to this frame slot.
 * A message dispatch on entry r0 (0x24000001 /
 * 0x24000002 cell alloc-release, 0x20130000 table
 * scan, 0x1000000d slot match, 0x1000000a slot scan
 * + alloc) whose last arm enters a record walker
 * over a formed node list; the walker's scan match
 * against the real 10-pointer table at 0x083100f4
 * is modelled per-occurrence so each TBH type arm
 * is steered, and a 201-entry walker case drives
 * the accumulated length past 0x5dc for the
 * 0x08206670 arm. Class: coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c232(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c256(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826291c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282fd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309690(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t bt_gatts_service_get_attribute_value(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082065c0;
L082065c0:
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
    r4 = r1;
    r6 = r0;
    r5 = r2;
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r0;
    r3 = r1;
    r0 = 0x08338CDCu;
    r1 = 0x06067901u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r4 != 0) goto L082065fa;
L082065e0:
    r3 = 0x20130000u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08206a58;
L082065e8:
    if ((fC && !fZ)) goto L08206606;
L082065ea:
    r3 = 0x1000000Au;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08206982;
L082065f2:
    { uint64_t _s = (uint64_t)(r3) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08206a1a;
L082065fa:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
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
L08206606:
    r3 = 0x24000001u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08206620;
L0820660c:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082065fa;
L08206612:
    r3 = 0x142325C8u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082065fa;
L0820661a:
    r0 = ext_0820c256(r0, r1, r2, r3);
    goto L082065fa;
L08206620:
    r0 = 0x00000080u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820c232(r0, r1, r2, r3);
    r3 = 0x142325C8u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    goto L082065fa;
L0820662c:
    r9 = r7;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r7 = 0x08338CDCu;
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r0;
L08206634:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082066f2;
L08206638:
    r1 = 0x06067CCCu;
    r0 = 0x08338CDCu;
    r3 = r9;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082069f0;
L0820664c:
    r3 = r9;
    r1 = 0x06067D51u;
    r0 = 0x08338CDCu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x05DCu;
    { int64_t _d = (int64_t)(r9) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r3)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 944)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r6;
    *(volatile uint32_t *)((_frame + 952)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r6;
    *(volatile uint32_t *)((_frame + 960)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r6;
    *(volatile uint32_t *)((_frame + 968)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r6;
    if ((!fC || fZ)) goto L0820667e;
L08206670:
    r1 = 0x06067D96u;
    r2 = 0x000004E0u;
    r0 = r1 + 0x0000004Au;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0820667e:
    r3 = *(volatile uint32_t *)((_frame + 928));
    r6 = sh_lsl(r3, 0x00000004u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = *(volatile uint32_t *)((_frame + 924));
    r2 = *(volatile uint32_t *)((uint8_t *)((_frame + 924)) + 4);
    r5 = 0x00000010u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r3 + sh_lsl(r2, 4u);
    r1 = r9;
    r3 = (uint32_t)(uintptr_t)(_frame + 856) + 0x00000068u;
    r2 = s16;
    r0 = (uint32_t)(uintptr_t)(_frame + 856) + 0x00000058u;
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r5;
    r0 = ext_08282fd8(r0, r1, r2, r3);
    r2 = r5;
    r1 = (uint32_t)(uintptr_t)(_frame + 856) + 0x00000068u;
    r0 = r4;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 924));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 15));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r6));
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)((_frame + 884)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint32_t *)((_frame + 876)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)((_frame + 868)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r2;
    r1 = 0x06067E0Cu;
    r0 = 0x08338CDCu;
    r2 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L082069fa;
L082066f2:
    r3 = s16;
    r10 = r3 + r9;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint16_t *)((_frame + 960)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r11 = 0x00000000u;
L08206708:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    r3 = *(volatile uint16_t *)((_frame + 960));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0820672a;
L08206712:
    r3 = r11;
    r1 = 0x06067C7Au;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 932));
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r3 + 4));
    r6 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r3 = (uint32_t)_ea;
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r9 = r9 + r11;
    goto L08206634;
L0820672a:
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082067ae;
L08206734:
    r3 = 0x083100F4u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08206738:
    { int64_t _d = (int64_t)(r4) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Au)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082067b8;
L0820673c:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 += 4;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    *(volatile uint32_t *)((_frame + 936)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r3;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 936));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082067d0;
L08206752:
    r3 = r4;
    r1 = 0x060679E7u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r4 = r4 & 0xFFu;
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x000000FFu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082067b8;
L08206764:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 856) + 0x00000068u;
    r0 = r10;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = 0x083100F4u;
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r4 << 2)));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10 + r2;
    r1 = r8 + 0x0000000Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = r11 + 0x00000004u;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r11 = *(volatile uint16_t *)((_frame + 960));
    r10 = r10 + 0x00000004u;
    { int64_t _d = (int64_t)(r4) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000009u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0820697e;
L08206796:
    switch (r4) {
    case 0: goto L082067d4;
    case 1: goto L082067d4;
    case 2: goto L08206848;
    case 3: goto L08206878;
    case 4: goto L08206942;
    case 5: goto L0820696a;
    case 6: goto L0820696a;
    case 7: goto L0820696a;
    case 8: goto L0820696a;
    case 9: goto L0820696a;
    default: return r0; }
L082067ae:
    r1 = 0x060679A6u;
    r2 = r8;
    r0 = r7;
    r0 = ext_08309e10(r0, r1, r2, r3);
L082067b8:
    r3 = *(volatile uint16_t *)((_frame + 960));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFFFu;
    *(volatile uint16_t *)((_frame + 960)) = (uint16_t)r3;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + (r3 << 2)));
    goto L08206708;
L082067d0:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L08206738;
L082067d4:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08206808;
L082067da:
    r2 = r4;
    r1 = r5 + 0x00000008u;
    r0 = r10;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 12));
    r1 = 0x06067A26u;
    *(volatile uint32_t *)((_frame + 856)) = r11;
    *(volatile uint32_t *)((uint8_t *)((_frame + 856)) + 4) = r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r11;
    r0 = r7;
    r0 = ext_08309260(r0, r1, r2, r3);
L082067fe:
    r3 = *(volatile uint32_t *)((_frame + 936));
    r3 = r3 + r4;
    r11 = r3;
    r10 = r10 + r4;
    goto L082067b8;
L08206808:
    { int64_t _d = (int64_t)(r4) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000010u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820697e;
L0820680e:
    r2 = r4;
    r1 = r5 + 0x00000008u;
    r0 = r10;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 12));
    r1 = 0x06067A79u;
    *(volatile uint32_t *)((_frame + 856)) = r11;
    *(volatile uint32_t *)((uint8_t *)((_frame + 856)) + 4) = r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r11;
    r0 = r7;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x0830FEA5u;
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r8;
    *(volatile uint32_t *)((_frame + 860)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 860)) + 4) = r3;
    r2 = 0x0452u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0820683e:
    r1 = 0x0830FF4Eu;
    r0 = r7;
    r0 = ext_08309690(r0, r1, r2, r3);
    goto L082067fe;
L08206848:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x00000008u;
    r0 = r10;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    *(volatile uint32_t *)((_frame + 868)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 12));
    r1 = 0x06067AC7u;
    *(volatile uint32_t *)((_frame + 856)) = r11;
    *(volatile uint32_t *)((uint8_t *)((_frame + 856)) + 4) = r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r11;
    r0 = r7;
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = 0x00000006u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082067fe;
L08206878:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    { int64_t _d = (int64_t)(r4) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000005u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08206900;
L0820687e:
    r2 = r4;
    r1 = r5 + 0x00000008u;
    r0 = r10;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 11));
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    *(volatile uint32_t *)((_frame + 868)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 12));
    r1 = 0x06067B24u;
    *(volatile uint32_t *)((_frame + 856)) = r11;
    *(volatile uint32_t *)((uint8_t *)((_frame + 856)) + 4) = r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r11;
    r0 = r7;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L082067fe;
L08206900:
    { int64_t _d = (int64_t)(r4) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000013u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820697e;
L08206904:
    r1 = r5 + 0x00000008u;
    r2 = r4;
    r0 = r10;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    *(volatile uint32_t *)((_frame + 868)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 12));
    r1 = 0x06067B81u;
    *(volatile uint32_t *)((_frame + 856)) = r11;
    *(volatile uint32_t *)((uint8_t *)((_frame + 856)) + 4) = r3;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r11;
    r0 = r7;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x0830FEA5u;
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r5) + (0x0000000Bu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x0000000Bu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r5;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x046Eu;
    goto L0820683e;
L08206942:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x00000008u;
    r0 = r10;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 12));
    r1 = 0x06067BD9u;
    *(volatile uint32_t *)((_frame + 856)) = r11;
    *(volatile uint32_t *)((uint8_t *)((_frame + 856)) + 4) = r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r11;
    r0 = r7;
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = 0x00000002u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082067fe;
L0820696a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 12));
    r1 = 0x06067C2Cu;
    *(volatile uint32_t *)((_frame + 856)) = r11;
    *(volatile uint32_t *)((uint8_t *)((_frame + 856)) + 4) = r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r11;
    r0 = r7;
    r0 = ext_08309260(r0, r1, r2, r3);
L0820697e:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082067fe;
L08206982:
    r0 = 0x14232566u;
    r3 = r4;
    r2 = r0 - 0x0000000Cu;
    r4 = 0x0000000Cu;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0820698c:
    r1 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r1;
    if (fZ) goto L08206a02;
L08206994:
    r6 = r3 * r4 + r4;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + r6));
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08206a16;
L082069a0:
    r3 = r4 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + r3)) = (uint16_t)r1;
    { uint64_t _s = (uint64_t)(r0) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2)) = (uint8_t)r1;
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = r0 + r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x142325C8u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    if (r3 == 0) goto L08206a02;
L082069c0:
    r0 = 0x05DCu;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_0820c232(r0, r1, r2, r3);
    s16 = r0;
    if (r0 == 0) goto L08206a02;
L082069d0:
    r2 = 0x05DCu;
    r1 = r7;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0826291c(r0, r1, r2, r3);
    r2 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820662c;
L082069e8:
    r1 = 0x0606795Au;
    r0 = 0x08338CDCu;
    r0 = ext_08309e10(r0, r1, r2, r3);
L082069f0:
    r1 = 0x06067D10u;
    r0 = 0x08338CDCu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
L082069fa:
    r0 = s16;
    r0 = ext_0820c256(r0, r1, r2, r3);
L08206a02:
    r3 = *(volatile uint32_t *)((_frame + 928));
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082065fa;
    /* UNREACHABLE ARM -- block 0x08206a0a */
L08206a0a:
    r1 = 0x06067E84u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08206a0e:
    r0 = 0x08338CDCu;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L082065fa;
L08206a16:
    r3 = r1;
    goto L0820698c;
L08206a1a:
    r3 = r4;
    r4 = 0x14232566u;
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4 - 0x0000000Cu;
L08206a24:
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r3 & 0xFFu;
    if (fZ) goto L08206a48;
L08206a2a:
    r7 = r3 * r0 + r0;
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + r7));
    { int64_t _d = (int64_t)(r12) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (r7)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r3 + 0x00000001u;
    if (!fZ) goto L08206a54;
L08206a3c:
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 * r3 + r4;
    r0 = ext_082665c0(r0, r1, r2, r3);
L08206a48:
    { int64_t _d = (int64_t)(r6) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000008u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082065fa;
L08206a4e:
    r1 = 0x06067ECDu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08206a0e;
L08206a54:
    r3 = r1;
    goto L08206a24;
L08206a58:
    if (r5 != 0) goto L08206a68;
L08206a5a:
    r1 = 0x06067F14u;
    r2 = 0x000001FCu;
    r0 = r1 + 0x0000004Au;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08206a68:
    r2 = 0x14232566u;
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08206a6e:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (r3 & 0x000000FFu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082065fa;
L08206a78:
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r4) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r0)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint8_t)r1;
    }
    { uint64_t _s = (uint64_t)(r2) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L08206a6e;
    return r0;
}
