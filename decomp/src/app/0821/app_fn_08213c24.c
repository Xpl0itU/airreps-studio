/*
 * app_fn_08213c24 -- S865 stock function at 0x08213c24.
 *
 * C conversion (Task FL, 2026-12-19) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (verify_ej.py, full chain, fresh Task FL run,
 * 2026-12-19): standard seeded differential PASS (128 cases;
 * the Task FJ SAVED_SLOT std extension explains case 5);
 * generic directed corpora 148+96 compared, zero failures;
 * bespoke formed corpus 20 compared, zero failures (one
 * SAVED_SLOT-explained); block coverage 74/74 (full).
 * Task FJ left this record at 38/74 with its register
 * signature convicted as the saved-register slot class;
 * coverage was the blocker. Task FL closed it with
 * steering-synthesis cases (synth-fl/0x08213c24.json) for
 * the entry region and hand-formed cases
 * (verify_ej._cases_08213c24_fl) for the two deep
 * regions: the 0x08213da2 alternate flow (ext_08213258 /
 * ext_0821480c / ext_0820eac0 return models over a formed
 * entry struct, including the [A+0x10] == 0 owner arm and
 * the ext_0821480c == 0 assert arm) and the type-0x40
 * tail (ext_081fcb20 / ext_082114b8 / ext_08214e18 return
 * models covering the f34/f4a split, the [r4+0xa4] arms,
 * and the ext_0820eac0 zero/nonzero pair at 0x08213fec).
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fcb20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fce0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fdaf8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e48e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820eac0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820eb7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ec04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ec9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ed0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ed48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ed80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ed9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820f924(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820fe00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210318(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210b48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210eaa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082114b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08211584(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212e6c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08213258(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08213398(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08214604(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821480c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08214e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e15c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t app_fn_08213c24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08213c24;
L08213c24:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    if (r0 != 0) goto L08213c3a;
L08213c2e:
    r1 = 0x06076C4Bu;
    r2 = 0x000000DDu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1 + 0x00000046u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08213c3a:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000018u;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000018u;
    r0 = ext_0821e15c(r0, r1, r2, r3);
    r0 = ext_08213258(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 17));
    r5 = r0;
    if (r3 == 0) goto L08213c62;
L08213c54:
    if (r0 != 0) goto L08213c62;
L08213c56:
    r1 = 0x06076C9Eu;
    r2 = 0x000000E4u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1 + 0x00000046u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08213c62:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08213f00;
L08213c6a:
    r1 = 0x06076D27u;
    r0 = 0x08339484u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    if (r3 != 0) goto L08213c84;
L08213c78:
    r1 = 0x06076D6Fu;
    r2 = 0x000000EBu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1 + 0x00000046u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08213c84:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r7 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) + 4);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08213dd8;
L08213c90:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_08211584(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08213ca6;
L08213c9a:
    r1 = 0x06076DD0u;
    r2 = 0x000000F1u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1 + 0x00000046u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08213ca6:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08213da2;
L08213caa:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08213da2;
L08213cb0:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 164)) = (uint32_t)r0;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_0820f924(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    r1 = 0x08210BCDu;
    r0 = ext_0820ed0c(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 6));
    r0 = sh_lsl(r3, 0x0000001Eu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08213ce4;
L08213cca:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r0 = ext_0820ed80(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L08213ce4;
L08213cd4:
    r1 = 0x06076E21u;
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 6));
    r3 = (r3 & ~0x00000002u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 6)) = (uint16_t)r3;
L08213ce4:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 9));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    r0 = ext_0820ec04(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 10));
    r1 = sh_lsl(r3, 0x0000001Eu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08213cfc;
L08213cf4:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    r0 = ext_0820fe00(r0, r1, r2, r3);
L08213cfc:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 6));
    r2 = sh_lsl(r3, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08213d14;
L08213d02:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 10));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    r3 = sh_lsl(r3, 0x0000001Du);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r1 = 0x00000002u;
    }
    if (!fN) {
        r1 = 0x00000001u;
    }
    r0 = ext_0820ed48(r0, r1, r2, r3);
L08213d14:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 18)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 6));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000008u;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r1 = 0x06076EC8u;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r0 = 0x08339484u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 10));
    r1 = sh_lsl(r3, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r2 = 0x14233014u;
    }
    if (fN) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r4;
    }
    r2 = sh_lsl(r3, 0x0000001Cu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08213d6c;
L08213d64:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08210b48(r0, r1, r2, r3);
L08213d6c:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    r0 = ext_0820ec9c(r0, r1, r2, r3);
    r0 = (r0 | ~0x0000000Fu);
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000014u;
    r0 = ext_08210eaa(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 11));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 170)) = (uint16_t)r3;
L08213d94:
    if (r5 == 0) goto L08213d9a;
L08213d96:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint32_t)r3;
L08213d9a:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08213da2:
    r1 = 0x08210BCDu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_0820eac0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 164)) = (uint32_t)r0;
    if (r0 != 0) goto L08213dbe;
L08213db0:
    r1 = 0x06076E6Fu;
    r2 = 0x00000104u;
    r0 = r1 + 0x00000046u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08213dbe:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    r1 = r2;
    r0 = ext_0820ed9c(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820ed9c(r0, r1, r2, r3);
    goto L08213ce4;
L08213dd8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08213ea8;
L08213dde:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_0821480c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08213df6;
L08213de8:
    r1 = 0x06076F20u;
    r2 = 0x00000140u;
    r0 = r1 + 0x00000046u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08213df6:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08213e78;
L08213dfa:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08213e78;
L08213e00:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r0;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_0820f924(r0, r1, r2, r3);
    r1 = 0x08214671u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = ext_0820ed0c(r0, r1, r2, r3);
L08213e10:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 9));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = ext_0820ec04(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08213e24;
L08213e1e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = ext_0820ed48(r0, r1, r2, r3);
L08213e24:
    r8 = 0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint8_t)r8;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11)) = (uint8_t)r3;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    r1 = 0x06076FCCu;
    r0 = 0x08339484u;
    r2 = r8;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 10));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08213e58;
L08213e52:
    r0 = r4;
    r0 = ext_08214604(r0, r1, r2, r3);
L08213e58:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = ext_0820ec9c(r0, r1, r2, r3);
    r0 = (r0 | ~0x0000000Fu);
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000014u;
    r0 = ext_08210eaa(r0, r1, r2, r3);
    goto L08213d94;
L08213e78:
    r1 = 0x08214671u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_0820eac0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r0;
    if (r0 != 0) goto L08213e92;
L08213e84:
    r1 = 0x06076F72u;
    r2 = 0x0000014Cu;
    r0 = r1 + 0x00000046u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08213e92:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r1 = r2;
    r0 = ext_0820ed9c(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820ed9c(r0, r1, r2, r3);
    goto L08213e10;
L08213ea8:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08213d94;
L08213eae:
    r1 = 0x06077013u;
    r2 = 0x00000170u;
    r0 = r1 + 0x00000046u;
    r0 = ext_08267e20(r0, r1, r2, r3);
    goto L08213d94;
L08213f00:
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08213d9a;
L08213f06:
    r1 = 0x06077093u;
    r0 = 0x08339484u;
    r7 = 0x14232D58u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_081fdaf8(r0, r1, r2, r3);
    r8 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_082114b8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r7)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r3 = sh_asr(r7, 0x00000002u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r7 = 0x2FA0BE83u;
    r7 = r3 * r7;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r7 + 0x00000100u;
    r4 = r0;
    r0 = r7;
    r0 = ext_081fcb20(r0, r1, r2, r3);
    if (r0 == 0) goto L08213f3a;
L08213f34:
    r0 = r7;
    r0 = ext_081fce0c(r0, r1, r2, r3);
L08213f3a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_08214e18(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x88010008u;
    r0 = ext_081fcb20(r0, r1, r2, r3);
    if (r0 == 0) goto L08213f50;
L08213f4a:
    r0 = 0x88010008u;
    r0 = ext_081fce0c(r0, r1, r2, r3);
L08213f50:
    if (r5 == 0) goto L08213f5e;
L08213f52:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08213fe4;
L08213f56:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    r0 = ext_08213398(r0, r1, r2, r3);
L08213f5c:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint8_t)r0;
L08213f5e:
    if (r4 == 0) goto L08213f66;
L08213f60:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    if (r4 != 0) goto L08213f72;
L08213f66:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08213fe8;
L08213f6a:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r4 = 0x00000000u;
    }
L08213f72:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08214024;
L08213f76:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08213fec;
L08213f7a:
    r1 = r8;
    r0 = r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint32_t)r4;
    r0 = ext_0820f924(r0, r1, r2, r3);
    r1 = 0x082133DDu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r0 = ext_0820ed0c(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0820ec9c(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 15));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14)) = (uint8_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r1 = 0x060770DBu;
    *(volatile uint32_t *)((_frame + 972)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r0 = 0x08339484u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L08213faa:
    r4 = 0x14232D08u;
    r8 = 0x082133DDu;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08213fb6:
    { int64_t _d = (int64_t)(r5) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000004u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08214034;
L08213fba:
    r0 = ext_08212e6c(r0, r1, r2, r3);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08210b48(r0, r1, r2, r3);
    r2 = 0x000002B0u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x14232D58u;
    r0 = ext_0820e48e(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08214604(r0, r1, r2, r3);
    r2 = 0x0000003Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x142330B8u;
    r0 = ext_0820e48e(r0, r1, r2, r3);
    goto L08213d9a;
L08213fe4:
    r0 = r4;
    goto L08213f5c;
L08213fe8:
    r4 = r6;
    goto L08213f72;
L08213fec:
    r1 = 0x082133DDu;
    r0 = r8;
    r0 = ext_0820eac0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint32_t)r0;
    if (r0 != 0) goto L08214006;
L08213ff8:
    r1 = 0x06077135u;
    r2 = 0x000001AAu;
    r0 = r1 + 0x00000046u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08214006:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r1 = r2;
    r0 = ext_0820ed9c(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820ed9c(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r0 = ext_0820ec04(r0, r1, r2, r3);
    goto L08213faa;
L08214024:
    r1 = 0x0607718Fu;
    r2 = 0x000001B0u;
    r0 = r1 + 0x00000046u;
    r0 = ext_08267e20(r0, r1, r2, r3);
    goto L08213faa;
L08214034:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    if (r3 == 0) goto L0821404e;
L08214038:
    { int64_t _d = (int64_t)(r3) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r8)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821404e;
L0821403c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24)) = r6;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 24)) + 4) = r7;
    r0 = ext_08210318(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0820eb7c(r0, r1, r2, r3);
L0821404e:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000014u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000014u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L08213fb6;
    return r0;
}
