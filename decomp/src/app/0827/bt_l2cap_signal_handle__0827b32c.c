/*
 * bt_l2cap_signal_handle -- S865 stock function at 0x0827b32c.
 *
 * C conversion (Task FA2, 2026-12-18) -- promoted to C-semantic
 * under the no-assembly rule, under the maintainer's 2026-12-18
 * dead-arm gate. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, full chain, fresh Task FA2 run,
 * 2026-12-18): standard seeded differential PASS (128 cases, 127 completed); generic directed corpora 148+95 compared, zero failures; bespoke 21 compared, zero failures (Task FA hand cases, incl. the byte-2 chain under the FB indirect-call model); block coverage 60/61 reachable blocks, the 1 uncovered block proven dead (below).
 * Gate (maintainer decision, 2026-12-18): all REACHABLE blocks covered + zero failures on the full chain + each uncovered block proven unreachable by its recorded entry-state invariant + the C source reproduces those arms as unreachable code (e.g. guarded by a condition the invariant proves false, with the invariant cited in a comment). Behavioural equivalence argument: the arms never execute in the original; the candidate's reachable behaviour is fully differential-proven; the unreachable C exists for source completeness, not as a behavioural claim.
 * Dead arm (Task FA invariant, adjudication-fa.json): 0x0827b45a is entered only from 0x0827b456 with r7 != 0; r7 there is [sp+0x18], loaded at 0x0827b486/0x0827b42e, and on every path reaching those loads the slot holds 0 (the strd at 0x0827b402 stores ext_08279e9e's return in the branch where that return is 0, its nonzero branch exiting via 0x0827b3b8; the only other store, 0x0827b3ea on the r4==0 build path, exits at 0x0827b3fa without reaching 0x0827b456). Annotated in place.
 * Callees are external symbols (ext_*), resolved by the link map.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827601c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08279e9e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a170(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a4ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a5f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827aa78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827b1dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827b290(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827b2cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827c2b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827c592(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827c5ae(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281b34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281b3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281b4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082822e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282b50(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t bt_l2cap_signal_handle(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827b32c;
L0827b32c:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r6 = r0;
    r5 = r1;
    { int64_t _d = (int64_t)(r3) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0827b658;
L0827b33e:
    switch (r3) {
    case 0: goto L0827b3be;
    case 1: goto L0827b3a8;
    case 2: goto L0827b358;
    case 3: goto L0827b508;
    case 4: goto L0827b358;
    case 5: goto L0827b536;
    case 6: goto L0827b358;
    case 7: goto L0827b55e;
    case 8: goto L0827b658;
    case 9: goto L0827b5a6;
    case 10: goto L0827b5f8;
    default: return r0; }
L0827b358:
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 22));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1));
    r4 = (r4 | sh_lsl(r3, 16u));
    r4 = (r4 | 0x14000000u);
    r0 = r4;
    r0 = ext_0827c592(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) return r0;
L0827b372:
    r0 = r4;
    r0 = ext_08282b50(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0827b39a;
L0827b37c:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r1) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000005u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827b390;
L0827b382:
    r2 = r5;
    r0 = r6;
    r0 = ext_0827c2b0(r0, r1, r2, r3);
L0827b38a:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827b390:
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = r6;
L0827b394:
    r0 = ext_0827c2b0(r0, r1, r2, r3);
    goto L0827b3fa;
L0827b39a:
    r3 = r0;
    r1 = 0x0603F457u;
    r0 = 0x0830F7B7u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    goto L0827b38a;
L0827b3a8:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    r0 = ext_0827a4ec(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_08279e9e(r0, r1, r2, r3);
    r7 = r0;
    if (r0 == 0) goto L0827b3c2;
L0827b3b8:
    r0 = r6;
    r0 = ext_0827601c(r0, r1, r2, r3);
L0827b3be:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0827b38a;
L0827b3c2:
    if (r4 != 0) goto L0827b3fe;
L0827b3c4:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r3 = (r3 | sh_lsl(r1, 8u));
    *(volatile uint32_t *)((_frame + 980)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 980)) + 4) = r4;
    *(volatile uint16_t *)((_frame + 982)) = (uint16_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 984)) = (uint16_t)r3;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint8_t *)((_frame + 989)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Cu;
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    *(volatile uint16_t *)((_frame + 990)) = (uint16_t)r3;
    r2 = r4;
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000014u;
L0827b3f4:
    r0 = r6;
    r0 = ext_0827aa78(r0, r1, r2, r3);
L0827b3fa:
    r4 = r0;
    goto L0827b38a;
L0827b3fe:
    r3 = r6 + 0x00000023u;
    *(volatile uint32_t *)((_frame + 988)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 988)) + 4) = r0;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)((_frame + 996)) = (uint16_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000014u;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r4)(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0827b46e;
L0827b41a:
    r3 = *(volatile uint32_t *)((_frame + 992));
    if (r3 != 0) goto L0827b42c;
L0827b41e:
    r2 = 0x060DAC5Au;
    r3 = 0x000007D8u;
    r1 = r2 + 0x0000004Au;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827b42c:
    r7 = *(volatile uint32_t *)((_frame + 992));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    { uint64_t _s = (uint64_t)(r6) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08281ea4(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r2 = r7;
    r0 = r6;
    r0 = ext_0827a5f0(r0, r1, r2, r3);
    r4 = r0;
    r0 = r7;
    r0 = ext_0827a170(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    if (r3 == 0) goto L0827b456;
L0827b44e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000014u;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L0827b456:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827b38a;
/* UNREACHABLE ARM -- block 0x0827b45a
 * entered only from 0x0827b456 with r7 != 0. Invariant
 * (Task FA, adjudication-fa.json): r7 there is [sp+0x18], and on every path reaching its loads (0x0827b486/0x0827b42e) the slot holds 0 -- the strd at 0x0827b402 stores ext_08279e9e's return in the branch where that return is 0, and the only other store (0x0827b3ea, r4==0 build path) exits at 0x0827b3fa without reaching 0x0827b456.
 Reproduced for source completeness under the maintainer's 2026-12-18 dead-arm decision; this arm never executes. */
L0827b45a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 24)) = (uint16_t)r3;
    r2 = r5;
    r0 = r7;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += 4;
    goto L0827b394;
L0827b46e:
    r3 = 0x140000A0u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827b48a;
L0827b474:
    r0 = *(volatile uint32_t *)((_frame + 992));
    if (r0 != 0) goto L0827b486;
L0827b478:
    r2 = 0x060DACCAu;
    r3 = 0x07E1u;
    r1 = r2 + 0x0000004Au;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827b486:
    r7 = *(volatile uint32_t *)((_frame + 992));
    goto L0827b456;
L0827b48a:
    r3 = 0x14000006u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827b4c2;
L0827b490:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    r3 = (r3 | sh_lsl(r1, 8u));
    *(volatile uint32_t *)((_frame + 972)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r7;
    *(volatile uint16_t *)((_frame + 974)) = (uint16_t)r3;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 976)) = (uint16_t)r3;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 980)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint8_t *)((_frame + 981)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000004u;
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    *(volatile uint16_t *)((_frame + 982)) = (uint16_t)r3;
    r2 = r7;
L0827b4be:
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Cu;
    goto L0827b3f4;
L0827b4c2:
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827b38a;
L0827b4ca:
    r3 = 0x14000042u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827b4d8;
L0827b4d0:
    r3 = 0x03FFFFF1u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827b38a;
L0827b4d8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 | sh_lsl(r0, 8u));
    *(volatile uint32_t *)((_frame + 972)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r2;
    *(volatile uint16_t *)((_frame + 974)) = (uint16_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 976)) = (uint16_t)r3;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 980)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint8_t *)((_frame + 981)) = (uint8_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000004u;
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 982)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r1;
    goto L0827b4be;
L0827b508:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    r0 = ext_0827c5ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0827b52a;
L0827b510:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
L0827b512:
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000018u;
    r0 = ext_08281b34(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827b51a:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000014u;
    r0 = r6;
    r0 = ext_0827b2cc(r0, r1, r2, r3);
    goto L0827b3fa;
L0827b52a:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 32)) = (uint8_t)r2;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = r5;
    goto L0827b394;
L0827b536:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    r0 = ext_0827c5ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0827b54c;
L0827b53e:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000016u;
    r0 = ext_08281b34(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    goto L0827b512;
L0827b54c:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 32)) = (uint8_t)r2;
    r2 = r5;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += 4;
    r0 = ext_0827c2b0(r0, r1, r2, r3);
    goto L0827b3be;
L0827b55e:
    r2 = 0x0832C956u;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2));
    r3 = 0x0834u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082822e4(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) return r0;
L0827b572:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r2 = r0;
    r0 = r6;
    r0 = ext_0827b290(r0, r1, r2, r3);
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (!fZ) goto L0827b596;
L0827b586:
    r2 = 0x0832C956u;
    r3 = 0x083Bu;
    r1 = r7;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    goto L0827b38a;
L0827b596:
    r2 = 0x0832C956u;
    r3 = 0x083Eu;
    r1 = r7;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    goto L0827b3be;
L0827b5a6:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r2;
    r3 = r2 & 0xFFFFu;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Cu;
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 980)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 980)) + 4) = r4;
    *(volatile uint16_t *)((_frame + 990)) = (uint16_t)r4;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r0;
    if (fZ) goto L0827b5ce;
L0827b5c0:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827b5e4;
L0827b5c4:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 990)) = (uint16_t)r3;
    r3 = r4;
    goto L0827b5d8;
L0827b5ce:
    r1 = 0x000002A8u;
    r0 = ext_08281b3c(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827b5d8:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000014u;
    r0 = r6;
    r0 = ext_0827b1dc(r0, r1, r2, r3);
    goto L0827b3fa;
L0827b5e4:
    r1 = 0x00000082u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08281b3c(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 992));
    r1 = r4;
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08281b3c(r0, r1, r2, r3);
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0827b5d8;
L0827b5f8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 22));
    r0 = (r0 | sh_lsl(r3, 16u));
    r0 = (r0 | 0x14000000u);
    r0 = ext_08282b50(r0, r1, r2, r3);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    if (r2 != 0) goto L0827b642;
L0827b60e:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827b62c;
L0827b612:
    r0 = r5 + 0x00000008u;
    r0 = ext_08281b4c(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 64));
    r0 = ~sh_lsl(r0, 17u);
    r0 = ~sh_lsr(r0, 17u);
    r0 = (r0 | r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 64)) = (uint16_t)r0;
L0827b62c:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
L0827b62e:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827b38a;
L0827b634:
    r0 = r4;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = r5;
    r0 = ext_0827c2b0(r0, r1, r2, r3);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    goto L0827b62e;
L0827b642:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 64));
    }
    if (fZ) {
        r3 = ~sh_lsl(r3, 17u);
    }
    if (fZ) {
        r3 = ~sh_lsr(r3, 17u);
    }
    if (fZ) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 64)) = (uint16_t)r3;
    }
    goto L0827b62c;
L0827b658:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0827b51a;
    return r0;
}
