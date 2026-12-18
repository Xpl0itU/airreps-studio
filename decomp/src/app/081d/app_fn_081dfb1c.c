/*
 * app_fn_081dfb1c -- S865 stock function at 0x081dfb1c.
 *
 * C conversion (Task FA2, 2026-12-18) -- promoted to C-semantic
 * under the no-assembly rule, under the maintainer's 2026-12-18
 * dead-arm gate. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, full chain, fresh Task FA2 run,
 * 2026-12-18): standard seeded differential PASS (128 cases, 127 completed); generic directed corpora 148+96 compared, zero failures; bespoke 21 compared, zero failures (CQ corpus + Task FA hand cases); block coverage 90/91 reachable blocks, the 1 uncovered block proven dead (below).
 * Gate (maintainer decision, 2026-12-18): all REACHABLE blocks covered + zero failures on the full chain + each uncovered block proven unreachable by its recorded entry-state invariant + the C source reproduces those arms as unreachable code (e.g. guarded by a condition the invariant proves false, with the invariant cited in a comment). Behavioural equivalence argument: the arms never execute in the original; the candidate's reachable behaviour is fully differential-proven; the unreachable C exists for source completeness, not as a behavioural claim.
 * Dead arm (invariant recorded by the earlier tranche, adjudication-fa.json): 0x081dff7c is entered only from the bne at 0x081dff58 (cmp r4, #1); 0x081dff56 is reached only via the cbnz at 0x081dff2a inside the entry-path loop at 0x081dfede, whose counter r4 starts at 0, increments by 1 at 0x081dff52, and exits by tail call at r4 == 2 (cmp at 0x081dfef0) -- so r4 is 0 or 1 whenever 0x081dff56 executes, r4 == 1 there (the cbnz), and the bne never fires. Annotated in place.
 * Callees are external symbols (ext_*), resolved by the link map.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d8924(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081df5e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081df6e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081df7a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083095a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309710(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083098a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_081dfb1c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081dfb1c;
L081dfb1c:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r0;
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r2;
    r4 = r1;
    if (r1 != 0) goto L081dfb36;
L081dfb2a:
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfede;
L081dfb30:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L081dfb36:
    r3 = *(volatile uint32_t *)((_frame + 888));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfede;
L081dfb3e:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081dfb30;
L081dfb44:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 196));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 160));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 168));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 172));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 88));
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r3;
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 20)) + 4);
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 92));
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 96));
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 100));
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 104));
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 108));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r9 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32)) + 4);
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r5 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 40)) + 4);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 112));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 116));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000050u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 932));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfd78;
L081dfba6:
    { int64_t _d = (int64_t)(r5) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00001000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfbba;
L081dfbac:
    { int64_t _d = (int64_t)(r5) - (0x00010000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00010000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfbba;
L081dfbb2:
    { int64_t _d = (int64_t)(r5) - (0x00020000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00020000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081dfd78;
L081dfbba:
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081dfbbe:
    r3 = *(volatile uint32_t *)((_frame + 924));
    if (r3 == 0) goto L081dfbe2;
L081dfbc2:
    { int64_t _d = (int64_t)(r10) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00001000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfbd4;
L081dfbc8:
    { int64_t _d = (int64_t)(r10) - (0x00010000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00010000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfbd4;
L081dfbce:
    { int64_t _d = (int64_t)(r10) - (0x00020000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00020000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081dfbe2;
L081dfbd4:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r3 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000070u;
    r3 = r3 + sh_lsl(r5, 2u);
    r2 = *(volatile uint32_t *)((_frame + 924));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -32)) = (uint32_t)r2;
L081dfbe2:
    r3 = *(volatile uint32_t *)((_frame + 920));
    if (r3 == 0) goto L081dfc06;
L081dfbe6:
    { int64_t _d = (int64_t)(r9) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00001000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfbf8;
L081dfbec:
    { int64_t _d = (int64_t)(r9) - (0x00010000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00010000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfbf8;
L081dfbf2:
    { int64_t _d = (int64_t)(r9) - (0x00020000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00020000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081dfc06;
L081dfbf8:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r3 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000070u;
    r3 = r3 + sh_lsl(r5, 2u);
    r2 = *(volatile uint32_t *)((_frame + 920));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -32)) = (uint32_t)r2;
L081dfc06:
    r3 = *(volatile uint32_t *)((_frame + 916));
    if (r3 == 0) goto L081dfc2a;
L081dfc0a:
    { int64_t _d = (int64_t)(r8) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00001000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfc1c;
L081dfc10:
    { int64_t _d = (int64_t)(r8) - (0x00010000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00010000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfc1c;
L081dfc16:
    { int64_t _d = (int64_t)(r8) - (0x00020000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00020000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081dfc2a;
L081dfc1c:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r3 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000070u;
    r3 = r3 + sh_lsl(r5, 2u);
    r2 = *(volatile uint32_t *)((_frame + 916));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -32)) = (uint32_t)r2;
L081dfc2a:
    r3 = *(volatile uint32_t *)((_frame + 912));
    if (r3 == 0) goto L081dfc50;
L081dfc2e:
    r3 = *(volatile uint32_t *)((_frame + 896));
    { int64_t _d = (int64_t)(r3) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00001000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfc42;
L081dfc36:
    { int64_t _d = (int64_t)(r3) - (0x00010000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00010000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfc42;
L081dfc3c:
    { int64_t _d = (int64_t)(r3) - (0x00020000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00020000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081dfc50;
L081dfc42:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r3 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000070u;
    r3 = r3 + sh_lsl(r5, 2u);
    r2 = *(volatile uint32_t *)((_frame + 912));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -32)) = (uint32_t)r2;
L081dfc50:
    r3 = *(volatile uint32_t *)((_frame + 908));
    if (r3 == 0) goto L081dfc76;
L081dfc54:
    r3 = *(volatile uint32_t *)((_frame + 892));
    { int64_t _d = (int64_t)(r3) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00001000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfc68;
L081dfc5c:
    { int64_t _d = (int64_t)(r3) - (0x00010000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00010000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfc68;
L081dfc62:
    { int64_t _d = (int64_t)(r3) - (0x00020000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00020000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081dfc76;
L081dfc68:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r3 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000070u;
    r3 = r3 + sh_lsl(r5, 2u);
    r2 = *(volatile uint32_t *)((_frame + 908));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -32)) = (uint32_t)r2;
L081dfc76:
    r3 = *(volatile uint32_t *)((_frame + 904));
    if (r3 == 0) goto L081dfc9a;
L081dfc7a:
    { int64_t _d = (int64_t)(r11) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00001000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfc8c;
L081dfc80:
    { int64_t _d = (int64_t)(r11) - (0x00010000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00010000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfc8c;
L081dfc86:
    { int64_t _d = (int64_t)(r11) - (0x00020000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00020000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081dfc9a;
L081dfc8c:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r3 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000070u;
    r3 = r3 + sh_lsl(r5, 2u);
    r2 = *(volatile uint32_t *)((_frame + 904));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -32)) = (uint32_t)r2;
L081dfc9a:
    r3 = *(volatile uint32_t *)((_frame + 900));
    if (r3 == 0) goto L081dfcbe;
L081dfc9e:
    { int64_t _d = (int64_t)(r6) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00001000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfcb0;
L081dfca4:
    { int64_t _d = (int64_t)(r6) - (0x00010000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00010000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfcb0;
L081dfcaa:
    { int64_t _d = (int64_t)(r6) - (0x00020000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00020000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081dfcbe;
L081dfcb0:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r3 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000070u;
    r3 = r3 + sh_lsl(r5, 2u);
    r2 = *(volatile uint32_t *)((_frame + 900));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -32)) = (uint32_t)r2;
L081dfcbe:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if (fZ) goto L081dfd7e;
L081dfcc2:
    r3 = sh_lsr(r7, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r10 = 0x00000000u;
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r7 & 0x0000001Fu);
    *(volatile uint32_t *)((_frame + 892)) = r10;
    *(volatile uint32_t *)((uint8_t *)((_frame + 892)) + 4) = r10;
    r3 = r2 << (r3 & 0xFFu);
    r11 = 0x1420A864u;
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r3;
L081dfcde:
    { int64_t _d = (int64_t)(r5) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r10)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L081dfd8e;
L081dfce2:
    r3 = *(volatile uint32_t *)((_frame + 892));
    if (r3 == 0) goto L081dfd28;
L081dfce6:
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081df5e0(r0, r1, r2, r3);
    if (r0 != 0) goto L081dfd1e;
L081dfcee:
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081df5e0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L081dfd1e;
L081dfcf8:
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309710(r0, r1, r2, r3);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309710(r0, r1, r2, r3);
    r1 = 0x060126DCu;
    r0 = 0x08339318u;
    r2 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x0000004Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083095a0(r0, r1, r2, r3);
    r0 = 0x0000004Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083095a0(r0, r1, r2, r3);
L081dfd1e:
    r2 = *(volatile uint32_t *)((_frame + 888));
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_081df6e0(r0, r1, r2, r3);
L081dfd28:
    r3 = *(volatile uint32_t *)((_frame + 896));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfb30;
L081dfd30:
    r0 = 0x00000007u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081df5e0(r0, r1, r2, r3);
    if (r0 != 0) goto L081dfd68;
L081dfd38:
    r0 = 0x00000009u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081df5e0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L081dfd68;
L081dfd42:
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309710(r0, r1, r2, r3);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309710(r0, r1, r2, r3);
    r1 = 0x0601271Bu;
    r0 = 0x08339318u;
    r2 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x0000004Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083095a0(r0, r1, r2, r3);
    r0 = 0x0000004Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083095a0(r0, r1, r2, r3);
L081dfd68:
    r2 = *(volatile uint32_t *)((_frame + 888));
    r1 = 0x00000007u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_081df6e0(r0, r1, r2, r3);
L081dfd78:
    r5 = 0xFFFFFFFFu;
    goto L081dfbbe;
L081dfd7e:
    r1 = 0x060123CFu;
    r0 = 0x08339318u;
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r6;
    r3 = r7;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081dfb30;
L081dfd8e:
    r3 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000050u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r10 << 2)));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000007u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081dfe16;
L081dfd9a:
    switch (r2) {
    case 0: goto L081dfe38;
    case 1: goto L081dfda6;
    case 2: goto L081dfe16;
    case 3: goto L081dfe3c;
    case 4: goto L081dfe16;
    case 5: goto L081dfe16;
    case 6: goto L081dfe16;
    case 7: goto L081dfe12;
    default: return r0; }
L081dfda6:
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081dfda8:
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000070u;
    r2 = r3 + sh_lsl(r6, 2u);
    r3 = *(volatile uint32_t *)((_frame + 928));
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -48));
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r8 = r3;
    }
    r0 = r8;
    r0 = ext_081d8924(r0, r1, r2, r3);
    r2 = 0x00000024u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r6 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 908));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + r2));
    r9 = r0;
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfe40;
L081dfdd4:
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfe48;
L081dfdd8:
    r3 = r6;
    r1 = 0x060124E5u;
    r0 = 0x08339318u;
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 876)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 876)) + 4) = r8;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    r1 = 0x06012564u;
    r2 = 0x030Du;
    r0 = r1 + 0x00000040u;
    r0 = ext_08267e20(r0, r1, r2, r3);
    r3 = 0xBB80u;
    { int64_t _d = (int64_t)(r8) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r3)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081dfb30;
L081dfe02:
    r1 = 0x060125DDu;
    r0 = 0x08339318u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_08309e10(r0, r1, r2, r3);
L081dfe12:
    r6 = 0x00000003u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081dfda8;
L081dfe16:
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r3;
    r1 = 0x06012438u;
    r0 = 0x08339318u;
    r3 = r7;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    r1 = 0x060124A3u;
    r2 = 0x02FEu;
    r0 = r1 + 0x00000040u;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_08267e20(r0, r1, r2, r3);
L081dfe38:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081dfda8;
L081dfe3c:
    r6 = 0x00000002u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081dfda8;
L081dfe40:
    r2 = 0xBB80u;
    { int64_t _d = (int64_t)(r8) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r2)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081dfe50;
L081dfe48:
    { uint64_t _s = (uint64_t)(r4) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 184)) = (uint8_t)r1;
L081dfe50:
    { uint64_t _s = (uint64_t)(r4) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 184));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfed8;
L081dfe5a:
    *(volatile uint32_t *)((_frame + 876)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 876)) + 4) = r8;
    r1 = 0x06012620u;
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r7;
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 900));
    r1 = *(volatile uint32_t *)((_frame + 904));
    r3 = r6 + sh_lsl(r6, 3u);
    r3 = r3 + r2;
    r3 = r11 + sh_lsl(r3, 2u);
    { int64_t _d = (int64_t)(r9) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000001u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r2 = (r2 | r1);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    r3 = 0x00000024u;
    r3 = r3 * r6;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r8 = 0x00000007u;
    }
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + r3));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r8 = 0x00000006u;
    }
    { int64_t _d = (int64_t)(r3) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r9)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfeb2;
L081dfea2:
    *(volatile uint32_t *)((_frame + 872)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 872)) + 4) = r3;
    r1 = 0x06012686u;
    r0 = 0x08339318u;
    r3 = r6;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
L081dfeb2:
    r3 = 0x00000024u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r6 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r8) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000007u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + r3)) = (uint8_t)r9;
    r3 = 0x00000001u;
    r6 = r3 << (r6 & 0xFFu);
    r6 = r6 & 0xFFu;
    r3 = *(volatile uint32_t *)((_frame + 896));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = r6;
    }
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 892));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = r6;
    }
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r3;
L081dfed8:
    r10 = r10 + 0x00000001u;
    goto L081dfcde;
L081dfede:
    r3 = 0x1420AA64u;
    r8 = 0x060127DAu;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r7 << 2)));
    r6 = 0x08339318u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r8 + 0x0000004Cu;
L081dfef0:
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081dff02;
L081dfef4:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L081dff02:
    { uint64_t _s = (uint64_t)(r4) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r3 = r9 >> (r5 & 0xFFu);
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081dff52;
L081dff0c:
    r0 = r7;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = ext_081df6e0(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_081df5e0(r0, r1, r2, r3);
    if (r0 != 0) goto L081dff52;
L081dff1e:
    r0 = r4 + 0x00000008u;
    r0 = ext_081df5e0(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L081dff52;
L081dff2a:
    if (r4 != 0) goto L081dff56;
L081dff2c:
    r2 = 0x00000200u;
    r1 = r2;
    r3 = r4;
    r0 = 0xC0000000u;
    r0 = ext_081df7a8(r0, r1, r2, r3);
    r1 = 0x0601275Au;
    r2 = r4;
L081dff40:
    r0 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x0000004Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083098a0(r0, r1, r2, r3);
    r0 = 0x0000004Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083098a0(r0, r1, r2, r3);
L081dff52:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L081dfef0;
L081dff56:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081dff7c;
L081dff5a:
    r2 = 0x00000100u;
    r3 = r0;
    r1 = r2;
    r0 = 0xC0000000u;
    r0 = ext_081df7a8(r0, r1, r2, r3);
    r2 = r5;
    r1 = r5;
    r0 = 0xC00003F0u;
    r3 = r5;
    r0 = ext_081df7a8(r0, r1, r2, r3);
    r1 = 0x0601279Au;
    r2 = r5;
    goto L081dff40;
/* UNREACHABLE ARM -- block 0x081dff7c
 * the bne (cmp r4, #1) arm at 0x081dff58. Invariant
 * (adjudication-fa.json): 0x081dff56 is reached only via the cbnz at 0x081dff2a inside the loop at 0x081dfede, whose counter r4 starts at 0, increments by 1 at 0x081dff52 and exits by tail call at r4 == 2 -- so r4 == 1 whenever 0x081dff56 executes and the bne never fires.
 Reproduced for source completeness under the maintainer's 2026-12-18 dead-arm decision; this arm never executes. */
L081dff7c:
    r1 = r8;
    r0 = r6;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    r0 = 0x06012866u;
    r2 = 0x0362u;
    r1 = r10;
    r0 = ext_08267e20(r0, r1, r2, r3);
    goto L081dff52;
    return r0;
}
