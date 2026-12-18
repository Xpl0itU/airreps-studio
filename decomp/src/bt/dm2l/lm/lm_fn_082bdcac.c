/*
 * lm_fn_082bdcac -- S865 CM4, span 1290.
 *
 * Task FA2: full-chain PASS at full coverage.
 * std PASS (128 seeded cases, 128 completed); gen 148
 * compared, gen2 96 compared, bespoke 29 compared
 * (HAND 29 in verify_ej.py), zero failures, 93/93
 * basic blocks covered on the original.
 * A state machine on the byte at entry r0, dispatching
 * states 0..0x1a through a TBH with the context at
 * [0x14242dcc]; the HAND cases form the context in
 * scratch, poke the globals the arms read (the context
 * pointer itself, the 0x142423d0 struct bytes, and
 * 0x142422a4+0x11), model the state-3 helper
 * ext_082bba9c and the state-7/18/23 callees per
 * occurrence, and enter the states the exit-tail arms
 * never loop into (5, 11, 22, 23) directly. Class:
 * coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082a5418(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abe38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb960(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bba9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bd0a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d189e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d18d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d1942(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d3114(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d31c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d32dc(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t lm_fn_082bdcac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082bdcac;
L082bdcac:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x14242DCCu;
    r10 = 0x00FFFF00u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r11 = 0x142423D0u;
    r4 = r0;
    r7 = r5 + 0x000002E8u;
    r8 = r3;
    r9 = 0x00000014u;
L082bdcca:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x0000001Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082be1a8;
L082bdcd2:
    switch (r3) {
    case 0: goto L082bdd0c;
    case 1: goto L082bdd46;
    case 2: goto L082bdd60;
    case 3: goto L082bdda0;
    case 4: goto L082bde54;
    case 5: goto L082bde92;
    case 6: goto L082bdece;
    case 7: goto L082bdee8;
    case 8: goto L082bdf14;
    case 9: goto L082bdf2a;
    case 10: goto L082bdf3e;
    case 11: goto L082bdf4c;
    case 12: goto L082bdf62;
    case 13: goto L082bdfb0;
    case 14: goto L082bdfd2;
    case 15: goto L082bdff4;
    case 16: goto L082be008;
    case 17: goto L082be01e;
    case 18: goto L082be032;
    case 19: goto L082bdf7c;
    case 20: goto L082be078;
    case 21: goto L082be098;
    case 22: goto L082be0ac;
    case 23: goto L082be0e6;
    case 24: goto L082be136;
    case 25: goto L082be18c;
    case 26: goto L082be124;
    default: return r0; }
L082bdd0c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 40));
    if (r2 == 0) goto L082bdd2e;
L082bdd16:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 48));
    if (r2 == 0) goto L082bdd2e;
L082bdd1c:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 49));
    if (r2 == 0) goto L082bdd2e;
L082bdd22:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 50));
    if (r3 == 0) goto L082bdd2e;
L082bdd28:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082bdd2a:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    goto L082bdcca;
L082bdd2e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r0 = r7;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r0;
L082bdd42:
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bde32;
L082bdd46:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 51)) = (uint8_t)r2;
    r1 = r4;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r0 = r7;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082bdd5c:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    goto L082bdd42;
L082bdd60:
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r5 + 60)));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L082bdd28;
L082bdd68:
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r11 + 7)));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L082bdd28;
L082bdd70:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 51));
    if (r3 != 0) goto L082bdd92;
L082bdd76:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 51)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    goto L082bdd42;
L082bdd92:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082bdd28;
L082bdd96:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082bdd28;
L082bdd9e:
    goto L082bdd76;
L082bdda0:
    r1 = r5 + 0x000000BAu;
    { uint64_t _s = (uint64_t)(r5) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082bba9c(r0, r1, r2, r3);
    _res = (r0 & 0x0000FF00u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 980)) = (uint16_t)r0;
    r3 = r0 & 0xFFu;
    r12 = (r0 >> 8) & 0x000000FFu;
    if (!fZ) goto L082bde3a;
L082bddba:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082bddee;
L082bddbe:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 680));
    if (r3 == 0) goto L082bdde2;
L082bddc4:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = 0x060C7DADu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r12;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = 0x00000B00u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 190)) = (uint16_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 201)) = (uint8_t)r3;
L082bddde:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bdd5c;
L082bdde2:
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r7;
    r0 = ext_082d32dc(r0, r1, r2, r3);
    goto L082bddde;
L082bddee:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = 0x00000001u;
    if (!fZ) goto L082bde0e;
L082bddf6:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 190)) = (uint8_t)r6;
    r3 = 0x0000002Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r12;
    r2 = r6;
    r1 = r4;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
L082bde0a:
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bdd2a;
L082bde0e:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082bde26;
L082bde12:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 190)) = (uint8_t)r6;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r7;
    r0 = ext_082d32dc(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082bde22:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    goto L082bde32;
L082bde26:
    r1 = 0x0832FEBDu;
    r0 = 0x0832E881u;
    r2 = 0x05C6u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082bde32:
    r0 = r6;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082bde3a:
    r3 = 0x00000F00u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 190)) = (uint16_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0000002Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082bde4a:
    r1 = r4;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    goto L082bde8e;
L082bde54:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 188));
    r3 = (r3 & r10);
    { int64_t _d = (int64_t)(r3) - (0x00010000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00010000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082bde70;
L082bde62:
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r7;
    r0 = ext_082d32dc(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bdd5c;
L082bde70:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0000002Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 190));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082bde0a;
L082bde8e:
    r3 = 0x0000001Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bdd5c;
L082bde92:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 180));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 588)) = (uint16_t)r3;
    r3 = 0xB0010000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 176));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 260));
    r3 = (r3 & ~0x00000003u);
    r3 = r3 + r2;
    r3 = r3 + 0x000003C0u;
    r3 = (r3 & ~0xF0000000u);
    r3 = (r3 & ~0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 584)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0000001Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bdd5c;
L082bdece:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0000002Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082bde0a;
L082bdee4:
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bdd5c;
L082bdee8:
    r3 = 0x142422A4u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 17));
    if (r3 == 0) goto L082bdf10;
L082bdeee:
    { uint64_t _s = (uint64_t)(r5) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082a5418(r0, r1, r2, r3);
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    if (r0 == 0) goto L082bdf0c;
L082bdefa:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 208)) = (uint8_t)r6;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x000000D4u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bde22;
L082bdf0c:
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bde22;
L082bdf10:
    r3 = 0x00000015u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bdd5c;
L082bdf14:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082abe38(r0, r1, r2, r3);
    if (r0 != 0) goto L082bdf22;
L082bdf1e:
    r6 = 0x00000002u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bde32;
L082bdf22:
    r0 = ext_082abc2c(r0, r1, r2, r3);
L082bdf26:
    r3 = 0x00000015u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bdd2a;
L082bdf2a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000013u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bdd5c;
L082bdf3e:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r7;
    r0 = ext_082d32dc(r0, r1, r2, r3);
    r3 = 0x0000000Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bdd5c;
L082bdf4c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 466));
    r3 = sh_lsl(r3, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082bdf5e;
L082bdf54:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 208)) = (uint8_t)r3;
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bdd2a;
L082bdf5e:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bdd2a;
L082bdf62:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 206)) = (uint8_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 208)) = (uint8_t)r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r7;
    r0 = ext_082d32dc(r0, r1, r2, r3);
    r3 = 0x0000000Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bdd5c;
L082bdf7c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 206));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082bdf26;
L082bdf84:
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082bdf5e;
L082bdf88:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 192)) = (uint8_t)r3;
    goto L082bdfee;
L082bdfb0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 466));
    r6 = sh_lsl(r3, 0x0000001Bu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082bdfcc;
L082bdfb8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x0000000Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bdd5c;
L082bdfcc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 206));
    goto L082bdf88;
L082bdfd2:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 206));
    if (r2 != 0) goto L082bdfea;
L082bdfd8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r1 = r4;
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x0000000Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bdd5c;
L082bdfea:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 192)) = (uint8_t)r2;
L082bdfee:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r9;
    goto L082bdcca;
L082bdff4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bdd5c;
L082be008:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r1 = 0x0000000Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_082d3114(r0, r1, r2, r3);
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082be018:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r6 = 0x00000003u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bde32;
L082be01e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0000002Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000012u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bdd5c;
L082be032:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 206));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082bdf88;
L082be03a:
    r1 = 0x00000018u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000017u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd14(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082bdf1e;
L082be04a:
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r7 + r0;
    { uint64_t _s = (uint64_t)(r5) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r7) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x000000D4u;
    r0 = r7 + 0x00000008u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 209));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 24)) = (uint8_t)r3;
    r0 = r6;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r3 = 0x00000015u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    goto L082bdf1e;
L082be078:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 192));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 580)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0000004Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000017u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bdd5c;
L082be098:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000016u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bdd5c;
L082be0ac:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r1 = 0x0000000Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = ext_082d189e(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r1 = 0x1388u;
    r2 = r2 + 0x000002A0u;
    r0 = ext_082d18d0(r0, r1, r2, r3);
    r1 = 0x060C7E01u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000031u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_082d3114(r0, r1, r2, r3);
    r3 = 0x00000017u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082be018;
L082be0e6:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 672));
    if (r3 == 0) goto L082be102;
L082be0f0:
    r0 = r0 + 0x000002A0u;
    r0 = ext_082d1942(r0, r1, r2, r3);
    r1 = 0x060C7E56u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L082be102:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 56));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 192));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = 0x00000001u;
    }
    r0 = ext_082bd0a0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082bdf1e;
L082be11e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 192));
    if (r3 == 0) goto L082be128;
L082be124:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bde32;
L082be128:
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r7;
    r0 = ext_082d32dc(r0, r1, r2, r3);
    r3 = 0x00000018u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bdd5c;
L082be136:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 57));
    r0 = sh_lsl(r3, 0x0000001Cu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082be124;
L082be13e:
    r3 = 0x142423D0u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    r1 = sh_lsl(r3, 0x0000001Cu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082be124;
L082be146:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082be124;
L082be14c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r0 = ext_082bb960(r0, r1, r2, r3);
    r8 = 0x0000007Fu;
    r2 = 0x00000009u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000091u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x00000009u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 154)) = (uint8_t)r8;
    r0 = r5 + 0x0000009Bu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 164)) = (uint8_t)r8;
    r2 = r6;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r1 = r4;
    r3 = 0x0000001Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000019u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bdd5c;
L082be18c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 57));
    r2 = sh_lsl(r3, 0x0000001Bu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082be124;
L082be194:
    r3 = 0x142423D0u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    r3 = sh_lsl(r3, 0x0000001Bu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082be124;
L082be19c:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082be124;
L082be1a2:
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r3 = 0x0000001Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082bde4a;
L082be1a8:
    r1 = 0x0832FEBDu;
    r0 = 0x0832E881u;
    r2 = 0x00000708u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082bdd42;
    return r0;
}
