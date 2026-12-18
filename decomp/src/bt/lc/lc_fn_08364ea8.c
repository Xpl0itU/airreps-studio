/*
 * lc_fn_08364ea8 -- S865 stock function at 0x08364ea8.
 *
 * C conversion (Task EZ2, 2026-12-18) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, full chain, 2026-12-18): standard seeded differential PASS (128 cases); generic directed corpora 148+96 compared, zero failures; bespoke 3 compared, zero failures; block coverage 32/32.
 * The record sat at 18/32 through Task EV: a global-state config builder over the SYSRAM struct base 0x04025b98 whose gating state (the state struct pointer at [base+0x22c], the second struct pointer at [base+0x101c], and the mode bytes) the seeded corpora never form. Closed by hand cases in verify_ej.py (HAND 0x08364ea8; the 0x082d9840 SYSRAM-poke pattern) forming both structs in scratch: case A sets the state byte [ST+3] = 0x81 (the bmi tests bit 0 via lsls #0x1f), models ext_0834aa1a to return 0 with byte [base+0x304] = 0 for the 0x08364f1c arm, and sets the [P+0x16] == 0xff / [P+0x18] == 0xaa pair for the 0x0836504e cluster; case B1 zeroes byte [ST+0xe5] for the 0x083650c0 arm and forms the pointer table at [base+0x230] (first entry flag bit set, second clear) for the 0x0836513e table loop; case B2 sets byte [base+0x100d] = 4 for the 0x08365118 fallthrough.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_08347d5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834aa1a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834ac54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834adb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834aef4(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t lc_fn_08364ea8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08364ea8;
L08364ea8:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x04025B98u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 556));
    r4 = r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r7 = r1;
    r0 = ext_0834aef4(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083651e2;
L08364ec6:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r0;
    r3 = (r3 & ~0x00000002u) | ((r7 << 1) & 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 33));
    r1 = 0x100Du;
    r3 = (r3 & ~0x00000030u) | ((r7 << 4) & 0x00000030u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 33)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 30)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 556));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    r0 = sh_lsl(r2, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08364efc;
L08364ef2:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 229));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083650c0;
L08364efc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = 0x000001B4u;
    r3 = r2 * r3 + r5;
    r1 = r6;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1780));
    r0 = ext_0834aa1a(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 772));
    r0 = (r0 | r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _res = (r0 & 0x000000FFu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08364f2e;
L08364f1c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 556));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 22));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 92));
    r6 = r6 + sh_lsl(r1, 2u);
    r6 = (r6 & ~0xF0000000u);
L08364f2e:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r6;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 556));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 26));
    r3 = 0xFFFFFFFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 21)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 26)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 27)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31));
    r3 = (r3 & 0x00000007u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 33));
    r6 = r6 + sh_lsl(r1, 2u);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x00000007u);
    r6 = (r6 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 22)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 23)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 29)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 33)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 556));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    r2 = sh_lsl(r2, 0x0000001Du);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08364fea;
L08364f86:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 228));
    if (r3 == 0) goto L08364fea;
L08364f8c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31));
    r3 = (r3 | 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 556));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 176));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 556));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 188));
    r3 = r3 + sh_lsl(r2, 2u);
    r3 = (r3 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 556));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 192));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 556));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 188));
    r2 = (r2 & 0x00000007u);
    r3 = (r1 & 0x0000001Fu);
    r2 = (r2 | sh_lsl(r3, 3u));
    r3 = (r1 >> 5) & 0x000000FFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 33));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31)) = (uint8_t)r2;
    r3 = (r3 & ~0x00000007u);
    r3 = (r3 | sh_lsr(r1, 13u));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 33)) = (uint8_t)r3;
L08364fea:
    r3 = 0x1030u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083651e8;
L08364ff6:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
L08364ffa:
    r2 = 0x142460A8u;
    r0 = 0x142423EFu;
    r3 = r3 + sh_lsl(r3, 1u);
    r3 = r3 + sh_lsl(r3, 3u);
    r3 = r3 + r2;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 39)) = (uint16_t)r3;
    r2 = (r2 & ~0x00000001u) | ((r0 << 0) & 0x00000001u);
    r3 = 0x101Cu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    r2 = 0x1424536Cu;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = r3 + r1;
    r3 = (r3 | sh_lsl(r2, 28u));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 35)) = (uint32_t)r3;
    r3 = 0x142453A8u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L0836503c;
L08365036:
    r3 = 0x1031u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
L0836503c:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41)) = (uint8_t)r3;
    r3 = 0x101Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 22));
    { int64_t _d = (int64_t)(r2) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FFu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083651ec;
L0836504e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 24));
    { int64_t _d = (int64_t)(r3) - (0x000000AAu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000AAu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083651ec;
L08365056:
    r2 = 0x1024u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 42));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r2));
    r3 = (r3 & ~0x00000001u) | ((r2 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 42)) = (uint8_t)r3;
    r3 = 0x1034u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 42));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000001u;
    }
    r2 = (r2 & ~0x00000002u) | ((r3 << 1) & 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 42)) = (uint8_t)r2;
L08365080:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 556));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r3 = (r3 >> 5) & 0x00000001u;
    r2 = (r2 & ~0x00000004u) | ((r3 << 2) & 0x00000004u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31)) = (uint8_t)r2;
    r0 = ext_08347d5c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 33));
    r3 = (r3 & ~0x00000008u) | ((r0 << 3) & 0x00000008u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 33)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 556));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    if (r3 == 0) goto L083650ba;
L083650ac:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 56));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 43)) = (uint32_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 60));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 47)) = (uint8_t)r3;
L083650ba:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L083650c0:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 176));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 556));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 188));
    r3 = r3 + sh_lsl(r2, 2u);
    r3 = (r3 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 556));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 192));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 556));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 188));
    r2 = (r2 & 0x00000007u);
    r3 = (r0 & 0x0000001Fu);
    r2 = (r2 | sh_lsl(r3, 3u));
    r3 = (r0 >> 5) & 0x000000FFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 33));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31)) = (uint8_t)r2;
    r3 = (r3 & ~0x00000007u);
    r3 = (r3 | sh_lsr(r0, 13u));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 33)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r1));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0836513e;
L08365118:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 700));
    r3 = (r3 & ~0x00000002u) | ((r2 << 1) & 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 348)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 346));
    r3 = r3 - sh_lsl(r2, 3u);
    r3 = (r3 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 408)) = (uint32_t)r3;
    goto L08364fea;
L0836513e:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 700));
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08365118;
L08365146:
    r9 = 0x0FFFFFFCu;
    r7 = r5 + 0x00000230u;
    r8 = 0x00000001u;
L08365152:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08365118;
L08365156:
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r7 += 4;
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08365198;
L08365160:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 3));
    r3 = (r3 & 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0836519c;
L0836516a:
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r6 + r4;
    r2 = 0xFFFFFFFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 18)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 19)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 21)) = (uint8_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 22)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 23)) = (uint8_t)r2;
L08365182:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 33));
    r2 = r8 << (r6 & 0xFFu);
    r1 = (r3 >> 4) & 0x00000003u;
    r2 = (r2 | r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x00000030u) | ((r2 << 4) & 0x00000030u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 33)) = (uint8_t)r3;
L08365198:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L08365152;
L0836519c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 176));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    *(volatile uint16_t *)((_frame + 964)) = (uint16_t)r3;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10));
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000008u;
    r0 = ext_0834ac54(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 556));
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000018u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_0834ac54(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000008u;
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000018u;
    r1 = (uint32_t)(uintptr_t)(_frame + 960);
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    r0 = ext_0834adb4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 976));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 * r6 + r4;
    r3 = (r3 & r9);
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 18)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 192));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 22)) = (uint16_t)r3;
    goto L08365182;
L083651e2:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r3;
    goto L08364fea;
L083651e8:
    r3 = 0x00000027u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08364ffa;
L083651ec:
    r3 = 0x1024u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 42)) = (uint8_t)r3;
    goto L08365080;
    return r0;
}
