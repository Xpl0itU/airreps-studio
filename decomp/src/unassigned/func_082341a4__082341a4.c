/*
 * func_082341a4 -- S865 CM4, span 1142.
 *
 * Task FA: full-chain PASS at full coverage.
 * std PASS (128 seeded cases); gen 148 compared,
 * gen2 96 compared, bespoke 22 compared (HAND 22
 * in verify_ej.py), zero failures, 64/64 basic
 * blocks covered on the original. Command
 * dispatcher on a type-2 object ([arg0+0x10] == 2,
 * [arg0] = text base): ext_08306434 is modelled
 * per occurrence down the name try-chain; the
 * matched command callees are modelled per arm
 * (ext_08271504 / ext_082717c8 against the pool
 * constant 0x03fffff1, ext_08277240,
 * ext_082339f8 loop and big-endian field parses,
 * ext_08306788 hex fields, ext_08271ee0,
 * ext_08309830, ext_081e63e0); the state pointer
 * at 0x142073ec is redirected to scratch so its
 * [P+1] byte is case state. Class:
 * coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e63e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e640c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e99c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822b1f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08233280(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082339f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082627a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271504(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082717c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271ee0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08277240(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08297558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082976ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e6484(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306434(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306788(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308db0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e90(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082341a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082341a4;
L082341a4:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    { int64_t _d = (int64_t)(r9) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000002u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08234616;
L082341b6:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = 0x08314C5Du;
    r1 = 0x08314EE8u;
    r0 = 0x0833905Cu;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r5 = r4 + 0x00000009u;
    r2 = 0x07ACu;
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r5;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308db0(r0, r1, r2, r3);
    r1 = 0x08314C77u;
    r2 = 0x0000000Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    if (r0 != 0) goto L082341ee;
L082341dc:
    r3 = 0x14235544u;
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    r0 = r4;
L082341e4:
    r0 = ext_0821e99c(r0, r1, r2, r3);
L082341e8:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082341ea:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08234304;
L082341ee:
    r1 = 0x08314C87u;
    r2 = 0x0000000Eu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    if (r0 != 0) goto L08234200;
L082341fa:
    r3 = 0x14235544u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r0;
    goto L082341e4;
L08234200:
    r8 = 0x142073ECu;
    r1 = 0x08314C96u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r6;
    r2 = 0x0000000Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    if (r0 != 0) goto L08234250;
L08234218:
    r2 = 0x14235544u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r0;
    r0 = ext_0821e99c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082341e8;
L0823422a:
    r1 = r5;
    r0 = r5;
    r0 = ext_08271504(r0, r1, r2, r3);
    r1 = 0x06093F30u;
    r4 = r0;
    r3 = r0;
    r2 = r6;
    r0 = 0x0833905Cu;
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r4 == 0) goto L082342ae;
L08234242:
    r3 = 0x03FFFFF1u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082342d4;
L08234248:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r6;
    goto L082341e8;
L08234250:
    r1 = 0x08314CA2u;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L082342b6;
L0823425e:
    r3 = 0x14235544u;
    r0 = r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r6;
    r0 = ext_0821e99c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r6;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082341e8;
L08234278:
    r0 = ext_082717c8(r0, r1, r2, r3);
    r1 = 0x06093F65u;
    r4 = r0;
    r3 = r0;
    r2 = r6;
    r0 = 0x0833905Cu;
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r4 == 0) goto L082342ae;
L0823428c:
    r3 = 0x03FFFFF1u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823429a;
L08234292:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r7;
    goto L082341e8;
L0823429a:
    r1 = r7;
    r0 = r7;
    r0 = ext_08233280(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = ext_082665c0(r0, r1, r2, r3);
L082342ae:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L082342b6:
    r1 = 0x08314CAFu;
    r2 = 0x00000009u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    if (r0 != 0) goto L082342da;
L082342c2:
    r1 = r6;
    r0 = 0x0000000Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08277240(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082342ae;
L082342ce:
    r3 = 0x03FFFFF1u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082342ae;
L082342d4:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082342d6:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08234304;
L082342da:
    r1 = 0x08314CB9u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L0823430a;
L082342e8:
    r0 = ext_082976ac(r0, r1, r2, r3);
    r1 = 0x06093F9Bu;
    r3 = r0;
    r4 = r0;
    r2 = r6;
    r0 = 0x0833905Cu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r9;
    r0 = ext_082627a0(r0, r1, r2, r3);
    r1 = r7;
    r0 = r4;
L08234304:
    r0 = ext_08233280(r0, r1, r2, r3);
    goto L082342ae;
L0823430a:
    r1 = 0x08314CBDu;
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    if (r0 != 0) goto L08234346;
L08234316:
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r0;
    *(volatile uint16_t *)((_frame + 972)) = (uint16_t)r0;
    r5 = r0;
    { uint64_t _s = (uint64_t)(r4) + (0x00000016u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000016u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L08234320:
    { int64_t _d = (int64_t)(r5) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000000Cu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r5 & 0xFFu;
    if (!fZ) goto L0823432e;
L08234326:
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000038u;
    r0 = ext_08297558(r0, r1, r2, r3);
    goto L082341e8;
L0823432e:
    r3 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000038u;
    { uint64_t _s = (uint64_t)(r4) + (r5);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r2 = r3 + sh_lsr(r2, 1u);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082339f8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 + 0x00000002u;
    if ((fN == fV)) goto L08234320;
L08234344:
    goto L082342d4;
L08234346:
    r1 = 0x08314CCBu;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    r1 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08234454;
L08234356:
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r0;
    r0 = r4 + 0x00000013u;
    r0 = ext_08306788(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 956));
    r7 = r0 & 0xFFu;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000017u;
    r0 = ext_08306788(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 956));
    r9 = r0 & 0xFFu;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000015u;
    r0 = ext_08306788(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 956));
    r8 = r0 & 0xFFu;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000019u;
    r0 = ext_08306788(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 956));
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r0 = r4 + 0x0000001Bu;
    r0 = ext_08306788(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 956));
    r6 = r0;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x0000001Du;
    r0 = ext_08306788(r0, r1, r2, r3);
    r3 = (r7 | r9);
    r10 = r0 & 0xFFu;
    r3 = (r8 | r3);
    r3 = (r10 | r3);
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08234406;
L082343c0:
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000038u;
    *(volatile uint8_t *)((_frame + 968)) = (uint8_t)r7;
    *(volatile uint8_t *)((_frame + 969)) = (uint8_t)r5;
    *(volatile uint8_t *)((_frame + 970)) = (uint8_t)r6;
    *(volatile uint8_t *)((_frame + 971)) = (uint8_t)r10;
    *(volatile uint8_t *)((_frame + 972)) = (uint8_t)r9;
    *(volatile uint8_t *)((_frame + 973)) = (uint8_t)r8;
    r0 = ext_08271ee0(r0, r1, r2, r3);
    r4 = r0;
L082343e0:
    r6 = r6 & 0xFFu;
    r5 = r5 & 0xFFu;
    *(volatile uint32_t *)((_frame + 928)) = r10;
    *(volatile uint32_t *)((uint8_t *)((_frame + 928)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 916)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 916)) + 4) = r5;
    r1 = 0x06093FCDu;
    r0 = 0x0833905Cu;
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r6;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r8;
    r3 = r7;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082341e8;
L08234404:
    goto L082342d4;
L08234406:
    r4 = 0x03FFFFF1u;
    goto L082343e0;
L08234454:
    r1 = 0x08314CD6u;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08234554;
L08234462:
    r2 = 0x0000000Eu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000040u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00FF00FFu;
    *(volatile uint32_t *)((_frame + 968)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000034u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000015u;
    *(volatile uint16_t *)((_frame + 964)) = (uint16_t)r3;
    r0 = ext_082339f8(r0, r1, r2, r3);
    if (r0 == 0) goto L08234498;
L08234488:
    r2 = *(volatile uint8_t *)((_frame + 964));
    r3 = *(volatile uint8_t *)((_frame + 965));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)((_frame + 968)) = (uint16_t)r3;
L08234498:
    r2 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000034u;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000019u;
    r0 = ext_082339f8(r0, r1, r2, r3);
    if (r0 == 0) goto L082344b6;
L082344a6:
    r2 = *(volatile uint8_t *)((_frame + 964));
    r3 = *(volatile uint8_t *)((_frame + 965));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)((_frame + 970)) = (uint16_t)r3;
L082344b6:
    r2 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000034u;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x0000001Du;
    r0 = ext_082339f8(r0, r1, r2, r3);
    if (r0 == 0) goto L082344d4;
L082344c4:
    r2 = *(volatile uint8_t *)((_frame + 964));
    r3 = *(volatile uint8_t *)((_frame + 965));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)((_frame + 972)) = (uint16_t)r3;
L082344d4:
    r2 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000034u;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000021u;
    r0 = ext_082339f8(r0, r1, r2, r3);
    if (r0 == 0) goto L082344f2;
L082344e2:
    r2 = *(volatile uint8_t *)((_frame + 964));
    r3 = *(volatile uint8_t *)((_frame + 965));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)((_frame + 974)) = (uint16_t)r3;
L082344f2:
    r3 = *(volatile uint16_t *)((_frame + 968));
    { int64_t _d = (int64_t)(r3) - (0x0000003Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082342d4;
L082344fc:
    r3 = *(volatile uint16_t *)((_frame + 970));
    { int64_t _d = (int64_t)(r3) - (0x0000003Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082342d4;
L08234506:
    r3 = *(volatile uint16_t *)((_frame + 972));
    { int64_t _d = (int64_t)(r3) - (0x0000003Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082342d4;
L08234510:
    r3 = *(volatile uint16_t *)((_frame + 974));
    { int64_t _d = (int64_t)(r3) - (0x0000003Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082342d4;
L0823451a:
    r2 = 0x00000016u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000038u;
    r0 = 0x00002040u;
    r0 = ext_081e640c(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 974));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 970));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r0;
    r4 = r0;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r1 = 0x0609402Au;
    r3 = *(volatile uint16_t *)((_frame + 968));
    r0 = 0x0833905Cu;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082342d4;
L08234550:
    r1 = r4;
    goto L082341ea;
L08234554:
    r1 = 0x08314CE3u;
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082345fe;
L08234564:
    r0 = 0x00000408u;
    r0 = ext_08309830(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082342ae;
L08234574:
    r5 = 0x00000016u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r5;
    r1 = r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000038u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000034u;
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000038u;
    r0 = 0x00002040u;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r5;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    if (r0 != 0) goto L082345f6;
L08234590:
    r3 = *(volatile uint16_t *)((_frame + 984));
    r2 = *(volatile uint16_t *)((_frame + 986));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 940)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 940)) + 4) = r2;
    r3 = *(volatile uint16_t *)((_frame + 982));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 980));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 978));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 976));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 974));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 970));
    r2 = 0x08314CF1u;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r1 = 0x00000400u;
    r3 = *(volatile uint16_t *)((_frame + 968));
    r0 = r4;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = 0x00000040u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
L082345e4:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_0822b1f4(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08309e90(r0, r1, r2, r3);
    goto L082342ae;
L082345f6:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r6;
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082345e4;
L082345fe:
    r1 = 0x08314DCBu;
    r2 = 0x00000015u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08306434(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082342d4;
L08234610:
    r0 = ext_082e6484(r0, r1, r2, r3);
    goto L08234550;
L08234616:
    r1 = 0x08312F64u;
    goto L082342d6;
    return r0;
}
