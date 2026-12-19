/*
 * app_fn_082e2d50 -- S865 stock function at 0x082e2d50.
 *
 * C conversion (Task FI2, 2026-12-19) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (verify_ej.py, full chain, fresh Task FI2 run,
 * 2026-12-19): standard seeded differential PASS (128 cases,
 * under the frame-relativization declaration below);
 * generic directed corpora 148+96 compared, zero failures;
 * bespoke formed corpus 1 compared, zero failures; block
 * coverage 18/18 (full).
 * This record carried the win_00000000 signature (Task FH
 * section 6). Task FI's minimisation cleared the generator
 * for it; Task FI2's first re-run showed std passing under
 * one remaining gated difference — a single word at
 * [r5+4], an sp-derived pointer stored through an
 * abstracted callee, differing by the constant frame
 * delta 0x428 with SP identical — the Task DY
 * frame-relativization class, declared for this record
 * (vdz.RELATIVIZE) rather than treated as a divergence.
 * The last 3 blocks (0x082e2eca, 0x082e2ef8, 0x082e2f00)
 * sit in the second loop behind two callee-shaped gates:
 * [sp+0x40] is written only by ext_0830a240 through its
 * r2 out-pointer (stays 0 under plain abstraction, so
 * the bls at 0x082e2ec0 never lands), and the
 * 0x082e2ef8 gate compares ext_0830a310's return against
 * a residue bound. The bespoke case models both callees
 * (a 0x1000 store through r2; return 247 — the value a
 * trace probe of the original under the formed case
 * shows satisfying the gate) over a formed entry struct.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309230(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083092a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309420(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309660(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309880(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309b10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309f80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a240(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a310(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_082e2d50(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082e2d50;
L082e2d50:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r4 = 0x04026C30u;
    r5 = r5 + r0;
    r3 = 0x00000170u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -2));
    r8 = r2 - 0x00000005u;
    r8 = r8 & 0xFFu;
    r3 = r3 * r8 + r4;
    r1 = 0x15E4u;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 7));
    r7 = sh_lsl(r7, 0x00000006u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r7 = (r7 & 0x00000040u);
    r7 = (r7 | r2);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x1654u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r2));
    r2 = sh_lsl(r2, 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r9 = r0;
    r7 = r7 & 0xFFu;
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r2;
    if (r1 == 0) goto L082e2dba;
L082e2d98:
    r2 = 0x0271u;
    r2 = r1 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x04E1u;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x1658u;
    if ((fC && !fZ)) goto L082e2db0;
L082e2daa:
    r2 = 0x04E2u;
    goto L082e2db8;
L082e2db0:
    r0 = 0x09C4u;
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082e2daa;
L082e2db8:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1)) = (uint32_t)r2;
L082e2dba:
    r3 = 0x00000170u;
    r3 = r3 * r8 + r4;
    r2 = 0x1658u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r2));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e2ec6;
L082e2dcc:
    r6 = sh_lsl(r1, 0x00000001u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = 0x0271u;
    r6 = r3 ? (r6 / r3) : 0;
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r6 = r6 & 0xFFFFu;
L082e2dda:
    r3 = 0x142451B4u;
    r11 = 0x142451BCu;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r1 = r1 + 0x00000139u;
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r6 = r3 << (0x00000001u & 0xFFu);
    }
    r2 = 0x00000001u;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = 0x0271u;
    }
    if ((fC && !fZ)) {
        r6 = (uint32_t)(r3 == 0 ? 0 : ((int32_t)r6 == (-2147483647 - 1) && (int32_t)r3 == -1) ? (-2147483647 - 1) : (int32_t)r6 / (int32_t)r3);
    }
    if ((fC && !fZ)) {
        r6 = r6 & 0xFFFFu;
    }
    r0 = r2;
    r1 = 0x060D1C8Au;
    r3 = r6;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r11 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r11 + 4);
    r3 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000030u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 4) = r1;
    r3 = 0x00000170u;
    r4 = r3 * r8 + r4;
    r3 = r4 + 0x00001600u;
    { uint64_t _s = (uint64_t)(r3) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r2 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000020u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = r1;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 10));
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = 0x1654u;
    r3 = (uint32_t)((int32_t)(r3 << 16) >> 16);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + r1));
    r1 = *(volatile uint32_t *)((_frame + 944));
    r0 = sh_lsl(r0, 0x00000002u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r0 * r3 + r1;
    r3 = (r3 & ~0xF0000000u);
    r0 = r2;
    r1 = r10 + 0x0000006Cu;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r0 = ext_083092a0(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000020u;
    r1 = r11 - 0x00000008u;
    r0 = r2;
    r0 = ext_08309b10(r0, r1, r2, r3);
    r2 = r6 & 0xFFu;
    r11 = r2 + 0x00000003u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r2;
    r11 = r11 & 0xFFu;
L082e2e6a:
    r2 = r3 & 0xFFu;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r2;
    r1 = *(volatile uint32_t *)((_frame + 928));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082e2f36;
L082e2e76:
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 928));
    r1 = *(volatile uint32_t *)((_frame + 944));
    r4 = r5 + sh_lsl(r3, 1u);
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000038u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r2 = r2 + r1;
    r1 = (r2 & ~0xF0000000u);
    r2 = (r2 & 0x00000003u);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r1;
    r1 = sh_lsl(r2, 5u) - r2;
    r2 = r2 + sh_lsl(r1, 2u);
    r2 = r2 + sh_lsl(r2, 2u);
    *(volatile uint16_t *)((_frame + 972)) = (uint16_t)r2;
    r2 = 0x142451B4u;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 18));
    r2 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000030u;
    r1 = sh_lsl(r1, 0x00000002u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_08309660(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000040u;
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000020u;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000030u;
    r0 = ext_0830a240(r0, r1, r2, r3);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r4 = *(volatile uint32_t *)((_frame + 976));
    r3 = *(volatile uint32_t *)((_frame + 940));
    { uint64_t _s = (uint64_t)(r2) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r1) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r4)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082e2eca;
L082e2ec2:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L082e2e6a;
L082e2ec6:
    r6 = 0x00000006u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082e2dda;
L082e2eca:
    r1 = *(volatile uint32_t *)((_frame + 932));
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r4) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r2)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r4 = r1 ? (r2 / r1) : 0;
    r4 = r2 - r1 * r4;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r4 = r4 & 0xFFu;
    { int64_t _d = (int64_t)(r4) - (r11);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r11)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r4 = r4 - r11;
    }
    if (fC) {
        r4 = r4 & 0xFFu;
    }
    if (!fC) {
        r4 = 0x00000000u;
    }
    r1 = *(volatile uint32_t *)((_frame + 936));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0830a310(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000FFu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 940));
    if (fZ) goto L082e2ec2;
L082e2ef8:
    { int64_t _d = (int64_t)(r0) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r4)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r4 = r4 & 0xFFu;
    { int64_t _d = (int64_t)(r4) - (r11);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r11)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082e2ec2;
L082e2f00:
    r3 = *(volatile uint32_t *)((_frame + 960));
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = (r3 & ~0xF0000000u);
    r3 = (r3 & 0x00000003u);
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r2 = sh_lsl(r3, 5u) - r3;
    r3 = r3 + sh_lsl(r2, 2u);
    r3 = r3 + sh_lsl(r3, 2u);
    *(volatile uint16_t *)((_frame + 956)) = (uint16_t)r3;
    r3 = 0x0271u;
    r3 = r6 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_asr(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    r2 = 0x142451B4u;
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    r0 = r7;
    r0 = ext_08309420(r0, r1, r2, r3);
L082e2f36:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r2 = *(volatile uint32_t *)((_frame + 928));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e2f5e;
L082e2f3e:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 916)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 916)) + 4) = r0;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r2 = 0x0271u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r2 = r6 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r7;
    r2 = (r2 >> 1) & 0x0000FFFFu;
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    r0 = ext_08309230(r0, r1, r2, r3);
L082e2f5e:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 18));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 10));
    r3 = r3 + r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = 0x04026C30u;
    r1 = 0x00000170u;
    r8 = r1 * r8 + r2;
    r2 = 0x1654u;
    r1 = *(volatile uint32_t *)((_frame + 944));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + r2));
    r2 = sh_lsl(r2, 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r2 * r3 + r1;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    r3 = (r3 & ~0xF0000000u);
    r2 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    r1 = sh_lsl(r1, 0x00000002u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000020u;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r0 = ext_08309660(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000020u;
    r0 = ext_08309f80(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 10));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 18));
    r3 = r3 + r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2)) = (uint16_t)r3;
    r0 = r9;
    r0 = ext_08309880(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
