/*
 * app_fn_0824ff04 -- S865 stock function at 0x0824ff04.
 *
 * C conversion (Task FD, 2026-12-18) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (verify_ej.py, full chain, fresh Task FD run,
 * 2026-12-18): standard seeded differential PASS (128 cases);
 * generic directed corpora 148+96 compared, zero failures;
 * bespoke 69 compared, zero failures; block coverage 124/124.
 * The function is a 17-arm opcode dispatcher (TBH on entry
 * r1) over an out-struct (entry r0), a key/code operand
 * (entry r2) and a pointer operand (entry r3). Task FC formed
 * the entry layer of arm 2 (the halfword-code dispatch).
 * Task FD closed the remaining 69 blocks by per-arm
 * choreography (HAND builders _cases_0824ff04 +
 * _cases_0824ff04_fd in verify_ej.py), the FA2 method: arm
 * 2's clamp arm via ext_08253238 returning a formed object
 * whose word is 0x18, its 0x34/0x0a sub-arms via
 * ext_082505b8 / ext_0821abdc returning 0; arm 6's key
 * dispatch (pool keys 0xf8122003 / +2 / 0xf8112000) with
 * formed field bytes; arm 7 (entry r2 == pool key
 * 0xf8210002) via the ext_08221b84 mode word (0 / 0x10 /
 * 0x20) crossed with the [r3+8] / [r3+0xc] flag fields;
 * arm 16 via ext_08255704 stack out-params written through
 * its pointer arguments (sub-dispatch values 0x38 / 0x20 /
 * 0x23 / 0x44 / 0x4d / 0x3d) crossed with per-occurrence
 * returns of ext_08221600, ext_08250a40 and
 * ext_08221b84.
 * Callees are external symbols (ext_*), resolved by the
 * link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820cb74(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e358(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821abdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221600(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823c764(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082406d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824079c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082494f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08249534(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824dc80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824ec68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082505b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08250644(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08250698(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082506ea(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08250840(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08250874(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082508e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825091c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08250a40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08251a5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08253238(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08253252(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825327c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082536b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082556fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255704(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256ac0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256c62(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256c68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256c6e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256c74(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t app_fn_0824ff04(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0824ff04;
L0824ff04:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r4 = r2;
    r5 = r3;
    { int64_t _d = (int64_t)(r1) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000010u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0824ff90;
L0824ff12:
    switch (r1) {
    case 0: goto L0824ff38;
    case 1: goto L08250310;
    case 2: goto L0824ff64;
    case 3: goto L0824ff90;
    case 4: goto L082502e4;
    case 5: goto L0824ff90;
    case 6: goto L082500d4;
    case 7: goto L08250234;
    case 8: goto L0824ff90;
    case 9: goto L0824ff90;
    case 10: goto L0824ff90;
    case 11: goto L0824ff90;
    case 12: goto L0824ff90;
    case 13: goto L0824ff90;
    case 14: goto L0824ff90;
    case 15: goto L0824ff90;
    case 16: goto L0825035c;
    default: return r0; }
L0824ff38:
    if (r2 != 0) goto L0824ff60;
L0824ff3a:
    r0 = 0x1423AFD0u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r0;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint8_t)r4;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint16_t)r4;
    r0 = ext_0825327c(r0, r1, r2, r3);
    r1 = 0x0824FE81u;
    r0 = r4;
    r0 = ext_0824dc80(r0, r1, r2, r3);
    r0 = 0x0824FEC5u;
    r0 = ext_08249534(r0, r1, r2, r3);
L0824ff60:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0825028a;
L0824ff64:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000024u;
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000020u;
    r0 = ext_08251a5c(r0, r1, r2, r3);
    if (r5 == 0) goto L0824ff94;
L0824ff70:
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
L0824ff72:
    { int64_t _d = (int64_t)(r5) - (0x00000023u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000023u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824fffa;
L0824ff76:
    if ((fC && !fZ)) goto L0824ffae;
L0824ff78:
    { int64_t _d = (int64_t)(r5) - (0x00000021u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000021u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0824ffa4;
L0824ff7c:
    { int64_t _d = (int64_t)(r5) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000001Fu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0824fffa;
L0824ff80:
    r3 = r5 - 0x0000000Au;
    r3 = r3 & 0xFFFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x00000000u;
    if ((!fC || fZ)) goto L08250094;
L0824ff90:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0825028a;
L0824ff94:
    r1 = *(volatile uint8_t *)((_frame + 980));
    r0 = *(volatile uint8_t *)((_frame + 976));
    r0 = ext_082536b0(r0, r1, r2, r3);
    r5 = r0;
    goto L0824ff72;
L0824ffa4:
    { int64_t _d = (int64_t)(r5) - (0x00000022u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000022u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824ff90;
L0824ffa8:
    r0 = ext_08256c62(r0, r1, r2, r3);
    goto L0824ff60;
L0824ffae:
    { int64_t _d = (int64_t)(r5) - (0x00000034u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000034u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08250068;
L0824ffb2:
    r3 = r5 - 0x00000212u;
    r3 = r3 & 0xFFFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0824ff90;
L0824ffbc:
    r0 = ext_08253238(r0, r1, r2, r3);
    r3 = 0x0212u;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    if (!fZ) goto L082500d0;
L0824ffcc:
    { uint64_t _s = (uint64_t)(r6) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L0824ffce:
    { int64_t _d = (int64_t)(r4) - (0x00000018u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000018u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r4 = 0x00000018u;
    }
    r3 = ~0x00000063u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r4 = r3;
    }
    { int64_t _d = (int64_t)(r6) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r4)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08250018;
L0824ffe2:
    r0 = r4;
    r0 = ext_08253252(r0, r1, r2, r3);
    r1 = 0x060AB20Cu;
    *(volatile uint32_t *)((_frame + 944)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r0;
    r3 = r6;
    r0 = 0x08339008u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0824ff60;
L0824fffa:
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825001e;
L08250002:
    { int64_t _d = (int64_t)(r5) - (0x00000023u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000023u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = 0x00000023u;
    }
    if (!fZ) {
        r1 = 0x00000020u;
    }
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082556fc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824ff60;
L08250014:
    { int64_t _d = (int64_t)(r5) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000020u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824ff60;
L08250018:
    r0 = ext_08256c74(r0, r1, r2, r3);
    goto L0824ff60;
L0825001e:
    { int64_t _d = (int64_t)(r5) - (0x00000023u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000023u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r4 = 0x00000001u;
    }
    r0 = 0x08339008u;
    r1 = 0x060AB17Bu;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08250a40(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824ff60;
L0825003c:
    { int64_t _d = (int64_t)(r5) - (0x00000023u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000023u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint8_t)r4;
    r0 = 0x00000000u;
    if (fZ) goto L08250054;
L08250046:
    r1 = 0x08250E79u;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r0;
    r3 = r6;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082406d0(r0, r1, r2, r3);
    goto L0824ff60;
L08250054:
    *(volatile uint32_t *)((_frame + 952)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r0;
    *(volatile uint32_t *)((_frame + 944)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r0;
    r3 = 0x0000000Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0824079c(r0, r1, r2, r3);
    goto L0824ff60;
L08250068:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 987)) = (uint32_t)r3;
    r0 = ext_08250644(r0, r1, r2, r3);
    *(volatile uint8_t *)((_frame + 990)) = (uint8_t)r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000028u;
    r0 = ext_082505b8(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_08256c68(r0, r1, r2, r3);
    if (r4 == 0) goto L08250090;
L08250086:
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000028u;
L08250088:
    r0 = 0xF8120004u;
L0825008a:
    r0 = ext_0820cb74(r0, r1, r2, r3);
    goto L0824ff60;
L08250090:
    r1 = r4;
    goto L08250088;
L08250094:
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000028u;
    *(volatile uint32_t *)((_frame + 984)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r4;
    r0 = ext_0821abdc(r0, r1, r2, r3);
    if (r0 != 0) goto L082500ac;
L082500a2:
    r4 = *(volatile uint8_t *)((_frame + 994));
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r4) + (r2) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082500ac:
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r6 + 9)));
    if (r3 != 0) goto L082500b8;
L082500b2:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824ff90;
L082500b8:
    r1 = 0x060AB1C4u;
    r0 = 0x08339008u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0xF8120014u;
    r3 = 0xF8120015u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r5) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000000Au)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = r3;
    }
    goto L0825008a;
L082500d0:
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L0824ffce;
L082500d4:
    r3 = 0xF8122003u;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08250178;
L082500dc:
    { uint64_t _s = (uint64_t)(r3) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082501c2;
L082500e2:
    r3 = 0xF8112000u;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824ff90;
L082500ea:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082501a4;
L082500ee:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x060AB2A7u;
    r0 = 0x08339008u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082501a4;
L08250104:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4)) = (uint16_t)r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    if (r3 != 0) goto L08250116;
L0825010c:
    r2 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r4 + 9)));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000040u;
    }
L08250116:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint16_t)r3;
    r0 = ext_08250698(r0, r1, r2, r3);
    r5 = r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r0 = ext_08250698(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000021u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000021u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082501a4;
L08250128:
    { int64_t _d = (int64_t)(r0) - (0x00000021u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000021u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082501a4;
L0825012c:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082501a4;
L08250132:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x08250A9Du;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint8_t)r3;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r0;
    r0 = ext_082406d0(r0, r1, r2, r3);
    r0 = ext_08250874(r0, r1, r2, r3);
    r5 = r0;
    r0 = ext_0824ec68(r0, r1, r2, r3);
    r1 = 0x060AB302u;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r0;
    r4 = r0;
    r3 = r5;
    r0 = 0x08339008u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082501a4;
L08250160:
    if (r4 != 0) goto L082501a4;
L08250162:
    r3 = 0x1770u;
    *(volatile uint32_t *)((_frame + 952)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 944)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r4;
    r3 = 0x0000003Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r5;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    goto L082501bc;
L08250178:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r2;
    r1 = 0x060AB25Eu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824ff90;
L08250192:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8)) = (uint8_t)r0;
    if (r0 == 0) goto L082501ae;
L08250196:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x08250E79u;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r0;
    r3 = r7;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082406d0(r0, r1, r2, r3);
L082501a4:
    r1 = 0x0824FEC5u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082494f8(r0, r1, r2, r3);
    goto L0824ff90;
L082501ae:
    *(volatile uint32_t *)((_frame + 952)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r0;
    *(volatile uint32_t *)((_frame + 944)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r0;
    r3 = 0x0000000Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082501bc:
    r0 = ext_0824079c(r0, r1, r2, r3);
    goto L082501a4;
L082501c2:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082501a4;
L082501c6:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 9));
    r1 = 0x060AB35Cu;
    r0 = 0x08339008u;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x00000001u;
    }
    if (!fZ) {
        r2 = 0x000000FFu;
    }
    r3 = r3 + r2;
    r3 = (uint32_t)((int32_t)(r3 << 24) >> 24);
    r3 = (r3 & ~sh_asr(r3, 31u));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 9)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L082501a4;
L08250234:
    r0 = ext_08221b84(r0, r1, r2, r3);
    r3 = 0xF8210002u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    if (!fZ) goto L0824ff90;
L08250242:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824ff90;
L08250248:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824ff90;
L08250250:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r0 = (r0 & 0x00000002u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825028e;
L0825025a:
    r3 = sh_lsl(r2, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08250270;
L0825025e:
    r0 = ext_0823c764(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 10)) = (uint8_t)r3;
    r1 = 0xFFFFu;
    r0 = ext_08250840(r0, r1, r2, r3);
L08250270:
    _res = (r7 & 0x000000BFu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082502b2;
L08250276:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r4 = (r0 & 0x00000100u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    if (fZ) goto L082502a2;
L08250280:
    r0 = (r0 & 0x00000100u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824ff90;
L08250288:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 11)) = (uint8_t)r0;
L0825028a:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0825028e:
    r2 = (r2 & 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08250270;
L08250294:
    r1 = 0x060AB395u;
    r0 = 0x08339008u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 10)) = (uint8_t)r2;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08250270;
L082502a2:
    r5 = sh_lsl(r0, 0x00000017u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0824ff90;
L082502a8:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 11)) = (uint8_t)r3;
    r0 = ext_082508e4(r0, r1, r2, r3);
    goto L0824ff90;
L082502b2:
    { int64_t _d = (int64_t)(r7) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000020u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082502bc;
L082502b6:
    { int64_t _d = (int64_t)(r7) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000010u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824ff90;
L082502bc:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r4 = sh_lsl(r3, 0x00000017u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082502cc;
L082502c2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r0 = sh_lsl(r3, 0x00000017u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = 0x00000001u;
    }
    if (fN) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 11)) = (uint8_t)r3;
    }
L082502cc:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r1 = sh_lsl(r3, 0x00000017u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0824ff90;
L082502d4:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r0 = (r0 & 0x00000100u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824ff90;
L082502de:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 11)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint8_t)r0;
    goto L0825028a;
L082502e4:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824ff90;
L082502ec:
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824ff90;
L082502f2:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    { int64_t _d = (int64_t)(r7) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r5)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824ff90;
L082502fa:
    r0 = ext_081fdb00(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824ff90;
L08250304:
    r1 = r7;
    r0 = r5;
    r0 = ext_08250840(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r5;
    goto L0824ff90;
L08250310:
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824ff90;
L08250316:
    _res = (r5 & 0x000000FFu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824ff90;
L0825031e:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_08250698(r0, r1, r2, r3);
    r5 = r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r0 = ext_08250698(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000021u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000021u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825034a;
L08250332:
    { int64_t _d = (int64_t)(r0) - (0x00000021u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000021u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825034a;
L08250336:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    if (r0 != 0) goto L0825034a;
L0825033a:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint8_t)r3;
    r1 = 0x08250A9Du;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r0;
    r3 = r4;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082406d0(r0, r1, r2, r3);
L0825034a:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0823c764(r0, r1, r2, r3);
    r1 = 0xFFFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r0;
    r0 = ext_08250840(r0, r1, r2, r3);
    goto L0824ff90;
L0825035c:
    r0 = ext_08221b84(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (0x00000053u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000053u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    if (!fZ) goto L0824ff90;
L0825036a:
    r3 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000024u;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000001Cu;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000020u;
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000018u;
    r0 = r5;
    *(volatile uint32_t *)((_frame + 976)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r4;
    r0 = ext_08255704(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 968));
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08250416;
L08250386:
    r5 = *(volatile uint32_t *)((_frame + 972));
    { int64_t _d = (int64_t)(r5) - (0x00000038u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000038u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082503ac;
L0825038c:
    { int64_t _d = (int64_t)(r7) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000040u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824ff90;
L08250392:
    r0 = ext_082506ea(r0, r1, r2, r3);
    r3 = 0x00C80004u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000028u;
    *(volatile uint32_t *)((_frame + 992)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 984)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r3;
    r0 = ext_08256ac0(r0, r1, r2, r3);
    goto L0824ff90;
L082503ac:
    { int64_t _d = (int64_t)(r5) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000020u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082503b6;
L082503b0:
    { int64_t _d = (int64_t)(r5) - (0x00000023u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000023u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824ff90;
L082503b6:
    { int64_t _d = (int64_t)(r7) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000040u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824ff90;
L082503bc:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_08221600(r0, r1, r2, r3);
    if (r0 == 0) goto L082503c8;
L082503c4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    if (r3 != 0) goto L082503ce;
L082503c8:
    r0 = ext_08256c74(r0, r1, r2, r3);
    goto L0824ff90;
L082503ce:
    r3 = r5 - 0x00000020u;
    { int64_t _d = (int64_t)(0x00000000u) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r3)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r6) + (r3) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r0 = r6;
    r0 = ext_08250a40(r0, r1, r2, r3);
    r2 = r0;
    if (r0 == 0) goto L0825040c;
L082503e0:
    { int64_t _d = (int64_t)(r5) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000020u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r6;
    if (!fZ) goto L082503f6;
L082503e6:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x08250E79u;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r0;
    r3 = r4;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082503f0:
    r0 = ext_082406d0(r0, r1, r2, r3);
    goto L0824ff90;
L082503f6:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 952)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r0;
    *(volatile uint32_t *)((_frame + 944)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r0;
    r3 = 0x0000000Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0824079c(r0, r1, r2, r3);
    goto L0824ff90;
L0825040c:
    r1 = 0x060AB3F1u;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0824ff90;
L08250416:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824ff90;
L0825041c:
    r3 = *(volatile uint32_t *)((_frame + 972));
    { int64_t _d = (int64_t)(r3) - (0x00000044u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000044u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08250450;
L08250422:
    r3 = *(volatile uint32_t *)((_frame + 976));
    r1 = 0x060AB456u;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = 0x08339008u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r2;
    r3 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 964));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r4;
    r1 = r4;
    r0 = r2;
    r0 = ext_0820e358(r0, r1, r2, r3);
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824ff90;
L0825044a:
    r0 = ext_08256c6e(r0, r1, r2, r3);
    goto L0824ff90;
L08250450:
    { int64_t _d = (int64_t)(r3) - (0x0000004Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000004Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825048c;
L08250454:
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r2;
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)((_frame + 964));
    if (!fZ) goto L0824ff90;
L08250462:
    r3 = *(volatile uint32_t *)((_frame + 976));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = 0x060AB49Fu;
    r0 = 0x08339008u;
    r3 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824ff90;
L0825047a:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint8_t)r5;
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082503f6;
L08250480:
    r1 = 0x08250E79u;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r4;
    r3 = r6;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    goto L082503f0;
L0825048c:
    { int64_t _d = (int64_t)(r3) - (0x0000003Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824ff90;
L08250492:
    r3 = *(volatile uint32_t *)((_frame + 976));
    r1 = 0x060AB4EFu;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = 0x08339008u;
    r3 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = r4;
    r0 = r5;
    r0 = ext_0825091c(r0, r1, r2, r3);
    goto L0824ff90;
    return r0;
}
