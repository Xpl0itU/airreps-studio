/*
 * app_fn_0821d7c8 -- S865 stock function at 0x0821d7c8 (ledger extent 392 bytes).
 *
 * C conversion (Task EJ, 2026-12-16) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, 2026-12-16): span 392; standard seeded differential PASS (128 cases); generic directed corpora 148+96 compared, zero failures; bespoke corpus 3 hand-built cases, zero failures; block coverage 25/25. Task EA figure was 13/25: every residual gate is an entry-register mode (entry r2: 1 = query, 2 = deep path) or a callee return. The bespoke corpus steers them: ext_0821d780 returning 2 sets bit 1, taking the bmi arm at 0x0821d800 (block 0x0821d806); the deep path (entry r1 == 0x20, r3 != 0) is driven by the ext_082186b8 return sequence [0, H, 0, H, H] (H a formed scratch handle): 0 opens 0x0821d840, H runs the 0x0821d928 cleanup loop once, 0 ends it into 0x0821d868, H makes r5 a valid handle for the [r5+0x9c] traffic, with ext_081ff2dc returning the loop count 1 and ext_08215684 returning H; the (5,0)-call returning 0 instead reaches block 0x0821d89a with r5 == 0. Adjudicated under the declared frame-pointer relativization rule (Task DY class): the deep case stores, through the handle, the r1 value live across the abstracted ext_08218ca0 call -- an sp+0xc-derived pointer differing by the constant frame delta 0x428 (byte-diffed: orig 0x20007fc4 vs cand 0x20007b9c at [H+0x1c]); the record is registered in verify_ej.py's RELATIVIZE set.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa67c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fcb20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fcd20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fce0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff2dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08215684(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082157a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08216f7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082188ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08218ca0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821d780(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296754(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t app_fn_0821d7c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821d7c8;
L0821d7c8:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(volatile uint32_t *)((_frame + 952)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r3;
    r0 = 0x08339484u;
    r4 = r2;
    r5 = r1;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r3;
    r3 = r1;
    r1 = 0x06080A29u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_082186b0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821d7fc;
L0821d7ec:
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821d828;
L0821d7f0:
    if (r4 != 0) goto L0821d7f6;
L0821d7f2:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint8_t)r3;
L0821d7f6:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0821d7fc:
    r0 = ext_0821d780(r0, r1, r2, r3);
    r3 = sh_lsl(r0, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = r0;
    if (!fN) goto L0821d810;
L0821d806:
    r0 = 0x88010009u;
    r0 = ext_081fce0c(r0, r1, r2, r3);
    r4 = (r4 & ~0x00000002u);
L0821d810:
    if (r4 == 0) goto L0821d820;
L0821d812:
    r3 = 0x0821DFE1u;
    r0 = 0x88010033u;
    r2 = 0x00000032u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fcd20(r0, r1, r2, r3);
    goto L0821d7f6;
L0821d820:
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fa67c(r0, r1, r2, r3);
    goto L0821d7f6;
L0821d828:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint8_t)r3;
    if (r6 == 0) goto L0821d83c;
L0821d82e:
    r0 = 0x88010033u;
    r0 = ext_081fcb20(r0, r1, r2, r3);
    if (r0 == 0) goto L0821d83c;
L0821d836:
    r0 = 0x88010033u;
    r0 = ext_081fce0c(r0, r1, r2, r3);
L0821d83c:
    { int64_t _d = (int64_t)(r5) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000020u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821d7f6;
L0821d840:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r2 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821d7f6;
L0821d84e:
    r1 = 0x06080A81u;
    r0 = 0x08339484u;
    r5 = 0x06080AEAu;
    r6 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r4 = r0;
L0821d864:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821d928;
L0821d868:
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000000Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000000Cu;
    r0 = ~0x00000100u;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    r7 = 0x06080B47u;
    r9 = 0x08339484u;
    r6 = r0;
    r8 = r7 + 0x00000071u;
L0821d88a:
    { int64_t _d = (int64_t)(r4) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r6)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821d7f6;
L0821d88e:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L0821d8a6;
L0821d89a:
    r0 = 0x06080B92u;
    r2 = 0x020Bu;
    r1 = r7;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0821d8a6:
    r3 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000000Cu;
    r11 = 0x00000006u;
    r11 = r11 * r4 + r3;
    r1 = r11;
    r0 = 0x50000000u;
    r0 = ext_08296754(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 156)) = (uint32_t)r0;
    r1 = r8;
    r0 = r9;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 156));
    if (r3 != 0) goto L0821d8de;
L0821d8d0:
    r1 = 0x06080C09u;
    r2 = 0x020Fu;
    r0 = r1 + 0x0000004Bu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0821d8de:
    r10 = r5 + 0x00000004u;
    r1 = r11;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r0 = ext_08215684(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24)) = (uint32_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 18)) = (uint8_t)r2;
    r0 = r10;
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    r0 = ext_08218ca0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 24)) = r0;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r11 + 24)) + 4) = r1;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    r1 = 0x00800002u;
    r3 = (r3 | 0x00000004u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 10)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r3 = (r3 | 0x00000040u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08216f7c(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L0821d88a;
L0821d928:
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r0 = ext_082157a0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_082188ec(r0, r1, r2, r3);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Du;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r4 = r0;
    goto L0821d864;
    return r0;
}
