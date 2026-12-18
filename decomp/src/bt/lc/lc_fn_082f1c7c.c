/*
 * lc_fn_082f1c7c -- S865 stock function at 0x082f1c7c.
 *
 * C conversion (Task FA, 2026-12-18) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, full chain, 2026-12-18): standard seeded differential PASS (128 cases, 73 completed); generic directed corpora 144+93 compared, zero failures; bespoke 8 compared, zero failures (CQ corpus + 6 hand cases); block coverage 49/49.
 * The record sat at 30/49 through Tasks EX/EZ2: both phase loops were dark because the seeded corpora never form the caller-frame stack arguments (arg5..arg8 at [SP0+0/4/8/12]) nor the entry objects. The hand cases in verify_ej.py (HAND 0x082f1c7c; the record is FP-declared, the 0x082ec3b8 frame-poke class) form them: phase 1 with [OBJ2+0x1c]==2, table words 0 against bounds 2, field words 3, and the [P5+0x18] table index scanned over the flash table at 0x08336c00 (entry stride 0x6e) whose byte at +0x60 is the multiply-loop count -- idx 14 gives count 1 (the 0x082f1e46 exit), idx 58 count 29 == 1 mod 4 (the 0x082f21d4 dispatch sl==0 arm into the 0x082f1e68 unrolled loop), idx 8 count 4 == 0 mod 4 (sl==3, the 0x082f21e8/2216/2244 arm cascade). Phase 2 is entered directly ([OBJ2+0x1c]!=2): word==7 with [P5+4]==0 takes the 0x082f2102 skip arm; [P5+4]!=0 with unequal words enters the multiply loop, and idx 11 makes the count byte at table+0x2e equal 1 (the 0x082f2044 exit arm).
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>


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
uint32_t lc_fn_082f1c7c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082f1c7c;
L082f1c7c:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = r11;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r1 = *(volatile uint32_t *)((_frame + 1024));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 96));
    if (r3 == 0) goto L082f1cac;
L082f1c90:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    if (r4 == 0) goto L082f1cd2;
L082f1c94:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 92));
    r5 = (r2 & 0x00000001u);
    r6 = 0x00000002u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r6;
    r7 = 0x08336B3Cu;
    r3 = 0x08336378u;
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = r7;
    }
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    goto L082f1ce8;
L082f1cac:
    r4 = *(volatile uint32_t *)((_frame + 1024));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    if (r0 == 0) goto L082f1ce0;
L082f1cb2:
    r6 = *(volatile uint32_t *)((_frame + 960));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 92));
    r8 = (r7 & 0x00000001u);
    r9 = 0x00000001u;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r9;
    r3 = 0x08336B58u;
    r1 = 0x08336394u;
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = r3;
    }
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r1;
    goto L082f1ce8;
L082f1cd2:
    r10 = 0x00000002u;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r10;
    r0 = 0x08335AE0u;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r0;
    goto L082f1ce8;
L082f1ce0:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r2;
    r5 = 0x08335AFCu;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r5;
L082f1ce8:
    r4 = *(volatile uint32_t *)((_frame + 960));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f1f50;
L082f1cf2:
    r0 = *(volatile uint32_t *)((_frame + 1024));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    r2 = 0x08336C00u;
    r6 = 0x0000006Eu;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r6 * r5 + r2;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r7;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r1;
    r3 = *(volatile uint32_t *)((_frame + 948));
    r0 = r3 + 0x00000054u;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r0;
    { uint64_t _s = (uint64_t)(r4) + (0x0000004Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000004Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r1;
    r5 = *(volatile uint32_t *)((_frame + 972));
    r2 = r5 - sh_lsl(r1, 2u);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r6;
    r12 = *(volatile uint32_t *)((_frame + 1024));
L082f1d22:
    r11 = *(volatile uint32_t *)((_frame + 984));
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r11 + 4));
    r0 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r11 = (uint32_t)_ea;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r11;
    r8 = r0 + sh_lsl(r0, 1u);
    r9 = *(volatile uint32_t *)((_frame + 936));
    r7 = *(volatile uint32_t *)((_frame + 988));
    r10 = r9 - r7;
    r10 = r10 + r8;
    r1 = *(volatile uint32_t *)((_frame + 972));
    r5 = r1 + sh_lsl(r10, 2u);
    r11 = r0 + 0x00000060u;
    r9 = *(volatile uint32_t *)((_frame + 980));
    r11 = r11 + r9;
    r3 = r9 + sh_lsl(r0, 1u);
    r7 = r3 + 0x00000044u;
    r10 = *(volatile uint32_t *)((_frame + 1032));
    r4 = r10 + sh_lsl(r8, 2u);
    r2 = *(volatile uint32_t *)((_frame + 936));
    r3 = r4 + sh_lsl(r2, 2u);
    { int64_t _d = (int64_t)(r0) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000004u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(volatile uint32_t *)((_frame + 976));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r6 = 0x00000000u;
    }
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r6;
    r8 = *(volatile uint32_t *)((_frame + 968));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 132));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 144)) = (uint32_t)r4;
    r8 = *(volatile uint32_t *)((_frame + 964));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + -4));
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L082f1f28;
L082f1d88:
    { uint64_t _s = (uint64_t)(r5) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r4 = r3 + 0x0000000Cu;
    { int64_t _d = (int64_t)(r7) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000002u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r3 = *(volatile uint32_t *)((_frame + 1036));
    r6 = r3 + sh_lsl(r0, 2u);
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r6;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r11 - r0;
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r1;
L082f1da0:
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r7 + 2));
    r2 = *(volatile uint16_t *)(((uint8_t *)_ea));
    r7 = (uint32_t)_ea;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r2;
    r9 = *(volatile uint32_t *)((_frame + 932));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + r0));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + -12));
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f1dbc;
L082f1db6:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 4));
    if (r2 == 0) goto L082f1dd0;
L082f1dbc:
    r2 = *(volatile uint32_t *)((_frame + 940));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + r6));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f1f16;
L082f1dc6:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 4));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f1f16;
L082f1dd0:
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -12));
    { int64_t _d = (int64_t)(r10) - (0x80000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x80000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f1f16;
L082f1ddc:
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r9 = *(volatile uint32_t *)((_frame + 956));
    }
    if ((fZ || (fN != fV))) {
        r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + (r3 << 2)));
    }
    if ((!fZ && (fN == fV))) {
        r3 = 0x20007FFFu;
    }
    r1 = (uint32_t)((int32_t)(r1 << 24) >> 24);
    r2 = *(volatile uint32_t *)((_frame + 944));
    r10 = r10 + r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -12)) = (uint32_t)r10;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 144)) = (uint32_t)r10;
    r9 = *(volatile uint32_t *)((_frame + 928));
    r11 = *(volatile uint32_t *)((_frame + 936));
    r10 = r11 + (uint32_t)(int32_t)(int16_t)(r9 & 0xFFFFu);
    r9 = *(volatile uint32_t *)((_frame + 952));
    r2 = r9 + sh_lsl(r10, 2u);
    r11 = r1 + 0xFFFFFFFFu;
    r10 = (r11 & 0x00000003u);
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += 24;
    r11 = (uint32_t)(((int64_t)(int32_t)r9 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -24)) = (uint32_t)r11;
    r9 = (uint32_t)(((int64_t)(int32_t)r9 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 2280)) = (uint32_t)r9;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -12));
    r11 = (uint32_t)(((int64_t)(int32_t)r9 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -12)) = (uint32_t)r11;
    r9 = (uint32_t)(((int64_t)(int32_t)r9 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 2292)) = (uint32_t)r9;
    { uint64_t _s = (uint64_t)(r2) + (0x00000018u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000018u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = _res;
    if (!fZ) goto L082f21d4;
L082f1e46:
    goto L082f1f16;
L082f1e68:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -24));
    r10 = (uint32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -24)) = (uint32_t)r10;
    r1 = (uint32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 2280)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -12));
    r11 = (uint32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -12)) = (uint32_t)r11;
    r1 = (uint32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 2292)) = (uint32_t)r1;
    r9 = r9 + 0xFFFFFFFFu;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += 24;
    r10 = (uint32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -24)) = (uint32_t)r10;
    r1 = (uint32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 2280)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -12));
    r11 = (uint32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -12)) = (uint32_t)r11;
    r1 = (uint32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 2292)) = (uint32_t)r1;
    r1 = r2;
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 24;
    r11 = (uint32_t)(((int64_t)(int32_t)r10 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -24)) = (uint32_t)r11;
    r10 = (uint32_t)(((int64_t)(int32_t)r10 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 2280)) = (uint32_t)r10;
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -12));
    r11 = (uint32_t)(((int64_t)(int32_t)r10 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -12)) = (uint32_t)r11;
    r10 = (uint32_t)(((int64_t)(int32_t)r10 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 2292)) = (uint32_t)r10;
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 24));
    r11 = (uint32_t)(((int64_t)(int32_t)r10 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 24)) = (uint32_t)r11;
    r10 = (uint32_t)(((int64_t)(int32_t)r10 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 2328)) = (uint32_t)r10;
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 36));
    r11 = (uint32_t)(((int64_t)(int32_t)r10 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 36)) = (uint32_t)r11;
    r10 = (uint32_t)(((int64_t)(int32_t)r10 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 2340)) = (uint32_t)r10;
    { uint64_t _s = (uint64_t)(r2) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r9) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000003u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = _res;
    if (!fZ) goto L082f1e68;
L082f1f16:
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + -4));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L082f1da0;
L082f1f28:
    r8 = *(volatile uint32_t *)((_frame + 936));
    r9 = r8 + 0x00000001u;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r9;
    r2 = *(volatile uint32_t *)((_frame + 964));
    { uint64_t _s = (uint64_t)(r2) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r7;
    r1 = *(volatile uint32_t *)((_frame + 968));
    { uint64_t _s = (uint64_t)(r1) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r0;
    r5 = r9;
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f1d22;
L082f1f48:
    r4 = *(volatile uint32_t *)((_frame + 976));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f2126;
L082f1f50:
    r6 = *(volatile uint32_t *)((_frame + 960));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56));
    r12 = *(volatile uint32_t *)((_frame + 1024));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 24));
    r3 = 0x0000006Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = r3 * r4 + r5;
    r6 = 0x08336C00u;
    r11 = r11 + r6;
    r8 = r11 + 0x0000002Eu;
    r1 = sh_lsl(r5, 0x00000002u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r7 = *(volatile uint32_t *)((_frame + 1028));
    r9 = r7 + r1;
    r0 = sh_lsl(r4, 3u) - r4;
    r10 = sh_lsl(r0, 3u) - r4;
    r10 = r10 + r5;
    r4 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r6 + (r10 << 1))));
    r12 = *(volatile uint32_t *)((_frame + 952));
    r11 = r12 + sh_lsl(r4, 2u);
    r3 = r11 + 0x00000900u;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r6 = *(volatile uint32_t *)((_frame + 972));
    r6 = r6 + r1;
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r6;
    r7 = *(volatile uint32_t *)((_frame + 948));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 56));
    { int64_t _d = (int64_t)(r5) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r0)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L082f2126;
L082f1f9e:
    r7 = r9 + 0x00000004u;
    r9 = *(volatile uint32_t *)((_frame + 1036));
    r9 = r9 + r1;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r9;
    r12 = 0x00000000u;
    r2 = r8 - r5;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r2;
L082f1fb6:
    r8 = *(volatile uint32_t *)((_frame + 936));
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r5));
    r6 = (uint32_t)((int32_t)(r8 << 24) >> 24);
    r1 = *(volatile uint32_t *)((_frame + 932));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + r12));
    { int64_t _d = (int64_t)(r0) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000007u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f1fd2;
L082f1fcc:
    r4 = *(volatile uint32_t *)((_frame + 1024));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    if (r3 == 0) goto L082f1fee;
L082f1fd2:
    r10 = *(volatile uint32_t *)((_frame + 940));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + r12));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f2102;
L082f1fe0:
    r9 = *(volatile uint32_t *)((_frame + 1024));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f2102;
L082f1fee:
    { int64_t _d = (int64_t)(r0) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000007u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r1 = *(volatile uint32_t *)((_frame + 956));
    }
    if ((fZ || (fN != fV))) {
        r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + (r0 << 2)));
    }
    if ((!fZ && (fN == fV))) {
        r3 = 0x20007FFFu;
    }
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + -4));
    r0 = *(volatile uint32_t *)((_frame + 944));
    r1 = r1 + r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + -4)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 84)) = (uint32_t)r1;
    r10 = r11;
    r1 = *(volatile uint32_t *)((_frame + 928));
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r0 = (r4 & 0x00000003u);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r10 += 8;
    r9 = (uint32_t)(((int64_t)(int32_t)r2 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + -8)) = (uint32_t)r9;
    r4 = (uint32_t)(((int64_t)(int32_t)r2 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r4;
    r1 += 8;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + -4));
    r9 = (uint32_t)(((int64_t)(int32_t)r2 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + -4)) = (uint32_t)r9;
    r4 = (uint32_t)(((int64_t)(int32_t)r2 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -4)) = (uint32_t)r4;
    r2 = r10 + 0x00000008u;
    { uint64_t _s = (uint64_t)(r1) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    if (!fZ) goto L082f212e;
L082f2044:
    goto L082f20f2;
L082f2046:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -8));
    r4 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -8)) = (uint32_t)r4;
    r0 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -8)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -4));
    r4 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -4)) = (uint32_t)r4;
    r0 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -4)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += 8;
    r4 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -8)) = (uint32_t)r4;
    r0 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r0;
    r1 += 8;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -4));
    r4 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -4)) = (uint32_t)r4;
    r0 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -4)) = (uint32_t)r0;
    r0 = r2;
    r4 = r1;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r0 += 8;
    r10 = (uint32_t)(((int64_t)(int32_t)r9 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + -8)) = (uint32_t)r10;
    r9 = (uint32_t)(((int64_t)(int32_t)r9 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r9;
    r4 += 8;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + -4));
    r10 = (uint32_t)(((int64_t)(int32_t)r9 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + -4)) = (uint32_t)r10;
    r0 = (uint32_t)(((int64_t)(int32_t)r9 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4)) = (uint32_t)r0;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r10 = (uint32_t)(((int64_t)(int32_t)r9 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint32_t)r10;
    r9 = (uint32_t)(((int64_t)(int32_t)r9 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 8)) = (uint32_t)r9;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 12));
    r10 = (uint32_t)(((int64_t)(int32_t)r9 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 12)) = (uint32_t)r10;
    r4 = (uint32_t)(((int64_t)(int32_t)r9 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 12)) = (uint32_t)r4;
    { uint64_t _s = (uint64_t)(r2) + (0x00000018u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000018u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000018u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000018u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    if (!fZ) goto L082f2046;
L082f20f2:
    r3 = (uint32_t)((int32_t)(r8 << 24) >> 24);
    r2 = sh_lsl(r3, 0x00000003u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r11 = r11 + r2;
    r1 = *(volatile uint32_t *)((_frame + 928));
    r1 = r1 + r2;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r1;
    goto L082f2110;
L082f2102:
    r2 = sh_lsl(r6, 0x00000003u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r11 = r11 + r2;
    r8 = *(volatile uint32_t *)((_frame + 928));
    r8 = r8 + r2;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r8;
L082f2110:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r12 = r12 + 0x00000004u;
    { uint64_t _s = (uint64_t)(r7) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r8 = *(volatile uint32_t *)((_frame + 948));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 56));
    { int64_t _d = (int64_t)(r6) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r5)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L082f1fb6;
L082f2126:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    r11 = *(uint32_t *)(_frame + 1020);
    return r0;
L082f212e:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f2046;
L082f2132:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f2196;
L082f2136:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f2168;
L082f213a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -8));
    r4 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -8)) = (uint32_t)r4;
    r0 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -8)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -4));
    r4 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -4)) = (uint32_t)r4;
    r0 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -4)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
L082f2168:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -8));
    r4 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -8)) = (uint32_t)r4;
    r0 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -8)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -4));
    r4 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -4)) = (uint32_t)r4;
    r0 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -4)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
L082f2196:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -8));
    r4 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -8)) = (uint32_t)r4;
    r0 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -8)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -4));
    r4 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -4)) = (uint32_t)r4;
    r0 = (uint32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -4)) = (uint32_t)r0;
    { uint64_t _s = (uint64_t)(r2) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    if (!fZ) goto L082f2046;
L082f21c8:
    goto L082f20f2;
L082f21d4:
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f1e68;
L082f21dc:
    { int64_t _d = (int64_t)(r10) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000001u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f2244;
L082f21e2:
    { int64_t _d = (int64_t)(r10) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000002u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f2216;
L082f21e8:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -24));
    r10 = (uint32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -24)) = (uint32_t)r10;
    r1 = (uint32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 2280)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -12));
    r11 = (uint32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -12)) = (uint32_t)r11;
    r1 = (uint32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 2292)) = (uint32_t)r1;
    r9 = r9 + 0xFFFFFFFFu;
    { uint64_t _s = (uint64_t)(r2) + (0x00000018u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000018u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
L082f2216:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -24));
    r10 = (uint32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -24)) = (uint32_t)r10;
    r1 = (uint32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 2280)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -12));
    r11 = (uint32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -12)) = (uint32_t)r11;
    r1 = (uint32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 2292)) = (uint32_t)r1;
    r9 = r9 + 0xFFFFFFFFu;
    { uint64_t _s = (uint64_t)(r2) + (0x00000018u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000018u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
L082f2244:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -24));
    r10 = (uint32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -24)) = (uint32_t)r10;
    r1 = (uint32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 2280)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -12));
    r11 = (uint32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r3 >> 16)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -12)) = (uint32_t)r11;
    r1 = (uint32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r3 & 0xFFFFu)) >> 16);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 2292)) = (uint32_t)r1;
    { uint64_t _s = (uint64_t)(r2) + (0x00000018u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000018u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r9) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000001u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = _res;
    if (!fZ) goto L082f1e68;
L082f2276:
    goto L082f1f16;
    return r0;
}
